/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Archivo de cabecera principal para el Proyecto 02: GPIO Input
  ******************************************************************************
  */

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private defines -----------------------------------------------------------*/
#define BOTON_Pin GPIO_PIN_0
#define BOTON_GPIO_Port GPIOA
#define LED_INTERNO_Pin GPIO_PIN_13
#define LED_INTERNO_GPIO_Port GPIOC

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
