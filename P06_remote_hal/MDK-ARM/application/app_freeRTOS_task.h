#ifndef APP_FREERTOS_TASK_H
#define APP_FREERTOS_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "int_SI24R1.h"
#include "app_process_data.h"
#include "app_transmit_data.h"

/** 
 * @brief 
 * 
 * 
 * Start the FreeRTOS tasks */
void App_freeRTOS_start(void);


#endif /* APP_FREERTOS_TASK_H */
