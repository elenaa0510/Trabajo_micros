/*
 * maquina_estados.c
 *
 *  Created on: 18 nov 2026
 *      Author: silvia
 */

#include <stdbool.h>
#include <stdlib.h> // Necesario para srand()
#include <string.h>
#include <temp.h>
#include <stdio.h>
#include "maquina_estados.h"
#include "main.h"
#include "clave.h"
#include "ledRGB.h"
#include "temp.h"
#include "zumbador.h"
#include "puntuacion.h"

extern uint8_t digitos_display[4];
extern UART_HandleTypeDef huart2;

//INTERRUPCIONES BOTONES
volatile uint8_t flag_boton_validar = 0;
volatile uint8_t flag_boton_start = 0;
volatile uint8_t flag_boton_onoff = 0;

//VARIABLES DE COMPROBACION pr si se pulsan varios botones a la vez no perder la cuenta
static uint32_t ultimo_tick_validar = 0;
static uint32_t ultimo_tick_start = 0;
static uint32_t ultimo_tick_onoff = 0;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {

	uint32_t t_actual = HAL_GetTick();

    if (GPIO_Pin == GPIO_PIN_4) {

      //ANTIRREBOTES
        if ((t_actual - ultimo_tick_validar) >= 50U)
            {
              if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) == GPIO_PIN_SET)
              {
                ultimo_tick_validar = t_actual;
                flag_boton_validar = true;
              }
            }
    }
    else if (GPIO_Pin == GPIO_PIN_5) {

        //ANTIRREBOTES
            if ((t_actual - ultimo_tick_start) >= 50U)
            {
            	if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_5) == GPIO_PIN_SET)
                {
                  ultimo_tick_start = t_actual;
                  flag_boton_start = true;
                 }
             }
    }
    else if (GPIO_Pin == GPIO_PIN_6) {

            //ANTIRREBOTES
             if ((t_actual - ultimo_tick_onoff) >= 50U)
              {
               if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET)
                {
                  ultimo_tick_onoff = t_actual;
                  flag_boton_onoff = true;
                 }
              }
    }
}


//ESTADOS
typedef enum {
    ESTADO_APAGADO, //INICIO Y EN CUALQUIER ESTADO SE PULSA OFF
	ESTADO_ESPERA, //ESPERAR A PULSAR START
    ESTADO_INICIALIZAR, //GENERAR CLAVE Y INICIO TEMP A 0
    ESTADO_JUGANDO, //INTENTOS
    ESTADO_VALIDAR, //SE PULSA VALIDAR
	ESTADO_RANKING, //UNA VEZ SE GANE SE PERMITE GUARDAR UN RANKING SEGUN PUNTUACIONES
    ESTADO_DERROTA //TIEMPO SE ACABA
} EstadoJuego;


static EstadoJuego estado_actual = ESTADO_APAGADO;
static uint32_t n_intentos = 0;
static bool semilla_inicializada = false;


static uint32_t numeroPartida=0;//variable necesaria para el ranking
uint8_t resultadoPartida = 0;//define si hubo o no victoria en la partida
uint32_t puntuacionFinal = 0;//acumula la puntuacionFinal de cada partida

static bool resultadoDerrotaEnviado = false;//para poder actualizar bien el ranking en derrota

//FUNCIONES DE CORDINACION
static void escribir_inicio_partida(void)
{
	//para enviar el inicio de la partida a la aplicacion del telefono
    char mensaje[32];

    int longitud = snprintf(mensaje, sizeof(mensaje),"INICIO;%lu\n",(unsigned long)numeroPartida);

    if (longitud > 0 && longitud < (int)sizeof(mensaje))
    {
        HAL_UART_Transmit(&huart2,(uint8_t *)mensaje,(uint16_t)longitud,1000U);
    }
}

void iniciar_partida(void){

	if (!semilla_inicializada) {
	        srand(HAL_GetTick());
	        semilla_inicializada = true;
	}
	flag_boton_start=0;
	flag_boton_validar=0;
	apagar_leds();//apaga leds al iniciar una partida por si se quedaron encendidos
	n_intentos=0;
	zumbador_inicio();//suena musica de inicio de partida
	resultadoPartida = 0;
	puntuacionFinal = 0;
	iniciar_tiempo();
	numeroPartida++;//se incrementa cada vez que se genera una clave nueva
	resultadoDerrotaEnviado = false;//preparamos cada nueva partida
	puntuacion_iniciar_partida(tiempo_restante_ms());
	generar_clave(clave);
	escribir_inicio_partida();


}

