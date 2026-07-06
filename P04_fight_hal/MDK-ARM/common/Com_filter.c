#include "Com_filter.h"

// 【重点优化1】加上了 'f' 后缀，变成单精度浮点数
#define ALPHA 0.15f /* 一阶低通滤波 指数加权系数 */

/**
 * @description: 一阶低通滤波
 *  是一种常用的滤波器，用于去除高频噪声或高频成分，保留信号中的低频成分。
 */
int16_t Common_Filter_LowPass(int16_t newValue, int16_t preFilteredValue)
{
    // 【重点优化2】显式加入强制转换和 'f' 后缀，确保全程在 32位 体系下运行，最后转回 16位 整数
    return (int16_t)(ALPHA * (float)newValue + (1.0f - ALPHA) * (float)preFilteredValue);
    
    // 💡 Pro Tip 进阶整数优化：
    // 如果您想追求极致速度（连 float 都不想用），可以直接改成下面这种整数比例运算，速度快到飞起：
    // return (15 * newValue + 85 * preFilteredValue) / 100;
}


/* 卡尔曼滤波参数 */
// 【重点优化3】给所有的初始参数加上了 'f' 后缀
KalmanFilter_Struct kfs[3] = {
    {0.02f, 0.0f, 0.0f, 0.0f, 0.001f, 0.543f},
    {0.02f, 0.0f, 0.0f, 0.0f, 0.001f, 0.543f},
    {0.02f, 0.0f, 0.0f, 0.0f, 0.001f, 0.543f}
};

// 【重点优化4】将返回值 double 和入参 double 全部改成了 float！！
float Common_Filter_KalmanFilter(KalmanFilter_Struct *kf, float input)
{
    kf->Now_P = kf->LastP + kf->Q;
    kf->Kg = kf->Now_P / (kf->Now_P + kf->R);
    kf->out = kf->out + kf->Kg * (input - kf->out);
    
    // 【重点优化5】原有的 1 是隐式的整数，会被提升为 double。这里改成 1.0f。
    kf->LastP = (1.0f - kf->Kg) * kf->Now_P;
    return kf->out;
}
