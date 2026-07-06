#include "app_freeRTOS_task.h"


 // 初始化电机结构体，使用定时器2的通道1，初始速度为0

// SMT32F103C8T6 的SRAM大小为20KB,FreeRTOS的堆大小设置为12KB,剩余8KB给其他程序使用


/**void Task1(void *args)
{
    while(1)
    {
        debug_print("Hello World!\r\n");
        vTaskDelay(1000);
    }
}*/
//最小推荐写128b,128*4=512字节,如果写的太小,可能会出现栈溢出

 /* 
 * 定义参数 
 */
void Com_Task(void *args);
#define ComTASK_STACK_SIZE 128
#define PRIORITY_ComTASK 3
TaskHandle_t ComTaskHandle;
#define ComTask_period 10

/**
 * @brief 按键调度任务参数
 */
void Key_Task(void *args);
#define KeyTASK_STACK_SIZE 128
#define PRIORITY_KeyTASK 2
TaskHandle_t KeyTaskHandle;
#define KeyTask_period 20




// 摇杆任务
void joy_task(void *args);
#define JOY_TASK_STACK_SIZE 128
#define JOY_TASK_PRIORITY 2
TaskHandle_t joy_task_handle;
// 任务周期
#define JOY_TASK_PERIOD 20

/** 
 * @brief 
 * 
 * 
 * Start the FreeRTOS tasks */
void App_freeRTOS_start(void)
{
    //1.创建任务
    xTaskCreate(Com_Task, "Com_Task", ComTASK_STACK_SIZE, NULL, PRIORITY_ComTASK, &ComTaskHandle);
    //2.创建按键任务
    xTaskCreate(Key_Task, "Key_Task", KeyTASK_STACK_SIZE, NULL, PRIORITY_KeyTASK, &KeyTaskHandle);
    //3.创建摇杆任务
    xTaskCreate(joy_task, "joy_task", JOY_TASK_STACK_SIZE, NULL, JOY_TASK_PRIORITY, &joy_task_handle);
    //4.启动调度器
    vTaskStartScheduler();

}
/**
 * 
 * 创建通讯任务
 * 
 */
uint8_t com_buff[TX_PLOAD_WIDTH]={0};
void Com_Task(void *args)
 {
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while(1)
    {
        app_transmit_data();
        vTaskDelayUntil(&xLastWakeTime,ComTask_period);
    }
 }
void Key_Task(void *args)
{
	TickType_t xLastWakeTime = xTaskGetTickCount();
    while(1)
	{
	    app_process_key_data();
		
		vTaskDelayUntil(&xLastWakeTime,KeyTask_period);
	}
}

void joy_task(void *args)
{
     TickType_t xLastWakeTime = xTaskGetTickCount();
    // 1. 初始化摇杆ADC
    Int_joystick_init();
    while (1)
    {
        // 统一的处理方式
        app_process_joy_data();
        vTaskDelayUntil(&xLastWakeTime, JOY_TASK_PERIOD);
    }
}


