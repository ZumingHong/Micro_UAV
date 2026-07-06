#include "int_LED.h"

/**
 * @brief 打开LED灯
 *
 * @param led
 */

 void Int_led_turn_on(void)
 {
        LED1_ON;
        LED2_ON;
 }

 
/*void Int_led_turn_on(LED_Struct *led)
{
    // 直接修改引脚电平为高电平  开灯
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_SET);
}
*/
/**
 * @brief 关闭LED灯
 *
 * @param led
 */


 void Int_led_turn_off(void)
 {
    LED1_OFF;
    LED2_OFF;
 }
/*void Int_led_turn_off(LED_Struct *led)
{
    // 直接修改引脚电平为低电平  关灯
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_RESET);
}
*/
/**
 * @brief 翻转LED灯
 * 
 * @param led 
 */
void Int_led_toggle(void)
{
    HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
    HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
}

/*
 void Int_led_toggle(LED_Struct *led)
{
    HAL_GPIO_TogglePin(led->port, led->pin);
}
*/
