#pragma once
#include "stm32f7xx_hal.h"

/* NUCLEO-F756ZG onboard LEDs (NUCLEO-144)
 * LD1 Green = PB0
 * LD2 Blue  = PB7
 * LD3 Red   = PB14
 */
#define LD1_PIN        GPIO_PIN_0
#define LD1_GPIO_Port  GPIOB
#define LD2_PIN        GPIO_PIN_7
#define LD2_GPIO_Port  GPIOB
#define LD3_PIN        GPIO_PIN_14
#define LD3_GPIO_Port  GPIOB

void Error_Handler(void);
