/*
 * potenciometros.h
 *
 *  Created on: 18 nov 2026
 *      Author: elewo
 */

#ifndef INC_POTENCIOMETROS_H_
#define INC_POTENCIOMETROS_H_

#include "main.h"

int POT_MapearValor(uint32_t valor_adc,uint32_t valor_minimo, uint32_t valor_maximo);
void POT_ObtenerValores(ADC_HandleTypeDef *hadc, uint8_t *array_destino, int cantidad);

#endif /* INC_POTENCIOMETROS_H_ */
