/*
 * tiempo.c
 *
 *  Created on: 21 nov 2026
 *      Author: silvia
 */

#include "main.h"
#include <stdbool.h>
#include <temp.h>

//VARIABLES GLOBALES
static volatile uint32_t tiempo_transcurrido = 0;
static uint32_t tiempo_ganar = 0; //tiempo en ganar
static volatile bool partida_activa=0;

//se llama para iniciar la partida
void iniciar_tiempo(void){
	tiempo_transcurrido = 0;
	tiempo_ganar = 0;
	partida_activa = 1;
}

//devueve el tiempo en ms
uint32_t tiempo_empleado(void){
	return tiempo_transcurrido;
}

//comprueba el limite de tiepo
uint8_t tiempo_agotado(void){
	return (tiempo_transcurrido >= TIEMPO_MAX);
}

//guarda el tiempo final
void tiempo_final(void){
	partida_activa = 0;
	tiempo_ganar = tiempo_transcurrido;
}


uint32_t obtener_tiempo_final(void)
{
    return tiempo_ganar;
}

//interrupcion periodica edl temporizador TIM2
//no se llama desde el main porque se ejecuta en el sistema de interrupciones

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        if (partida_activa && tiempo_transcurrido < TIEMPO_MAX)
        {
            tiempo_transcurrido += 10;
        }
    }
}
uint32_t tiempo_restante_ms(void) // <--- TU AÑADIDO
{
    // Si partida_activa == 1 baja; al ganar (partida_activa == 0) se queda en tiempo_ganar
    uint32_t t = partida_activa ? tiempo_transcurrido : tiempo_ganar;
    return (t >= TIEMPO_MAX) ? 0U : (TIEMPO_MAX - t);
}
