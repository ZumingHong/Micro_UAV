#ifndef __INT_LED__
#define __INT_LED__

#include "main.h"

#define LED1_ON  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET)
#define LED1_OFF HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET)
#define LED2_ON  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET)
#define LED2_OFF HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET)


/**
 * @brief 打开LED灯
 *
 * @param led
 */
void Int_led_turn_on(void);

/**
 * @brief 关闭LED灯
 * 
 * @param led 
 */
void Int_led_turn_off(void);

/**
 * @brief 翻转LED灯
 * 
 * @param led 
 */
void Int_led_toggle(void);

#endif // __INT_LED__
