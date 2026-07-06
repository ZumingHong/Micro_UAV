/**
 * @file    mock_hal_gpio.h
 * @brief   Mock implementation of STM32 HAL GPIO for unit testing
 *          模拟 STM32 HAL GPIO 函数，用于单元测试
 *
 * 该文件提供 HAL_GPIO_WritePin 和 HAL_GPIO_TogglePin 的 mock 实现，
 * 允许在不依赖硬件的情况下测试 int_LED 模块的逻辑。
 */

#ifndef MOCK_HAL_GPIO_H
#define MOCK_HAL_GPIO_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ================================================================
 * 类型定义（模拟 STM32 HAL 类型）
 * ================================================================ */

typedef uint32_t GPIO_TypeDef;

/* GPIO Pin 状态枚举 */
typedef enum
{
    GPIO_PIN_RESET = 0u,
    GPIO_PIN_SET   = 1u
} GPIO_PinState;

/* ================================================================
 * Mock 记录结构体
 * ================================================================ */

/** 记录每次 HAL_GPIO_WritePin 调用的参数 */
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t      pin;
    GPIO_PinState state;
} WritePinRecord;

/** 记录每次 HAL_GPIO_TogglePin 调用的参数 */
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t      pin;
} TogglePinRecord;

/* ================================================================
 * Mock 状态管理
 * ================================================================ */

#define MAX_RECORDS 64

static WritePinRecord  _write_pin_records[MAX_RECORDS];
static int             _write_pin_count = 0;

static TogglePinRecord _toggle_pin_records[MAX_RECORDS];
static int             _toggle_pin_count = 0;

/**
 * @brief 重置所有 mock 记录
 */
static void mock_hal_reset(void)
{
    _write_pin_count  = 0;
    _toggle_pin_count = 0;
}

/**
 * @brief 获取 WritePin 调用次数
 */
static int mock_hal_write_pin_get_count(void)
{
    return _write_pin_count;
}

/**
 * @brief 获取第 index 次 WritePin 调用的记录（index 从 0 开始）
 */
static WritePinRecord* mock_hal_write_pin_get_record(int index)
{
    if (index >= 0 && index < _write_pin_count)
        return &_write_pin_records[index];
    return NULL;
}

/**
 * @brief 获取 TogglePin 调用次数
 */
static int mock_hal_toggle_pin_get_count(void)
{
    return _toggle_pin_count;
}

/**
 * @brief 获取第 index 次 TogglePin 调用的记录（index 从 0 开始）
 */
static TogglePinRecord* mock_hal_toggle_pin_get_record(int index)
{
    if (index >= 0 && index < _toggle_pin_count)
        return &_toggle_pin_records[index];
    return NULL;
}

/* ================================================================
 * Mock 函数实现（替代真实 HAL 函数）
 * ================================================================ */

/**
 * @brief Mock: HAL_GPIO_WritePin
 */
static void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    if (_write_pin_count < MAX_RECORDS)
    {
        _write_pin_records[_write_pin_count].port  = GPIOx;
        _write_pin_records[_write_pin_count].pin   = GPIO_Pin;
        _write_pin_records[_write_pin_count].state = PinState;
        _write_pin_count++;
    }
}

/**
 * @brief Mock: HAL_GPIO_TogglePin
 */
static void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    if (_toggle_pin_count < MAX_RECORDS)
    {
        _toggle_pin_records[_toggle_pin_count].port = GPIOx;
        _toggle_pin_records[_toggle_pin_count].pin  = GPIO_Pin;
        _toggle_pin_count++;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* MOCK_HAL_GPIO_H */
