//==============================================================================
// Time Library - Utility Functions
//------------------------------------------------------------------------------
//! @file
//! @brief Utility functions for datetime operations
//!
//! Provides functions for:
//! - Converting between epoch time and datetime structures
//! - DateTime arithmetic (add, subtract, compare)
//! - Formatting and parsing
//! - Essential for event checking, schedulers, non-blocking sleep, etc.
//------------------------------------------------------------------------------

#ifndef TIME_LIB_UTILS_H
#define TIME_LIB_UTILS_H

#ifdef __cplusplus
extern "C" {
#endif

// Includes ====================================================================
#include <stdint.h>
#include <stdbool.h>

// Type Definitions ============================================================

/**
 * @brief DateTime structure
 * 
 * Complete datetime format with year, month, day, hour, minute, second, milliseconds
 */
typedef struct {
    uint16_t u16Year;          //!< Year (e.g., 2025)
    uint8_t u8Month;           //!< Month (1-12)
    uint8_t u8Day;             //!< Day (1-31)
    uint8_t u8Hour;            //!< Hour (0-23)
    uint8_t u8Minute;          //!< Minute (0-59)
    uint8_t u8Second;          //!< Second (0-59)
    uint16_t u16Milliseconds;  //!< Milliseconds (0-999)
} sDateTime_t;

/**
 * @brief Time difference structure
 * 
 * Represents the difference between two datetime values
 */
typedef struct {
    int32_t i32Years;          //!< Years difference
    int32_t i32Months;         //!< Months difference
    int32_t i32Days;           //!< Days difference
    int32_t i32Hours;          //!< Hours difference
    int32_t i32Minutes;        //!< Minutes difference
    int32_t i32Seconds;        //!< Seconds difference
    int32_t i32Milliseconds;   //!< Milliseconds difference
    int64_t i64TotalMs;        //!< Total difference in milliseconds
} sTimeDifference_t;

// Function Prototypes =========================================================

//==============================================================================
// Conversion Functions
//==============================================================================

/**
 * @brief Convert epoch time (seconds) to datetime structure
 * @param u64EpochSec Epoch time in seconds
 * @param psDateTime Output datetime structure
 * @return bool true on success
 */
bool bTimeUtils_EpochSecToDateTime(uint64_t u64EpochSec, sDateTime_t *psDateTime);

/**
 * @brief Convert epoch time (milliseconds) to datetime structure
 * @param u64EpochMs Epoch time in milliseconds
 * @param psDateTime Output datetime structure
 * @return bool true on success
 */
bool bTimeUtils_EpochMsToDateTime(uint64_t u64EpochMs, sDateTime_t *psDateTime);

/**
 * @brief Convert datetime structure to epoch time (seconds)
 * @param psDateTime Input datetime structure
 * @param pu64EpochSec Output epoch time in seconds
 * @return bool true on success
 */
bool bTimeUtils_DateTimeToEpochSec(const sDateTime_t *psDateTime, uint64_t *pu64EpochSec);

/**
 * @brief Convert datetime structure to epoch time (milliseconds)
 * @param psDateTime Input datetime structure
 * @param pu64EpochMs Output epoch time in milliseconds
 * @return bool true on success
 */
bool bTimeUtils_DateTimeToEpochMs(const sDateTime_t *psDateTime, uint64_t *pu64EpochMs);

//==============================================================================
// DateTime Arithmetic
//==============================================================================

/**
 * @brief Calculate difference between two datetime values
 * @param psDateTime1 First datetime (later time)
 * @param psDateTime2 Second datetime (earlier time)
 * @param psDifference Output time difference structure
 * @return bool true on success
 */
bool bTimeUtils_DateTimeDifference(const sDateTime_t *psDateTime1, 
                                    const sDateTime_t *psDateTime2,
                                    sTimeDifference_t *psDifference);

/**
 * @brief Add milliseconds to datetime
 * @param psDateTime Input/output datetime structure
 * @param i64Milliseconds Milliseconds to add (can be negative)
 * @return bool true on success
 */
bool bTimeUtils_AddMilliseconds(sDateTime_t *psDateTime, int64_t i64Milliseconds);

/**
 * @brief Add seconds to datetime
 * @param psDateTime Input/output datetime structure
 * @param i64Seconds Seconds to add (can be negative)
 * @return bool true on success
 */
bool bTimeUtils_AddSeconds(sDateTime_t *psDateTime, int64_t i64Seconds);

/**
 * @brief Add minutes to datetime
 * @param psDateTime Input/output datetime structure
 * @param i32Minutes Minutes to add (can be negative)
 * @return bool true on success
 */
bool bTimeUtils_AddMinutes(sDateTime_t *psDateTime, int32_t i32Minutes);

/**
 * @brief Add hours to datetime
 * @param psDateTime Input/output datetime structure
 * @param i32Hours Hours to add (can be negative)
 * @return bool true on success
 */
bool bTimeUtils_AddHours(sDateTime_t *psDateTime, int32_t i32Hours);

/**
 * @brief Add days to datetime
 * @param psDateTime Input/output datetime structure
 * @param i32Days Days to add (can be negative)
 * @return bool true on success
 */
bool bTimeUtils_AddDays(sDateTime_t *psDateTime, int32_t i32Days);

//==============================================================================
// Comparison Functions
//==============================================================================

/**
 * @brief Compare two datetime values
 * @param psDateTime1 First datetime
 * @param psDateTime2 Second datetime
 * @return int Negative if dt1 < dt2, 0 if equal, positive if dt1 > dt2
 */
int iTimeUtils_CompareDateTime(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2);

/**
 * @brief Check if datetime1 is before datetime2
 * @param psDateTime1 First datetime
 * @param psDateTime2 Second datetime
 * @return bool true if dt1 < dt2
 */
bool bTimeUtils_IsBefore(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2);

/**
 * @brief Check if datetime1 is after datetime2
 * @param psDateTime1 First datetime
 * @param psDateTime2 Second datetime
 * @return bool true if dt1 > dt2
 */
bool bTimeUtils_IsAfter(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2);

/**
 * @brief Check if two datetime values are equal
 * @param psDateTime1 First datetime
 * @param psDateTime2 Second datetime
 * @return bool true if equal
 */
bool bTimeUtils_IsEqual(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2);

//==============================================================================
// Utility Functions
//==============================================================================

/**
 * @brief Get current datetime from time interface
 * @param psDateTime Output datetime structure
 * @return bool true on success
 */
bool bTimeUtils_GetCurrentDateTime(sDateTime_t *psDateTime);

/**
 * @brief Check if datetime is valid
 * @param psDateTime DateTime to validate
 * @return bool true if valid
 */
bool bTimeUtils_IsValidDateTime(const sDateTime_t *psDateTime);

/**
 * @brief Get number of days in a month
 * @param u16Year Year
 * @param u8Month Month (1-12)
 * @return uint8_t Number of days (28-31)
 */
uint8_t u8TimeUtils_DaysInMonth(uint16_t u16Year, uint8_t u8Month);

/**
 * @brief Check if year is a leap year
 * @param u16Year Year to check
 * @return bool true if leap year
 */
bool bTimeUtils_IsLeapYear(uint16_t u16Year);

/**
 * @brief Format datetime to string (ISO 8601 format)
 * @param psDateTime DateTime to format
 * @param pcBuffer Output buffer
 * @param u32BufferSize Buffer size
 * @return bool true on success
 */
bool bTimeUtils_FormatDateTime(const sDateTime_t *psDateTime, char *pcBuffer, uint32_t u32BufferSize);

/**
 * @brief Parse string to datetime (ISO 8601 format: YYYY-MM-DD HH:MM:SS.mmm)
 * @param pcString Input string
 * @param psDateTime Output datetime structure
 * @return bool true on success
 */
bool bTimeUtils_ParseDateTime(const char *pcString, sDateTime_t *psDateTime);

#ifdef __cplusplus
}
#endif

#endif // TIME_LIB_UTILS_H

