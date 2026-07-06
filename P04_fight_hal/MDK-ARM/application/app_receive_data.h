#ifndef __APP_RECEIVE_DATA_H__
#define __APP_RECEIVE_DATA_H__

#include "main.h"
#include "int_SI24R1.h"
#include "Com_debug.h"
#include "Com_fig.h"
#include "int_LED.h"



// 最大重试次数
#define MAX_RETRY_TIMES 10
/*typedef struct 
{
    uint16_t thr;
    uint16_t yaw;
    uint16_t rol;
    uint16_t pit;
    uint8_t shut_down;
    uint8_t fix_height;

}Remote_Data;
*/

#define FRAME_HEAD_CHECK1 'p'
#define FRAME_HEAD_CHECK2 'x'
#define FRAME_HEAD_CHECK3 'w'


uint8_t app_receive_data(void);
void App_process_connect_state(uint8_t res);

//void app_process_state(void);
void App_process_flight_state(void);




#endif
