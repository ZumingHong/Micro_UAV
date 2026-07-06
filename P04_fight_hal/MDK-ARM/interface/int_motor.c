#include "int_motor.h"


/**
 * @brief Set the speed of the motor.
 * @param speed The desired speed of the motor
 */
void Motor_Set_Speed(Motor_Struct *motor)
{
    if(motor->speed > 1000)
    {
        debug_print("Motor speed out of range: %d\n", motor->speed);
        return;
    }
    __HAL_TIM_SET_COMPARE(motor->tim, motor->channel, motor->speed);
}
/**
 * @brief Start the motor.
 * @param motor Pointer to the motor structure
 */
void Motor_Start(Motor_Struct *motor)
{
    __HAL_TIM_SET_COMPARE(motor->tim, motor->channel, 0);    
    HAL_TIM_PWM_Start(motor->tim, motor->channel);

}