void sumar_intento(void){
	n_intentos++;
}

void finalizar_partida(void){
	tiempo_final();
	apagar_leds();//apaga los leds rgb cuando finaliza una partida
}

void escribir_ranking(void){

	//variables para transmitir por bluetooth
	char mensaje[64];
	uint32_t tiempo = obtener_tiempo_final();  //para obtener el tiempo final y poder guardarlo en  el ranking

	//construir la cadena de caracteres con todos los datos
	 int longitud = snprintf(mensaje, sizeof(mensaje),"RESULTADO;%lu;%u;%lu;%lu\n", (unsigned long)numeroPartida, (unsigned int)resultadoPartida, (unsigned long)puntuacionFinal, (unsigned long)(tiempo / 1000U));

	 //enviar por UART2 al modulo
	  if (longitud > 0 && longitud < (int)sizeof(mensaje))
	    {
	        HAL_UART_Transmit(&huart2, (uint8_t *)mensaje, (uint16_t)longitud, 1000U);
	    }
}

void actualizar_estados(void){

	//FUERA DEL SWITCH EL ON/OFF PARA EVALUAR SIEMPRE
	static uint32_t ultimo_tick_onoff_estado = 0;
	if (flag_boton_onoff)
	{
		uint32_t ahora = HAL_GetTick();
		flag_boton_onoff = false;
		if ((ahora - ultimo_tick_onoff_estado) >= 300U)
		{
			ultimo_tick_onoff_estado = ahora;
			if (estado_actual ==ESTADO_APAGADO){
				estado_actual=ESTADO_ESPERA;
				flag_boton_start = false;
				flag_boton_validar = false;
			}
			else
			{
				estado_actual= ESTADO_APAGADO;
				tiempo_final(); //detiene contador y se gurada el tiempo
				apagar_leds();
				flag_boton_validar = false;
				flag_boton_start = false;
			}
			return;
		}

	}


    switch(estado_actual) {

    case ESTADO_APAGADO:
    	//SI ESYA APAGADO NO HACER NADA
    	break;

    case ESTADO_ESPERA:
        if (flag_boton_start) {
           estado_actual=ESTADO_INICIALIZAR;
           flag_boton_start=false;
        }
        break;

     case ESTADO_INICIALIZAR:
         iniciar_partida();
         estado_actual=ESTADO_JUGANDO;
         break;

      case ESTADO_JUGANDO:
          if (tiempo_agotado()) {
        	 tiempo_final();
        	 apagar_leds();
        	 resultadoPartida = 0;

        	 puntuacionFinal = puntuacion_calcular_final(0,0);//cuando pierde por falta de tiempo se debe sacar puntuacion

        	 estado_actual=ESTADO_DERROTA;
             flag_boton_validar=false;
          }
          else if (flag_boton_validar) {
        	  	  	  sumar_intento();
                       estado_actual=ESTADO_VALIDAR;
                       flag_boton_validar=false;
                    }
          break;

      case ESTADO_VALIDAR:
      {
    	  //jugador leido por los pot
    	  memcpy(jugador, digitos_display, sizeof(jugador));

    	  //logica de la puntuacion
    	  uint16_t puntosIntento = 0;
    	  resultadoPartida=validar_clave(clave,jugador,&puntosIntento);
    	  puntuacion_registrar_intento(puntosIntento, resultadoPartida);//cada vez que se valide, se guardan los puntos de la partida

    	  if (resultadoPartida){
        	  finalizar_partida();
        	  flag_boton_start = 0;
        	  flag_boton_validar = 0;
        	  tiempo_final();
        	  puntuacionFinal = puntuacion_calcular_final(1U, tiempo_restante_ms());//una vez que gana calculamos toda la puntuacion
              estado_actual=ESTADO_RANKING;
          }
          else
              //SI FALLA SE SIGUE JUGANDO
              estado_actual=ESTADO_JUGANDO;
           break;
      }

      case ESTADO_RANKING:
       	  escribir_ranking();
    	  estado_actual=ESTADO_ESPERA;
    	  break;

      case ESTADO_DERROTA:

    	  //Hace que se llame a la funcion para enviar el mensaje por UART
    	  if (!resultadoDerrotaEnviado)//si tdv no se ha enviado el resultado al derrotar, que se envie ahora
    	     {
    	         escribir_ranking();

    	         resultadoDerrotaEnviado = true;
    	     }

        if (flag_boton_start) {
          estado_actual=ESTADO_INICIALIZAR;
          flag_boton_start=false;

         }
        break;
    }
}
