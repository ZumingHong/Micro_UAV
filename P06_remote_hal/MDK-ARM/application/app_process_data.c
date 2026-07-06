#include "app_process_data.h"


Joystick_Struct joystick = {0};
Remote_Data remote_data={0};
int16_t pitch_offset = 0;
int16_t roll_offset = 0;
int16_t yaw_offset = 0;
int16_t thr_offset = 0;

//按键偏移变量
int16_t key_pitch_offset = 0;
int16_t key_roll_offset = 0;



/**
 * 
 * @brief 零偏校准函数
 */
void app_zero_offset_calibration(void)
{
    key_pitch_offset = 0;
    key_roll_offset = 0;

    int16_t yaw_sum=0;
    int16_t roll_sum=0;
    int16_t pitch_sum=0;
    int16_t thr_sum=0;
    for(uint8_t i=0;i<10;i++)
    {
        app_process_joy_data();
        thr_sum+=joystick.thr-0;
        yaw_sum+=joystick.yaw-500;
        roll_sum+=joystick.rol-500;
        pitch_sum+=joystick.pit-500;
        vTaskDelay(10);
    }
    yaw_offset += yaw_sum/10;
    roll_offset += roll_sum/10;
    pitch_offset += pitch_sum/10;
    thr_offset += thr_sum/10;
}





 /**
  * 
  * 
  * @brief 处理按键数据
  * 
  */
void app_process_key_data(void)
{
  
    KEY_type key = INT_KEY_GET();

    switch (key)
    {
        case KEY_UP:
        {
            key_pitch_offset+=10;
            debug_print("pitch_offset+\r\n");
            break;
        }  
        case KEY_DOWN:
        {
            key_pitch_offset-=10;
            debug_print("pitch_offset-\r\n");
            break;
        }
        case KEY_LEFT:
        {
            key_roll_offset+=10;
            debug_print("roll_offset+\r\n");
            break;
        }
        case KEY_RIGHT:
        {
            key_roll_offset-=10;
            debug_print("roll_offset-\r\n");
            break;
        }
        case KEY_LEFT_X:
        {
            remote_data.shut_down=1;
            debug_print("shutdown\r\n");
            break;
        }

        case KEY_RIGHT_X:
        {
            remote_data.fix_height = 1;
            debug_print("fix_height\r\n");
            break;
        }
        case KEY_RIGHT_X_LONG:
        {
            app_zero_offset_calibration();
            debug_print("zero_offset_calibration\r\n");
            break; 
        }                
        default:
            break;
    }
     
}
/**
 * 
 * @brief 处理摇杆数据
 * 
 */
void app_process_joy_data(void)
{
    taskENTER_CRITICAL();
    Int_joystick_get(&joystick);

    //0-1000映射
    joystick.pit = joystick.pit * 1000 / 4095;
    joystick.rol = joystick.rol * 1000 / 4095;
    joystick.thr = joystick.thr * 1000 / 4095;
    joystick.yaw = joystick.yaw * 1000 / 4095;


    //零偏校准
    joystick.pit -=  pitch_offset;
    joystick.rol -=  roll_offset;
    joystick.thr -=  thr_offset;
    joystick.yaw -=  yaw_offset;

    //按键处理
    joystick.pit += key_pitch_offset;
    joystick.rol += key_roll_offset;

    joystick.pit = Com_Limt(joystick.pit,0,1000);
    joystick.rol = Com_Limt(joystick.rol,0,1000);
    joystick.thr = Com_Limt(joystick.thr,0,1000);
    joystick.yaw = Com_Limt(joystick.yaw,0,1000);

    taskEXIT_CRITICAL();

    remote_data.pit = joystick.pit;
    remote_data.rol = joystick.rol;
    remote_data.thr = joystick.thr;
    remote_data.yaw = joystick.yaw;


       
    //debug_print(":%d,%d,%d,%d\r\n", joystick.thr, joystick.yaw, joystick.pit, joystick.rol);

}




