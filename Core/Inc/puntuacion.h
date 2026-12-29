/*
 * puntuacion.h
 *
 *  Created on: 29 dic 2026
 *      Author: Sofia
 */

#ifndef INC_PUNTUACION_H_
#define INC_PUNTUACION_H_

#include <stdint.h>

void puntuacion_iniciar_partida(uint32_t tiempo_total_ms);
void puntuacion_registrar_intento(uint16_t puntos_led, uint8_t acierto);
uint32_t puntuacion_calcular_final(uint8_t victoria, uint32_t tiempo_restante_ms);

#endif /* INC_PUNTUACION_H_ */
