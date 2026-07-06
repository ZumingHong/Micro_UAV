#ifndef __APP_FLIGHT__
#define __APP_FLIGHT__


#include "int_MPU6050.h"
#include "Com_debug.h"
#include "Com_filter.h"
#include "Com_imu.h"
#include "Com_pid.h"
#include "int_motor.h"



/**
 * @brief 飞控任务初始化 MPU6050初始化    启动电机
 * 
 */
void App_flight_init(void);
/**
 * @brief 根据陀螺仪测量的数据 计算出欧拉角
 * 
 */
void App_flight_get_euler_angle(void);

void App_flight_pid_process(void);



/**
 * @brief 根据PID的输出值 控制电机
 *
 */
void App_flight_control_motor(void);

#endif // __APP_FLIGHT__
