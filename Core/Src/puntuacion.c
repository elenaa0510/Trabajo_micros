/*
 * puntuacion.c
 *
 *  Created on: 29 dic 2026
 *      Author: Sofia
 */

#include "puntuacion.h"

// Puntuaciones y variables internas
static uint16_t mejorPuntuacionLED = 0;
static uint16_t intentosFallidos = 0;
static uint32_t tiempoTotalMs = 0;

void puntuacion_iniciar_partida(uint32_t tiempo_total_ms)//recibe el tiempo que tiene el jugador para completar la partida
{
    mejorPuntuacionLED = 0;
    intentosFallidos = 0;
    tiempoTotalMs = tiempo_total_ms;
}

// 2. REGISTRAR CADA INTENTO
void puntuacion_registrar_intento(uint16_t puntos_led, uint8_t acierto)
{
    // Limitar los puntos LED a 400
    if (puntos_led > 400U)
        puntos_led = 400U;

    // Guardar el mejor intento
    if (puntos_led > mejorPuntuacionLED)
        mejorPuntuacionLED = puntos_led;

    // Contabilizar los intentos fallidos
    if (acierto == 0U)
        intentosFallidos++;
}

// 3. CALCULAR PUNTUACION FINAL
uint32_t puntuacion_calcular_final(uint8_t victoria, uint32_t tiempo_restante_ms)
{
    uint32_t P_LED;
    uint32_t P_victoria;
    uint32_t P_tiempo;
    uint32_t P_penalizacion;
    uint32_t P_total;

    // Puntos por precision de los LED
    P_LED = mejorPuntuacionLED;

    // Bonus por victoria
    P_victoria = (victoria == 1U) ? 400U : 0U;

    // Bonus por tiempo restante
    P_tiempo = 0U;

    if (victoria == 1U && tiempoTotalMs > 0U)
    {
        if (tiempo_restante_ms > tiempoTotalMs)
            tiempo_restante_ms = tiempoTotalMs;

        P_tiempo = (uint32_t)
            (((uint64_t)200U * tiempo_restante_ms) / tiempoTotalMs);
    }

    // Penalizacion por intentos fallidos
    P_penalizacion = 20U * (uint32_t)intentosFallidos;

    // Calculo final
    P_total = P_LED + P_victoria + P_tiempo;

    if (P_total > P_penalizacion)
        P_total -= P_penalizacion;
    else
        P_total = 0U;

    return P_total;
}
