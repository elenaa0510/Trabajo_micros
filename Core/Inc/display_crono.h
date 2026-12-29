/*
 * display_pot.h
 *
 *  Created on: 20 nov 2026
 *      Author: elewo
 */

#ifndef INC_DISPLAY_CRONO_H_
#define INC_DISPLAY_CRONO_H_

#include "main.h"
#include <stdint.h>

void TM1637_Crono_Init(uint8_t brillo); //brillo del 0 al 7
void TM1637_Crono_MostrarDigitos(const uint8_t digitos[4], uint8_t dos_puntos);



#endif /* INC_DISPLAY_CRONO_H_ */
