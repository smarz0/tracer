#ifndef PWM_H
#define PWM_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
#include "main.h"

void PWM_init(TIM_HandleTypeDef *horizontalTimer,
              TIM_HandleTypeDef *verticalTimer);
HAL_StatusTypeDef PWM_SetOutputPulseTimeUs(PWM_Output output,
                                           uint16_t pulseTimeUs);
HAL_StatusTypeDef PWM_GetOutputPulseTimeUs(PWM_Output output,
                                           uint16_t *pulseTimeUs);

#endif
