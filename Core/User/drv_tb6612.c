void TB6612_SetRPM(float rpm)
{
    if(rpm > TB6612_MAX_RPM)
    {
        rpm = TB6612_MAX_RPM;
    }

    if(rpm < -TB6612_MAX_RPM)
    {
        rpm = -TB6612_MAX_RPM;
    }

    tb6612_target_rpm = rpm;

    if(rpm == 0.0f)
    {
        TB6612_Stop();
    }
}

void TB6612_SetControlOutput(float output)
{
    float motor_output = output * TB6612_RPM_DIR;
    float abs_output = TB6612_AbsFloat(motor_output);
    uint32_t duty = 0;

    if(abs_output <= 0.0f)
    {
        TB6612_SetDuty(0);
        TB6612_SetDirection(TB6612_DIR_STOP);
        return;
    }

    if(abs_output > (float)TB6612_PWM_MAX_DUTY)
    {
        abs_output = (float)TB6612_PWM_MAX_DUTY;
    }

    duty = (uint32_t)abs_output;

    if(motor_output > 0.0f)
    {
        TB6612_SetDirection(TB6612_DIR_FORWARD);
    }
    else
    {
        TB6612_SetDirection(TB6612_DIR_REVERSE);
    }

    TB6612_SetDuty(duty);
}

float TB6612_GetTargetRPM(void)
{
    return tb6612_target_rpm;
}