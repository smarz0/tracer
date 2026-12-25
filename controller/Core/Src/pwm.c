#include "pwm.h"
#include "main.h"
#include "stm32f1xx_hal_tim.h"


static TIM_HandleTypeDef *pwmHorizontalTimer;
static TIM_HandleTypeDef *pwmVerticalTimer;

/**
    * @brief initialise PWM channels 
    * @param horizontalTimer: The timer used to generate the horizontal PWM channel
    * @param verticalTimer: the timer used to generate the vertical PWM channel 
    * @retval None    
 */
void PWM_init(TIM_HandleTypeDef *horizontalTimer,
              TIM_HandleTypeDef *verticalTimer)
{
  pwmHorizontalTimer = horizontalTimer;
  pwmVerticalTimer = verticalTimer;

  if (pwmHorizontalTimer == NULL ||
      HAL_TIM_PWM_Start(pwmHorizontalTimer, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (pwmVerticalTimer == NULL ||
      HAL_TIM_PWM_Start(pwmVerticalTimer, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
}
/**
    * @brief set the pules time of a PWM output, essentially just changes duty cycle
    * @param output: the channel to be modified
    * @param pulseTimeUs: the new pulse length
    * @retval None    
 */
HAL_StatusTypeDef PWM_SetOutputPulseTimeUs(PWM_Output output,
                                           uint16_t pulseTimeUs)
{
  // make sure were not going over period, would result in duty% > 100
  if (pulseTimeUs > PWM_TIMER_PERIOD + 1U)
  {
    return HAL_ERROR;
  }

  // choose output and set value
  switch (output)
  {
    case PWM_OUTPUT_HORIZONTAL:
      
      __HAL_TIM_SET_COMPARE(pwmHorizontalTimer, TIM_CHANNEL_1, pulseTimeUs);
      return HAL_OK;

    case PWM_OUTPUT_VERTICAL:
      __HAL_TIM_SET_COMPARE(pwmVerticalTimer, TIM_CHANNEL_2, pulseTimeUs);
      return HAL_OK;

    default:
      return HAL_ERROR;
  }
}
/**
    * @brief get the pulse time of a PWM output
    * @param output: the channel to be polles
    * @param pulseTimeUs: pointer for return of the pules time
    * @retval None    
 */
HAL_StatusTypeDef PWM_GetOutputPulseTimeUs(PWM_Output output,
                                           uint16_t *pulseTimeUs)
{
  

  switch (output)
  {
    case PWM_OUTPUT_HORIZONTAL:
      *pulseTimeUs = (uint16_t)__HAL_TIM_GET_COMPARE(pwmHorizontalTimer,
                                                    TIM_CHANNEL_1);
      return HAL_OK;

    case PWM_OUTPUT_VERTICAL:
      *pulseTimeUs = (uint16_t)__HAL_TIM_GET_COMPARE(pwmVerticalTimer,
                                                     TIM_CHANNEL_2);
      return HAL_OK;

    default:
      return HAL_ERROR;
  }
}