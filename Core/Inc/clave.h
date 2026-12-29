/*
 * clave.h
 *
 *  Created on: 18 nov 2026
 *      Author: silvia
 */

#ifndef INC_CLAVE_H_
#define INC_CLAVE_H_

#include <stdint.h>

extern uint8_t clave[4];
extern uint8_t jugador[4];

uint8_t validar_clave(uint8_t clave_correcta[4],uint8_t usuario[4],uint16_t *puntos_led);
void generar_clave(uint8_t clave[4]);


#endif /* INC_CLAVE_H_ */
