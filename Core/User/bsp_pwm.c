#include "bsp_pwm.h"
#include "tim.h"
#include "drv_tb6612.h"

/**
 *  @brief Set PWM duty
 * 
 *  @param duty must between 0-3999
 */
void setPwmDuty(uint32_t duty)
{
    if(duty >3999)
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, duty);
}

void app_startMotor(void)
{
    TB6612_SetRPM(100.0f);
}