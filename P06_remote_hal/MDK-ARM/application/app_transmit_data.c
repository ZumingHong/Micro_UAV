#include "app_transmit_data.h"



extern Remote_Data remote_data;
uint8_t app_transmit_buff[TX_PLOAD_WIDTH]={0};


void app_transmit_data(void)
{
    uint32_t sum=0;
    Int_SI24R1_TX_Mode();
    //发送数据
    app_transmit_buff[0] = FRAME_HEAD_CHECK1;
    app_transmit_buff[1] = FRAME_HEAD_CHECK2;
    app_transmit_buff[2] = FRAME_HEAD_CHECK3;
    app_transmit_buff[3] = (remote_data.thr>>8) & 0xFF;
    app_transmit_buff[4] = remote_data.thr & 0xFF;
    app_transmit_buff[5] = (remote_data.pit>>8) & 0xFF;

    app_transmit_buff[6] = remote_data.pit & 0xFF;
    app_transmit_buff[7] = (remote_data.yaw>>8) & 0xFF;
    app_transmit_buff[8] = remote_data.yaw & 0xFF;
    app_transmit_buff[9] = (remote_data.rol>>8) & 0xFF;
    app_transmit_buff[10] = remote_data.rol & 0xFF;

    taskENTER_CRITICAL();
    app_transmit_buff[11] = remote_data.shut_down;
    remote_data.shut_down=0;
    app_transmit_buff[12] = remote_data.fix_height;
    remote_data.fix_height=0;
    taskEXIT_CRITICAL();

    for(uint8_t i = 0; i < 13; i++)
    {
        sum += app_transmit_buff[i];
    }
    app_transmit_buff[13] = (sum>>24) & 0xFF;
    app_transmit_buff[14] = (sum>>16) & 0xFF;
    app_transmit_buff[15] = (sum>>8) & 0xFF;
    app_transmit_buff[16] = sum & 0xFF;

    Int_SI24R1_TxPacket(app_transmit_buff);
    Int_SI24R1_RX_Mode();
}



