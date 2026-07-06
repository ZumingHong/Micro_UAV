#include "int_Key.h"






KEY_type INT_KEY_GET(void)
{
	if(RESET == HAL_GPIO_ReadPin(KEY_UP_GPIO_Port, KEY_UP_Pin))
    {
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_UP_GPIO_Port, KEY_UP_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_UP_GPIO_Port, KEY_UP_Pin))
            vTaskDelay(1);
            return KEY_UP;
        }
    }
    else if(RESET == HAL_GPIO_ReadPin(KEY_DOWN_GPIO_Port, KEY_DOWN_Pin))
    {
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_DOWN_GPIO_Port, KEY_DOWN_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_DOWN_GPIO_Port, KEY_DOWN_Pin))
            vTaskDelay(1);
             return KEY_DOWN;
        }
    }
    else if(RESET == HAL_GPIO_ReadPin(KEY_LEFT_GPIO_Port, KEY_LEFT_Pin))
    {
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_LEFT_GPIO_Port, KEY_LEFT_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_LEFT_GPIO_Port, KEY_LEFT_Pin))
            vTaskDelay(1);
             return KEY_LEFT;
        }
    }
    else if(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_GPIO_Port, KEY_RIGHT_Pin))
    {
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_GPIO_Port, KEY_RIGHT_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_GPIO_Port, KEY_RIGHT_Pin))
            vTaskDelay(1);
             return KEY_RIGHT;
        }
    }
    else if(RESET == HAL_GPIO_ReadPin(KEY_LEFT_X_GPIO_Port, KEY_LEFT_X_Pin))
    {
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_LEFT_X_GPIO_Port, KEY_LEFT_X_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_LEFT_X_GPIO_Port, KEY_LEFT_X_Pin))
            vTaskDelay(1);
             return KEY_LEFT_X;
        }
    }
    else if(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_X_GPIO_Port, KEY_LEFT_X_Pin))
    {
        TickType_t Key_Time1 = xTaskGetTickCount();
        vTaskDelay(5);
        if(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_X_GPIO_Port, KEY_RIGHT_X_Pin))
        {
            while(RESET == HAL_GPIO_ReadPin(KEY_RIGHT_X_GPIO_Port, KEY_RIGHT_X_Pin))
            vTaskDelay(1);
            TickType_t Key_Time2 = xTaskGetTickCount();
            if(Key_Time2 - Key_Time1 > 1000)
            {
                return KEY_RIGHT_X_LONG;
            }
            else
             return KEY_RIGHT_X;
        }
       
    }
    //没有按键按下
    return KEY_NONE;  
}



