/*
 * ledRGB.h
 *
 *  Created on: 21 nov 2026
 *      Author: sofia
 */

#ifndef INC_LEDRGB_H_
#define INC_LEDRGB_H_
#include <stdint.h>

//funicones individuales para enceder cada led
void color_correcto(uint8_t num_led); //verde
void color_caliente(uint8_t num_led); //rojo
void color_templado(uint8_t num_led); //morao
void color_frio(uint8_t num_led); //azul

//funcion para el funcionamineto de los 4 leds
uint16_t logica_frio_caliente(const uint8_t correcto[4], const uint8_t usuario[4]);


//funcion para apagarlos
void apagar_leds(void);


#endif /* INC_LEDRGB_H_ */
