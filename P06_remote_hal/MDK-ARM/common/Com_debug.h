#ifndef COM_DEBUG_H
#define COM_DEBUG_H

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"
#include "string.h"
// Function declarations

#define DEBUG_LOG_ENABLE 1

    #ifdef DEBUG_LOG_ENABLE
    //过滤路径，只保留文件名
        #define  __FILE__NAME__    (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
        #define  __FILE__NAME    (strrchr(__FILE__NAME__, '/') ? strrchr(__FILE__NAME__, '/') + 1 : __FILE__NAME__)
        #define debug_print(format,...)   printf("[%s:%d] " format, __FILE__NAME, __LINE__,##__VA_ARGS__)
    #else
        #define debug_print(format,...)   
    #endif
#endif // 
