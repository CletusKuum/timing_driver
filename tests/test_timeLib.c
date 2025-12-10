//==============================================================================
// Time Library - Unit Tests
//------------------------------------------------------------------------------
//! @file
//! @brief Unit tests for timeLib interface and core functionality
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "unity.h"
#include "../timeLib.h"
#include "../timeLib_utils.h"
#include "../common.h"

// Test Setup ==================================================================

void setUp(void)
{
    // Reset time interface before each test
    vHalRegisterTimeInterface(NULL);
}

void tearDown(void)
{
    // Cleanup after each test
    vHalRegisterTimeInterface(NULL);
}

// Test Cases ===================================================================

// Mock time functions for testing
static uint64_t u64MockTimeSec = 1000;
static uint64_t u64MockTimeMs = 1000000;

static void vMockInit(void)
{
    // Mock init - do nothing
}

static uint64_t u64MockGetTimeSec(void)
{
    return u64MockTimeSec;
}

static uint64_t u64MockGetTimeMs(void)
{
    return u64MockTimeMs;
}

/**
 * @brief Test: Register and retrieve time interface
 */
void test_RegisterTimeInterface(void)
{
    // Create a mock interface
    sTimeInterface_t sMockInterface = {
        .vHalTimeInitFunc = vMockInit,
        .u64HalGetTimeSecFunc = u64MockGetTimeSec,
        .u64HalGetTimeMillisecFunc = u64MockGetTimeMs
    };
    
    // Register interface
    vHalRegisterTimeInterface(&sMockInterface);
    
    // Retrieve interface
    const sTimeInterface_t *psRetrieved = psHalGetTimeInterface();
    TEST_ASSERT_NOT_NULL(psRetrieved);
    TEST_ASSERT_EQUAL(&sMockInterface, psRetrieved);
}

/**
 * @brief Test: Get NULL when interface not registered
 */
void test_GetTimeInterface_NotRegistered(void)
{
    const sTimeInterface_t *psInterface = psHalGetTimeInterface();
    TEST_ASSERT_NULL(psInterface);
}

/**
 * @brief Test: Register NULL interface
 */
void test_RegisterNullInterface(void)
{
    vHalRegisterTimeInterface(NULL);
    const sTimeInterface_t *psInterface = psHalGetTimeInterface();
    TEST_ASSERT_NULL(psInterface);
}

/**
 * @brief Test: DateTime conversion - Epoch seconds to DateTime
 */
void test_EpochSecToDateTime(void)
{
    sDateTime_t sDateTime;
    uint64_t u64EpochSec = 1609459200; // 2021-01-01 00:00:00 UTC
    
    bool bResult = bTimeUtils_EpochSecToDateTime(u64EpochSec, &sDateTime);
    TEST_ASSERT_TRUE(bResult);
    TEST_ASSERT_EQUAL(2021, sDateTime.u16Year);
    TEST_ASSERT_EQUAL(1, sDateTime.u8Month);
    TEST_ASSERT_EQUAL(1, sDateTime.u8Day);
}

/**
 * @brief Test: DateTime conversion - NULL pointer handling
 */
void test_EpochSecToDateTime_NullPointer(void)
{
    bool bResult = bTimeUtils_EpochSecToDateTime(1000, NULL);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Valid date
 */
void test_IsValidDateTime_Valid(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 123
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_TRUE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid month
 */
void test_IsValidDateTime_InvalidMonth(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 13,  // Invalid month
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 123
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid day
 */
void test_IsValidDateTime_InvalidDay(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 32,  // Invalid day
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 123
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime comparison - IsAfter
 */
void test_DateTimeIsAfter(void)
{
    sDateTime_t sDateTime1 = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 123
    };
    
    sDateTime_t sDateTime2 = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 40,
        .u16Milliseconds = 123
    };
    
    bool bResult = bTimeUtils_IsAfter(&sDateTime1, &sDateTime2);
    TEST_ASSERT_TRUE(bResult);
}

/**
 * @brief Test: DateTime arithmetic - Add seconds
 */
void test_AddSeconds(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 123
    };
    
    bool bResult = bTimeUtils_AddSeconds(&sDateTime, 30);
    TEST_ASSERT_TRUE(bResult);
    TEST_ASSERT_EQUAL(15, sDateTime.u8Second); // 45 + 30 = 75, wraps to 15 (next minute)
}

// Test Runner =================================================================

int main(void)
{
    UNITY_BEGIN();
    
    RUN_TEST(test_RegisterTimeInterface);
    RUN_TEST(test_GetTimeInterface_NotRegistered);
    RUN_TEST(test_RegisterNullInterface);
    RUN_TEST(test_EpochSecToDateTime);
    RUN_TEST(test_EpochSecToDateTime_NullPointer);
    RUN_TEST(test_IsValidDateTime_Valid);
    RUN_TEST(test_IsValidDateTime_InvalidMonth);
    RUN_TEST(test_IsValidDateTime_InvalidDay);
    RUN_TEST(test_DateTimeIsAfter);
    RUN_TEST(test_AddSeconds);
    
    UNITY_END();
}

