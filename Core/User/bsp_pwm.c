#include "bsp_pwm.h"
#include "tim.h"
#include "drv_tb6612.h"
#include "stm32f4xx_hal_tim.h"
/**
 *  @brief Set PWM duty
 *
 *  @param duty must between 0-3999
 */
void setPwmDuty(uint32_t duty)
{
    if(duty > 3999)
    {
        duty = 3999;
    }
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, duty);
}

void app_startMotor(void)
{
    HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);
    TB6612_SetControlOutput(500);
    TB6612_SetRPM(200.0f);
}