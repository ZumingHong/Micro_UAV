/**
 * @file    test_int_LED.c
 * @brief   单元测试：int_LED 模块 (Int_led_turn_on / Int_led_turn_off / Int_led_toggle)
 *
 * 测试目标：
 *   - Int_led_turn_on()   -> 应调用 HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET)
 *   - Int_led_turn_off()  -> 应调用 HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET)
 *   - Int_led_toggle()    -> 应调用 HAL_GPIO_TogglePin(port, pin)
 *
 * 测试框架：精简 Unity
 * Mock 方式：静态内联函数替代 HAL_GPIO_WritePin / HAL_GPIO_TogglePin
 *
 * 编译方式 (GCC/MinGW)：
 *   gcc -Wall -Wextra -I. -I../interface tests/test_int_LED.c ../interface/int_LED.c -o test_int_LED.exe
 *
 * 注意：由于 mock_hal_gpio.h 使用 static 函数，必须 #include mock 头文件在
 *       #include "int_LED.h" 之前，确保 mock 函数先被定义。
 */

/* ------------------------------------------------------------------
 * 头文件包含顺序很重要：
 * 1. unity.h     - 测试框架
 * 2. mock_hal_gpio.h - HAL GPIO Mock（必须在 int_LED.h 之前，因为 int_LED.h 包含 main.h）
 * 3. 待测源文件
 * ------------------------------------------------------------------ */

#include "unity.h"
#include "mock_hal_gpio.h"

/* 包含待测模块（手动包含 .c 文件以使用 mock） */
#include "../interface/int_LED.c"

/* ================================================================
 * 测试辅助函数
 * ================================================================ */

/**
 * @brief 创建测试用的 LED_Struct 实例
 */
static LED_Struct make_led(GPIO_TypeDef *port, uint16_t pin)
{
    LED_Struct led;
    led.port = port;
    led.pin  = pin;
    return led;
}

/* ================================================================
 * 测试用例：Int_led_turn_on
 * ================================================================ */

/**
 * @brief turn_on：正常调用，验证调用 HAL_GPIO_WritePin 一次
 */
TEST_CASE(turn_on_calls_WritePin_once)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;  /* 模拟 GPIOB 基地址 */
    uint16_t     pin  = (uint16_t)0x0020u; /* 模拟 Pin 5 */
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);

    TEST_ASSERT_EQUAL(1, mock_hal_write_pin_get_count());
}

/**
 * @brief turn_on：验证传入正确的 port 参数
 */
TEST_CASE(turn_on_passes_correct_port)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL_PTR(&port, rec->port);
}

/**
 * @brief turn_on：验证传入正确的 pin 参数
 */
TEST_CASE(turn_on_passes_correct_pin)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0080u; /* Pin 7 */
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL(pin, rec->pin);
}

/**
 * @brief turn_on：验证引脚状态为 GPIO_PIN_SET（高电平）
 */
TEST_CASE(turn_on_sets_pin_high)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, rec->state);
}

/**
 * @brief turn_on：不同 port 和 pin 组合
 */
TEST_CASE(turn_on_different_port_pin)
{
    mock_hal_reset();
    GPIO_TypeDef portA = 0x40010800u; /* GPIOA */
    uint16_t     pin0  = (uint16_t)0x0001u;
    LED_Struct   led   = make_led(&portA, pin0);

    Int_led_turn_on(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL_PTR(&portA, rec->port);
    TEST_ASSERT_EQUAL(pin0, rec->pin);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, rec->state);
}

/* ================================================================
 * 测试用例：Int_led_turn_off
 * ================================================================ */

/**
 * @brief turn_off：正常调用，验证调用 HAL_GPIO_WritePin 一次
 */
TEST_CASE(turn_off_calls_WritePin_once)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_off(&led);

    TEST_ASSERT_EQUAL(1, mock_hal_write_pin_get_count());
}

/**
 * @brief turn_off：验证传入正确的 port 参数
 */
TEST_CASE(turn_off_passes_correct_port)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011400u; /* GPIOC */
    uint16_t     pin  = (uint16_t)0x0010u; /* Pin 4 */
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_off(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL_PTR(&port, rec->port);
}

/**
 * @brief turn_off：验证传入正确的 pin 参数
 */
TEST_CASE(turn_off_passes_correct_pin)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0100u; /* Pin 8 */
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_off(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL(pin, rec->pin);
}

/**
 * @brief turn_off：验证引脚状态为 GPIO_PIN_RESET（低电平）
 */
TEST_CASE(turn_off_sets_pin_low)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_off(&led);

    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, rec->state);
}

/* ================================================================
 * 测试用例：Int_led_toggle
 * ================================================================ */

/**
 * @brief toggle：正常调用，验证调用 HAL_GPIO_TogglePin 一次
 */
TEST_CASE(toggle_calls_TogglePin_once)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_toggle(&led);

    TEST_ASSERT_EQUAL(1, mock_hal_toggle_pin_get_count());
}

/**
 * @brief toggle：验证传入正确的 port 参数
 */
