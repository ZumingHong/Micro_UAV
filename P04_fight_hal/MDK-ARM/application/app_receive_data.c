#include "app_receive_data.h"


//extern Flight_State flight_state;
extern Remote_Data remote_data;
uint8_t receive_data_buf[TX_PLOAD_WIDTH] = {0};
// 遥控连接状态
extern Remote_State remote_state;
// 飞行状态
extern Flight_State flight_state;

// 重试次数
uint8_t retry_count = 0;
// 油门解锁状态值
Thr_state thr_state = FREE;
// MAX状态的进入时间
uint32_t max_enter_time = 0;
// MIN状态的进入时间
uint32_t min_enter_time = 0;


/**
 * @brief 接收遥控器发送的数据，结构成结构体
 * 
 * @return uint8_t 0: 成功 1: 失败
 */
uint8_t app_receive_data(void)
{
    uint32_t sum = 0;
    uint32_t sum_receive = 1;
    memset(receive_data_buf, 0, TX_PLOAD_WIDTH);
    Int_SI24R1_RxPacket(receive_data_buf);
    if(strlen((char *)receive_data_buf)==0)
    {
        return 1;
    }
    //帧头校验
    if(receive_data_buf[0]!=FRAME_HEAD_CHECK1||receive_data_buf[1]!=FRAME_HEAD_CHECK2||receive_data_buf[2]!=FRAME_HEAD_CHECK3)
    {
        return 1;
    }
    //帧尾校验
    for(uint8_t i = 0; i < 13; i++)
    {
        sum += receive_data_buf[i];
    }
    sum_receive = receive_data_buf[13]<<24|receive_data_buf[14]<<16|receive_data_buf[15]<<8|receive_data_buf[16];
    
    if(sum!=sum_receive)
    {
        return 1;
    }
    remote_data.thr = (receive_data_buf[3]<<8)|receive_data_buf[4];
    remote_data.pit = (receive_data_buf[5]<<8)|receive_data_buf[6];
    remote_data.yaw = (receive_data_buf[7]<<8)|receive_data_buf[8];
    remote_data.rol = (receive_data_buf[9]<<8)|receive_data_buf[10];
    remote_data.shutdown = receive_data_buf[11];
    remote_data.fix_height = receive_data_buf[12];
    
    //debug_print(":%d,%d,%d,%d,%d,%d\n",remote_data.thr,remote_data.yaw,remote_data.pit,remote_data.rol,remote_data.shutdown,remote_data.fix_height);
    return 0;
}
void App_process_connect_state(uint8_t res)
{
    if (res == 0)
    {
        // 接收数据成功一次 即为连接成功
        // 此处使用的全局变量 只有当前一个地方会修改 LED灯控任务当中是读取使用
        
        //LED2_ON;
        //LED1_ON;
        remote_state = REMOTE_CONNECTED;
        retry_count = 0;
    }
    else if (res == 1)
    {
        // 接收数据失败 即为
        retry_count++;
        if (retry_count >= MAX_RETRY_TIMES)
        {
            //LED1_OFF;
            //LED2_OFF;
            remote_state = REMOTE_DISCONNECTED;
            retry_count = 0;
        }
    }
}
static uint8_t app_process_unlock(void)
{
    // 1. 考虑安全问题 =>  解锁完成的最终状态应该是油门为0
    switch (thr_state)
    {
    case FREE:
        if (remote_data.thr >= 900)
        {
            // 2. 进入max状态
            thr_state = MAX; 
            // freeRTOS操作系统中以ms为单位计数的时间
            max_enter_time = xTaskGetTickCount();
        }

        break;
    case MAX:
        // 3. 持续的时间应该是离开的时间减去进入的时间
        if (remote_data.thr < 900)
        {
            if (xTaskGetTickCount() - max_enter_time >= 1000)
            {
                // 4. 油门保持最高状态超过1s => 进入leave_max状态
                thr_state = LEAVE_MAX;
            }
            else
            {
                // 5. 油门保持最高状态时间小于1s => 退回到free 重新解锁
                thr_state = FREE;
            }
        }

        break;
    case LEAVE_MAX:
        if (remote_data.thr <= 100)
        {
            // 6. 油门回到0  进入min状态
            thr_state = MIN;
            min_enter_time = xTaskGetTickCount();
        }

        break;
    case MIN:
        // 7. 每次判断当前已经保持了多久
        if (xTaskGetTickCount() - min_enter_time <= 1000)
        {
            // 还不够1s
            if (remote_data.thr > 100)
            {
                thr_state = FREE;
            }
        }
        else
        {
            // 已经保持够1s => 解锁完成
            thr_state = UNLOCK;
        }

        break;
    case UNLOCK:
        /* code */
        break;
    default:
        break;
    }

    if (thr_state == UNLOCK)
    {
        return 0;
    }

    return 1;
}

void App_process_flight_state(void)
{
    // 使用状态机逻辑实现
    // 1. 轮询调用判断当前所处的状态
    switch (flight_state)
    {
    case IDLE:
        //LED1_ON;
        //vTaskDelay(1000);
        //LED1_OFF;
        // 2. 只需要编写指向其他状态的代码即可
        if (app_process_unlock() == 0)
        {
                flight_state = NORMAL;
                thr_state = FREE; // 每一次解锁成功  需要将解锁状态重置

            // 每一次解锁成功  需要将解锁状态重置
        }
        break;
    case NORMAL:
        //LED1_ON;
        // 3. 判断进入定高
        if (remote_data.fix_height == 1)
        {
            flight_state = FIX_HEIGHT;
            remote_data.fix_height = 0;
        }
        // 4. 判断进入故障失联状态
        if (remote_state == REMOTE_DISCONNECTED)
        {
            flight_state = FAIL;
            vTaskDelay(1);
        }

        break;
    case FIX_HEIGHT:
        //LED1_ON;
        //vTaskDelay(200);
        //LED1_OFF;
        // 5. 取消定高
        if (remote_data.fix_height == 1)
        {
            flight_state = NORMAL;
            remote_data.fix_height = 0;
        }
        // 6. 判断故障
        if (remote_state == REMOTE_DISCONNECTED)
        {
            flight_state = FAIL;
        }
        break;
    case FAIL:
        //LED1_OFF;
        // 7.处理失联故障  缓慢停止电机
        // TODO
        //vTaskDelay(1);
        flight_state = IDLE;
        break;
    default:
        break;
    }
}



