/*
 * tiempo.h
 *
 *  Created on: 21 nov 2026
 *      Author: silvia
 */

#ifndef INC_TEMP_H_
#define INC_TEMP_H_

#include <stdint.h>

#define TIEMPO_MAX 120000U //2min en ms

void iniciar_tiempo(void);
uint32_t tiempo_empleado(void);
uint8_t tiempo_agotado(void);
void tiempo_final(void);
uint32_t obtener_tiempo_final(void);
uint32_t tiempo_restante_ms(void);

#endif /* INC_TEMP_H_ */
