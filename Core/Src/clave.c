/*
 * clave.c
 *
 *  Created on: 18 nov 2026
 *      Author: silvia
 */

#include <stdlib.h>
#include <stdio.h>
#include "clave.h"
#include "zumbador.h"
#include "ledRGB.h"
#include "main.h"

uint8_t clave[4] = {0};
uint8_t jugador[4] = {0};

void generar_clave(uint8_t clave[4]) {
    for(int i = 0; i < 4; i++) {
        clave[i] = rand() % 10; //EMPLEEAR NUMEROS DEL 0 A 9
    }

    printf("Clave: %d %d %d %d\r\n",clave[0], clave[1], clave[2], clave[3]);
}


uint8_t validar_clave(uint8_t clave_correcta[4],uint8_t usuario[4])
{

	for (int i=0;i<4;i++)
	{
		//se hace la logica de frio y caliente, sea o no correcto para que se encinedan leds correspondientes
		logica_frio_caliente(clave_correcta, usuario);

		//se hace la logica de verificar si suena o no y que devuleve la funcion
		if (clave_correcta[i]==usuario[i])
		{

			//hacemos llamada al zumbador con sonido de correcto
					zumbador_correcto();
			        HAL_Delay(1000);
			return 1; //CORRECTO
		}

		else
		{
			//hacemis llamada al zubador con sonido de incorrecto
				zumbador_incorrecto();
		        HAL_Delay(1000);
			return 0; //INCORRECTO
		}

	}
}