TEST_CASE(toggle_passes_correct_port)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_toggle(&led);

    TogglePinRecord *rec = mock_hal_toggle_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL_PTR(&port, rec->port);
}

/**
 * @brief toggle：验证传入正确的 pin 参数
 */
TEST_CASE(toggle_passes_correct_pin)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0040u; /* Pin 6 */
    LED_Struct   led  = make_led(&port, pin);

    Int_led_toggle(&led);

    TogglePinRecord *rec = mock_hal_toggle_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL(pin, rec->pin);
}

/**
 * @brief toggle：多次调用，验证每次调用 TogglePin
 */
TEST_CASE(toggle_multiple_calls)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_toggle(&led);
    Int_led_toggle(&led);
    Int_led_toggle(&led);

    TEST_ASSERT_EQUAL(3, mock_hal_toggle_pin_get_count());
    /* 每次调用参数应一致 */
    for (int i = 0; i < 3; i++)
    {
        TogglePinRecord *rec = mock_hal_toggle_pin_get_record(i);
        TEST_ASSERT_NOT_NULL(rec);
        TEST_ASSERT_EQUAL_PTR(&port, rec->port);
        TEST_ASSERT_EQUAL(pin, rec->pin);
    }
}

/**
 * @brief toggle：验证 toggle 不调用 WritePin（两种调用路径互斥）
 */
TEST_CASE(toggle_does_not_call_WritePin)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_toggle(&led);

    /* toggle 应该只调用 TogglePin，不应该调用 WritePin */
    TEST_ASSERT_EQUAL(0, mock_hal_write_pin_get_count());
}

/* ================================================================
 * 测试用例：综合 / 边界
 * ================================================================ */

/**
 * @brief 综合：turn_on 和 turn_off 相互独立，不互相干扰
 */
TEST_CASE(turn_on_off_independent)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);
    Int_led_turn_off(&led);

    /* 应产生两次 WritePin 调用 */
    TEST_ASSERT_EQUAL(2, mock_hal_write_pin_get_count());

    /* 第一次：SET */
    WritePinRecord *rec0 = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec0);
    TEST_ASSERT_EQUAL(GPIO_PIN_SET, rec0->state);

    /* 第二次：RESET */
    WritePinRecord *rec1 = mock_hal_write_pin_get_record(1);
    TEST_ASSERT_NOT_NULL(rec1);
    TEST_ASSERT_EQUAL(GPIO_PIN_RESET, rec1->state);
}

/**
 * @brief 综合：三种操作全部调用，验证互不干扰
 */
TEST_CASE(all_three_operations_independent)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0001u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);
    Int_led_turn_off(&led);
    Int_led_toggle(&led);

    TEST_ASSERT_EQUAL(2, mock_hal_write_pin_get_count());
    TEST_ASSERT_EQUAL(1, mock_hal_toggle_pin_get_count());
}

/**
 * @brief 边界：pin = 0xFFFF（最大 pin 值）
 */
TEST_CASE(boundary_max_pin_value)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0xFFFFu;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_on(&led);
    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL((uint16_t)0xFFFFu, rec->pin);
}

/**
 * @brief 边界：pin = 0x0000（最小 pin 值）
 */
TEST_CASE(boundary_min_pin_value)
{
    mock_hal_reset();
    GPIO_TypeDef port = 0x40011000u;
    uint16_t     pin  = (uint16_t)0x0000u;
    LED_Struct   led  = make_led(&port, pin);

    Int_led_turn_off(&led);
    WritePinRecord *rec = mock_hal_write_pin_get_record(0);
    TEST_ASSERT_NOT_NULL(rec);
    TEST_ASSERT_EQUAL((uint16_t)0x0000u, rec->pin);
}

/* ================================================================
 * 测试套件入口
 * ================================================================ */

TEST_SUITE_BEGIN()

    printf("\n--- Int_led_turn_on tests ---\n");
    RUN_TEST(turn_on_calls_WritePin_once);
    RUN_TEST(turn_on_passes_correct_port);
    RUN_TEST(turn_on_passes_correct_pin);
    RUN_TEST(turn_on_sets_pin_high);
    RUN_TEST(turn_on_different_port_pin);

    printf("\n--- Int_led_turn_off tests ---\n");
    RUN_TEST(turn_off_calls_WritePin_once);
    RUN_TEST(turn_off_passes_correct_port);
    RUN_TEST(turn_off_passes_correct_pin);
    RUN_TEST(turn_off_sets_pin_low);

    printf("\n--- Int_led_toggle tests ---\n");
    RUN_TEST(toggle_calls_TogglePin_once);
    RUN_TEST(toggle_passes_correct_port);
    RUN_TEST(toggle_passes_correct_pin);
    RUN_TEST(toggle_multiple_calls);
    RUN_TEST(toggle_does_not_call_WritePin);

    printf("\n--- Integration / Boundary tests ---\n");
    RUN_TEST(turn_on_off_independent);
    RUN_TEST(all_three_operations_independent);
    RUN_TEST(boundary_max_pin_value);
    RUN_TEST(boundary_min_pin_value);

TEST_SUITE_END()
