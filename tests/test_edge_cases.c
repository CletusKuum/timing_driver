//==============================================================================
// Time Library - Edge Case Tests
//------------------------------------------------------------------------------
//! @file
//! @brief Edge case and failure scenario tests
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "unity.h"
#include "../timeLib.h"
#include "../timeLib_utils.h"
#include "../common.h"

// Test Setup ==================================================================

void setUp(void)
{
    vHalRegisterTimeInterface(NULL);
}

void tearDown(void)
{
    vHalRegisterTimeInterface(NULL);
}

// Edge Case Tests =============================================================

/**
 * @brief Test: DateTime validation - NULL pointer
 */
void test_IsValidDateTime_NullPointer(void)
{
    bool bResult = bTimeUtils_IsValidDateTime(NULL);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Year out of range (too old)
 */
void test_IsValidDateTime_YearTooOld(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 1969,  // Before epoch
        .u8Month = 1,
        .u8Day = 1,
        .u8Hour = 0,
        .u8Minute = 0,
        .u8Second = 0,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Year out of range (too far future)
 */
void test_IsValidDateTime_YearTooFuture(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2101,  // Beyond reasonable range
        .u8Month = 1,
        .u8Day = 1,
        .u8Hour = 0,
        .u8Minute = 0,
        .u8Second = 0,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid hour
 */
void test_IsValidDateTime_InvalidHour(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 24,  // Invalid hour
        .u8Minute = 0,
        .u8Second = 0,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid minute
 */
void test_IsValidDateTime_InvalidMinute(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 60,  // Invalid minute
        .u8Second = 0,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid second
 */
void test_IsValidDateTime_InvalidSecond(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 60,  // Invalid second
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Invalid milliseconds
 */
void test_IsValidDateTime_InvalidMilliseconds(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 1000  // Invalid milliseconds
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime validation - Leap year February 29
 */
void test_IsValidDateTime_LeapYearFeb29(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2024,  // Leap year
        .u8Month = 2,
        .u8Day = 29,  // Valid for leap year
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_TRUE(bResult);
}

/**
 * @brief Test: DateTime validation - Non-leap year February 29
 */
void test_IsValidDateTime_NonLeapYearFeb29(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,  // Not a leap year
        .u8Month = 2,
        .u8Day = 29,  // Invalid for non-leap year
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_IsValidDateTime(&sDateTime);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime comparison - NULL pointers
 */
void test_DateTimeCompare_NullPointers(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    int iResult1 = iTimeUtils_CompareDateTime(NULL, &sDateTime);
    int iResult2 = iTimeUtils_CompareDateTime(&sDateTime, NULL);
    int iResult3 = iTimeUtils_CompareDateTime(NULL, NULL);
    
    TEST_ASSERT_EQUAL(0, iResult1);
    TEST_ASSERT_EQUAL(0, iResult2);
    TEST_ASSERT_EQUAL(0, iResult3);
}

/**
 * @brief Test: DateTime arithmetic - Add negative seconds
 */
void test_AddSeconds_Negative(void)
{
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_AddSeconds(&sDateTime, -30);
    TEST_ASSERT_TRUE(bResult);
    TEST_ASSERT_EQUAL(15, sDateTime.u8Second); // 45 - 30 = 15
}

/**
 * @brief Test: DateTime conversion - Epoch milliseconds to DateTime
 */
void test_EpochMsToDateTime(void)
{
    sDateTime_t sDateTime;
    uint64_t u64EpochMs = 1609459200000ULL; // 2021-01-01 00:00:00.000 UTC
    
    bool bResult = bTimeUtils_EpochMsToDateTime(u64EpochMs, &sDateTime);
    TEST_ASSERT_TRUE(bResult);
    TEST_ASSERT_EQUAL(2021, sDateTime.u16Year);
    TEST_ASSERT_EQUAL(1, sDateTime.u8Month);
    TEST_ASSERT_EQUAL(1, sDateTime.u8Day);
    TEST_ASSERT_EQUAL(0, sDateTime.u16Milliseconds);
}

/**
 * @brief Test: DateTime conversion - Epoch milliseconds NULL pointer
 */
void test_EpochMsToDateTime_NullPointer(void)
{
    bool bResult = bTimeUtils_EpochMsToDateTime(1000, NULL);
    TEST_ASSERT_FALSE(bResult);
}

/**
 * @brief Test: DateTime to epoch - NULL pointers
 */
void test_DateTimeToEpochSec_NullPointers(void)
{
    uint64_t u64EpochSec;
    
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 1,
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    bool bResult1 = bTimeUtils_DateTimeToEpochSec(NULL, &u64EpochSec);
    bool bResult2 = bTimeUtils_DateTimeToEpochSec(&sDateTime, NULL);
    
    TEST_ASSERT_FALSE(bResult1);
    TEST_ASSERT_FALSE(bResult2);
}

/**
 * @brief Test: DateTime to epoch - Invalid date
 */
void test_DateTimeToEpochSec_InvalidDate(void)
{
    uint64_t u64EpochSec;
    
    sDateTime_t sDateTime = {
        .u16Year = 2025,
        .u8Month = 13,  // Invalid month
        .u8Day = 15,
        .u8Hour = 12,
        .u8Minute = 30,
        .u8Second = 45,
        .u16Milliseconds = 0
    };
    
    bool bResult = bTimeUtils_DateTimeToEpochSec(&sDateTime, &u64EpochSec);
    TEST_ASSERT_FALSE(bResult);
}

// Test Runner =================================================================

int main(void)
{
    UNITY_BEGIN();
    
    RUN_TEST(test_IsValidDateTime_NullPointer);
    RUN_TEST(test_IsValidDateTime_YearTooOld);
    RUN_TEST(test_IsValidDateTime_YearTooFuture);
    RUN_TEST(test_IsValidDateTime_InvalidHour);
    RUN_TEST(test_IsValidDateTime_InvalidMinute);
    RUN_TEST(test_IsValidDateTime_InvalidSecond);
    RUN_TEST(test_IsValidDateTime_InvalidMilliseconds);
    RUN_TEST(test_IsValidDateTime_LeapYearFeb29);
    RUN_TEST(test_IsValidDateTime_NonLeapYearFeb29);
    RUN_TEST(test_DateTimeCompare_NullPointers);
    RUN_TEST(test_AddSeconds_Negative);
    RUN_TEST(test_EpochMsToDateTime);
    RUN_TEST(test_EpochMsToDateTime_NullPointer);
    RUN_TEST(test_DateTimeToEpochSec_NullPointers);
    RUN_TEST(test_DateTimeToEpochSec_InvalidDate);
    
    UNITY_END();
}

