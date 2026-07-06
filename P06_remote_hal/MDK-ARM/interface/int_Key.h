#ifndef __INT_KEY_H
#define __INT_KEY_H

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"


typedef enum
{
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_LEFT_X,
    KEY_RIGHT_X,
    KEY_RIGHT_X_LONG,
    
} KEY_type;


/**
 * 
 *@brief 按键初始化,获取当前按键值
 * @attention KEY_NONE 表示无按键按下
 * @param 
 * @return 当前按键值
 */

 KEY_type INT_KEY_GET(void);

#endif
