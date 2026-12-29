/*
 * potenciometros.c
 *
 *  Created on: 18 nov 2026
 *      Author: elewo
 */
#include "potenciometros.h"
static const uint32_t canales_adc[]={
		ADC_CHANNEL_10,
		ADC_CHANNEL_11,
		ADC_CHANNEL_12,
		ADC_CHANNEL_13
};
//modificación a realizar para que funcione con el potenciometro de 180º
static const uint32_t min_adc[] = {
    0,    // Potenciómetro 0 (270°)
    0,    // Potenciómetro 1 (270°)
    0,    // Potenciómetro 2 (270°)
    0  // Potenciómetro 3 (180°) -> Empieza cerca de 1200
};
static const uint32_t max_adc[]={
		2000,
		4096,
		4096,
		4096
};
volatile uint32_t ultimo_adc_bruto[4] = {0};
int POT_MapearValor(uint32_t valor_adc,uint32_t valor_minimo, uint32_t valor_maximo){
	//convertimos el valor del conversor (0 a 4095) a un entero del 0 al 9
	if (valor_adc <= valor_minimo) {
	        return 0;
	}
	uint32_t rango = valor_maximo - valor_minimo;
	int digito = (int)(((valor_adc - valor_minimo) * 10)/rango);
	if(digito>9){
		digito=9;
	}

	return digito;

}

void POT_ObtenerValores(ADC_HandleTypeDef *hadc, uint8_t *array_destino, int cantidad) {
    ADC_ChannelConfTypeDef sConfig = {0};

    for (int i = 0; i < cantidad; i++) {
		if (i >= 4) {
			array_destino[i] = 0;
			continue;
		}

		sConfig.Channel = canales_adc[i];
		sConfig.Rank = 1;
		sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;

		if (HAL_ADC_ConfigChannel(hadc, &sConfig) != HAL_OK) {
			array_destino[i] = 0;
			continue;
		}

		/* Lectura de descarte para limpiar carga residual del canal anterior */
		HAL_ADC_Start(hadc);
		if (HAL_ADC_PollForConversion(hadc, 5) == HAL_OK) {
			(void)HAL_ADC_GetValue(hadc);
		}
		HAL_ADC_Stop(hadc);

		/* Lectura válida */
		HAL_ADC_Start(hadc);
		if (HAL_ADC_PollForConversion(hadc, 5) == HAL_OK) {
			uint32_t valor_bruto = HAL_ADC_GetValue(hadc);
			ultimo_adc_bruto[i] = valor_bruto;
			array_destino[i] = (uint8_t)POT_MapearValor(valor_bruto, min_adc[i], max_adc[i]);
		} else {
			array_destino[i] = 0;
		}
		HAL_ADC_Stop(hadc);
    }
}
