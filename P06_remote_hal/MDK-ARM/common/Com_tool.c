#include "Com_tool.h"


/**
 * @brief 限幅函数
 * 
 * @param value 要限幅的值
 * @param min 最小值
 * @param max 最大值
 * @return int16_t 返回限幅后的值
 */

int16_t Com_Limt(int16_t value, int16_t min, int16_t max)
{
    if(value>max)
    {
        return max;
    }
    else if(value<min)
    {
        return min;
    }
    else
    {
        return value;
    }
}

