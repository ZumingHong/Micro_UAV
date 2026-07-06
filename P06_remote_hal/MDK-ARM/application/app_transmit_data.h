#ifndef __APP_TRANSMIT_DATA_H__
#define __APP_TRANSMIT_DATA_H__


#include "int_SI24R1.h"
#include "app_process_data.h"

//定义帧头校验的值
#define FRAME_HEAD_CHECK1 'p'
#define FRAME_HEAD_CHECK2 'x'
#define FRAME_HEAD_CHECK3 'w'


void app_transmit_data(void);




#endif
