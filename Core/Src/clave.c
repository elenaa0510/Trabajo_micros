/*
 * clave.c
 *
 *  Created on: 18 nov 2026
 *      Author: silvi
 */

#include <stdlib.h>
#include <stdio.h>
#include "clave.h"

uint8_t clave[4] = {0};
uint8_t jugador[4] = {0};

void generar_clave(uint8_t clave[4]) {
    for(int i = 0; i < 4; i++) {
        clave[i] = rand() % 10; //EMPLEEAR NUMEROS DEL 0 A 9
    }

    printf("Clave: %d %d %d %d\r\n",clave[0], clave[1], clave[2], clave[3]);
}
