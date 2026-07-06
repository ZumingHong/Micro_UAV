/**
 * @file    unity.h
 * @brief   Minimal Unity Test Framework for embedded C testing
 *          精简版 Unity 测试框架，用于嵌入式 C 单元测试
 */

#ifndef UNITY_H
#define UNITY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 测试统计 */
static int _test_total    = 0;
static int _test_passed   = 0;
static int _test_failed   = 0;
static const char *_current_test_name = NULL;

/* 断言宏 */
#define TEST_ASSERT(condition) \
    do { \
        _test_total++; \
        if (!(condition)) { \
            _test_failed++; \
            printf("  [FAIL] %s:%d: TEST_ASSERT(%s)\n", __FILE__, __LINE__, #condition); \
        } else { \
            _test_passed++; \
        } \
    } while (0)

#define TEST_ASSERT_EQUAL(expected, actual) \
    do { \
        _test_total++; \
        if ((expected) != (actual)) { \
            _test_failed++; \
            printf("  [FAIL] %s:%d: expected=%d, actual=%d\n", \
                   __FILE__, __LINE__, (int)(expected), (int)(actual)); \
        } else { \
            _test_passed++; \
        } \
    } while (0)

#define TEST_ASSERT_EQUAL_PTR(expected, actual) \
    do { \
        _test_total++; \
        if ((expected) != (actual)) { \
            _test_failed++; \
            printf("  [FAIL] %s:%d: expected=%p, actual=%p\n", \
                   __FILE__, __LINE__, (void*)(expected), (void*)(actual)); \
        } else { \
            _test_passed++; \
        } \
    } while (0)

#define TEST_ASSERT_NOT_NULL(ptr) \
    do { \
        _test_total++; \
        if ((ptr) == NULL) { \
            _test_failed++; \
            printf("  [FAIL] %s:%d: expected not NULL\n", __FILE__, __LINE__); \
        } else { \
            _test_passed++; \
        } \
    } while (0)

#define TEST_ASSERT_NULL(ptr) \
    do { \
        _test_total++; \
        if ((ptr) != NULL) { \
            _test_failed++; \
            printf("  [FAIL] %s:%d: expected NULL, got %p\n", __FILE__, __LINE__, (void*)(ptr)); \
        } else { \
            _test_passed++; \
        } \
    } while (0)

/* 测试用例定义 */
#define TEST_CASE(name) \
    static void test_##name(void)

/* 测试运行器 */
#define RUN_TEST(name) \
    do { \
        _current_test_name = #name; \
        printf("  RUN: %s\n", _current_test_name); \
        test_##name(); \
    } while (0)

/* 测试套件 */
#define TEST_SUITE_BEGIN() \
    int main(void) { \
        printf("\n========================================\n"); \
        printf("  Unit Tests for int_LED module\n"); \
        printf("========================================\n\n");

#define TEST_SUITE_END() \
        printf("\n========================================\n"); \
        printf("  Results: %d total, %d passed, %d failed\n", \
               _test_total, _test_passed, _test_failed); \
        printf("  Pass rate: %.1f%%\n", \
               _test_total > 0 ? (100.0f * _test_passed / _test_total) : 0.0f); \
        printf("========================================\n"); \
        return _test_failed > 0 ? 1 : 0; \
    }

#ifdef __cplusplus
}
#endif

#endif /* UNITY_H */
