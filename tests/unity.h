//==============================================================================
// Unity Test Framework - Minimal Header
//------------------------------------------------------------------------------
//! @file
//! @brief Minimal Unity test framework header for embedded C testing
//------------------------------------------------------------------------------

#ifndef UNITY_H
#define UNITY_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Test Macros ==================================================================

#define TEST_ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            printf("FAIL: %s:%d - Assertion failed: %s\n", __FILE__, __LINE__, #condition); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            printf("FAIL: %s:%d - Assertion failed: %s should be false\n", __FILE__, __LINE__, #condition); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_EQUAL(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf("FAIL: %s:%d - Expected %lld, got %lld\n", __FILE__, __LINE__, (long long)(expected), (long long)(actual)); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_NOT_EQUAL(expected, actual) \
    do { \
        if ((expected) == (actual)) { \
            printf("FAIL: %s:%d - Values should not be equal: %lld\n", __FILE__, __LINE__, (long long)(expected)); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            printf("FAIL: %s:%d - Pointer should be NULL\n", __FILE__, __LINE__); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            printf("FAIL: %s:%d - Pointer should not be NULL\n", __FILE__, __LINE__); \
            exit(1); \
        } \
    } while(0)

#define TEST_ASSERT_EQUAL_STRING(expected, actual) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            printf("FAIL: %s:%d - Expected '%s', got '%s'\n", __FILE__, __LINE__, (expected), (actual)); \
            exit(1); \
        } \
    } while(0)

// Test Runner Macros ===========================================================

#define RUN_TEST(test_func) \
    do { \
        int u32FailedBefore = g_u32TestsFailed; \
        printf("Running %s...\n", #test_func); \
        g_u32TestsRun++; \
        setUp(); \
        test_func(); \
        tearDown(); \
        if (g_u32TestsFailed > u32FailedBefore) { \
            printf("FAIL: %s\n", #test_func); \
        } else { \
            g_u32TestsPassed++; \
            printf("PASS: %s\n", #test_func); \
        } \
    } while(0)

#define SET_UP() \
    void setUp(void)

#define TEAR_DOWN() \
    void tearDown(void)

// Unity Test Runner ============================================================

static int g_u32TestsRun = 0;
static int g_u32TestsPassed = 0;
static int g_u32TestsFailed = 0;

#define UNITY_BEGIN() \
    do { \
        printf("\n========================================\n"); \
        printf("Unity Test Runner\n"); \
        printf("========================================\n\n"); \
        g_u32TestsRun = 0; \
        g_u32TestsPassed = 0; \
        g_u32TestsFailed = 0; \
    } while(0)

#define UNITY_END() \
    do { \
        printf("\n========================================\n"); \
        printf("Test Results: %d run, %d passed, %d failed\n", g_u32TestsRun, g_u32TestsPassed, g_u32TestsFailed); \
        printf("========================================\n"); \
        return (g_u32TestsFailed == 0) ? 0 : 1; \
    } while(0)

// Internal macros for test counting
#define TEST_PASS() \
    do { \
        g_u32TestsRun++; \
        g_u32TestsPassed++; \
    } while(0)

#define TEST_FAIL() \
    do { \
        g_u32TestsRun++; \
        g_u32TestsFailed++; \
    } while(0)

// Override assertion macros to count tests
#undef TEST_ASSERT_TRUE
#define TEST_ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            printf("FAIL: %s:%d - Assertion failed: %s\n", __FILE__, __LINE__, #condition); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_FALSE
#define TEST_ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            printf("FAIL: %s:%d - Assertion failed: %s should be false\n", __FILE__, __LINE__, #condition); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_EQUAL
#define TEST_ASSERT_EQUAL(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf("FAIL: %s:%d - Expected %lld, got %lld\n", __FILE__, __LINE__, (long long)(expected), (long long)(actual)); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_NOT_EQUAL
#define TEST_ASSERT_NOT_EQUAL(expected, actual) \
    do { \
        if ((expected) == (actual)) { \
            printf("FAIL: %s:%d - Values should not be equal: %lld\n", __FILE__, __LINE__, (long long)(expected)); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_NULL
#define TEST_ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            printf("FAIL: %s:%d - Pointer should be NULL\n", __FILE__, __LINE__); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_NOT_NULL
#define TEST_ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            printf("FAIL: %s:%d - Pointer should not be NULL\n", __FILE__, __LINE__); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#undef TEST_ASSERT_EQUAL_STRING
#define TEST_ASSERT_EQUAL_STRING(expected, actual) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            printf("FAIL: %s:%d - Expected '%s', got '%s'\n", __FILE__, __LINE__, (expected), (actual)); \
            g_u32TestsFailed++; \
            tearDown(); \
            return; \
        } \
    } while(0)

#endif // UNITY_H

