#ifndef __APP_PROCESS_DATA_H__
#define __APP_PROCESS_DATA_H__


#include "Com_debug.h"
#include "int_Key.h"
#include "int_joystick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Com_tool.h"


typedef struct 
{
    uint16_t thr;
    uint16_t yaw;
    uint16_t rol;
    uint16_t pit;
    uint8_t shut_down;
    uint8_t fix_height;

}Remote_Data;



void app_process_key_data(void);
void app_process_joy_data(void);





#endif
