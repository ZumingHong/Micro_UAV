#ifndef INT_MOTOR_H
#define INT_MOTOR_H


#include "tim.h"
#include "Com_debug.h"

typedef struct 
{
    TIM_HandleTypeDef *tim;// Timer channel for PWM output
    uint16_t channel;
    uint16_t speed; // Current speed of the motor
} Motor_Struct;



/**
 * @brief Set the speed of the motor.
 * @param speed The desired speed of the motor
 */
void Motor_Set_Speed(Motor_Struct *motor);

/**
 * @brief Start the motor.
 * @param motor Pointer to the motor structure
 */
void Motor_Start(Motor_Struct *motor);

#endif
