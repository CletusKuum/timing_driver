//==============================================================================
// Time Library - Utility Functions Implementation
//------------------------------------------------------------------------------
//! @file
//! @brief Implementation of datetime utility functions
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "timeLib_utils.h"
#include "timeLib.h"
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <stddef.h>

// Macros ======================================================================
#define SECONDS_PER_DAY 86400ULL
#define SECONDS_PER_HOUR 3600ULL
#define SECONDS_PER_MINUTE 60ULL
#define MILLISECONDS_PER_SECOND 1000ULL
#define MILLISECONDS_PER_DAY (SECONDS_PER_DAY * MILLISECONDS_PER_SECOND)
#define MILLISECONDS_PER_HOUR (SECONDS_PER_HOUR * MILLISECONDS_PER_SECOND)
#define MILLISECONDS_PER_MINUTE (SECONDS_PER_MINUTE * MILLISECONDS_PER_SECOND)

// Private Function Prototypes ================================================
static bool bIsLeapYear(uint16_t u16Year);
static uint8_t u8DaysInMonth(uint16_t u16Year, uint8_t u8Month);

// Conversion Functions ========================================================

bool bTimeUtils_EpochSecToDateTime(uint64_t u64EpochSec, sDateTime_t *psDateTime)
{
    if (psDateTime == NULL)
    {
        return false;
    }
    
    time_t tTime = (time_t)u64EpochSec;
    struct tm *psTm = localtime(&tTime); // Use localtime for consistency
    
    if (psTm == NULL)
    {
        return false;
    }
    
    psDateTime->u16Year = (uint16_t)(psTm->tm_year + 1900);
    psDateTime->u8Month = (uint8_t)(psTm->tm_mon + 1);
    psDateTime->u8Day = (uint8_t)psTm->tm_mday;
    psDateTime->u8Hour = (uint8_t)psTm->tm_hour;
    psDateTime->u8Minute = (uint8_t)psTm->tm_min;
    psDateTime->u8Second = (uint8_t)psTm->tm_sec;
    psDateTime->u16Milliseconds = 0;
    
    return true;
}

bool bTimeUtils_EpochMsToDateTime(uint64_t u64EpochMs, sDateTime_t *psDateTime)
{
    if (psDateTime == NULL)
    {
        return false;
    }
    
    uint64_t u64EpochSec = u64EpochMs / MILLISECONDS_PER_SECOND;
    uint16_t u16Ms = (uint16_t)(u64EpochMs % MILLISECONDS_PER_SECOND);
    
    if (!bTimeUtils_EpochSecToDateTime(u64EpochSec, psDateTime))
    {
        return false;
    }
    
    psDateTime->u16Milliseconds = u16Ms;
    return true;
}

bool bTimeUtils_DateTimeToEpochSec(const sDateTime_t *psDateTime, uint64_t *pu64EpochSec)
{
    if (psDateTime == NULL || pu64EpochSec == NULL)
    {
        return false;
    }
    
    if (!bTimeUtils_IsValidDateTime(psDateTime))
    {
        return false;
    }
    
    struct tm sTm = {0};
    sTm.tm_year = psDateTime->u16Year - 1900;
    sTm.tm_mon = psDateTime->u8Month - 1;
    sTm.tm_mday = psDateTime->u8Day;
    sTm.tm_hour = psDateTime->u8Hour;
    sTm.tm_min = psDateTime->u8Minute;
    sTm.tm_sec = psDateTime->u8Second;
    sTm.tm_isdst = -1; // Let system determine DST
    
    time_t tTime = mktime(&sTm);
    if (tTime == -1)
    {
        return false;
    }
    
    *pu64EpochSec = (uint64_t)tTime;
    return true;
}

bool bTimeUtils_DateTimeToEpochMs(const sDateTime_t *psDateTime, uint64_t *pu64EpochMs)
{
    if (psDateTime == NULL || pu64EpochMs == NULL)
    {
        return false;
    }
    
    uint64_t u64EpochSec = 0;
    if (!bTimeUtils_DateTimeToEpochSec(psDateTime, &u64EpochSec))
    {
        return false;
    }
    
    *pu64EpochMs = u64EpochSec * MILLISECONDS_PER_SECOND + psDateTime->u16Milliseconds;
    return true;
}

// DateTime Arithmetic ========================================================

bool bTimeUtils_DateTimeDifference(const sDateTime_t *psDateTime1, 
                                    const sDateTime_t *psDateTime2,
                                    sTimeDifference_t *psDifference)
{
    if (psDateTime1 == NULL || psDateTime2 == NULL || psDifference == NULL)
    {
        return false;
    }
    
    uint64_t u64EpochMs1 = 0;
    uint64_t u64EpochMs2 = 0;
    
    if (!bTimeUtils_DateTimeToEpochMs(psDateTime1, &u64EpochMs1) ||
        !bTimeUtils_DateTimeToEpochMs(psDateTime2, &u64EpochMs2))
    {
        return false;
    }
    
    int64_t i64DiffMs = (int64_t)u64EpochMs1 - (int64_t)u64EpochMs2;
    psDifference->i64TotalMs = i64DiffMs;
    
    // Convert to components
    bool bNegative = (i64DiffMs < 0);
    uint64_t u64AbsDiff = (uint64_t)(bNegative ? -i64DiffMs : i64DiffMs);
    
    psDifference->i32Milliseconds = (int32_t)(u64AbsDiff % MILLISECONDS_PER_SECOND);
    if (bNegative) psDifference->i32Milliseconds = -psDifference->i32Milliseconds;
    
    uint64_t u64DiffSec = u64AbsDiff / MILLISECONDS_PER_SECOND;
    psDifference->i32Seconds = (int32_t)(u64DiffSec % SECONDS_PER_MINUTE);
    if (bNegative) psDifference->i32Seconds = -psDifference->i32Seconds;
    
    uint64_t u64DiffMin = u64DiffSec / SECONDS_PER_MINUTE;
    psDifference->i32Minutes = (int32_t)(u64DiffMin % 60);
    if (bNegative) psDifference->i32Minutes = -psDifference->i32Minutes;
    
    uint64_t u64DiffHour = u64DiffMin / 60;
    psDifference->i32Hours = (int32_t)(u64DiffHour % 24);
    if (bNegative) psDifference->i32Hours = -psDifference->i32Hours;
    
    uint64_t u64DiffDays = u64DiffHour / 24;
    psDifference->i32Days = (int32_t)u64DiffDays;
    if (bNegative) psDifference->i32Days = -psDifference->i32Days;
    
    // Approximate months and years (not exact due to variable month lengths)
    psDifference->i32Months = (int32_t)(u64DiffDays / 30);
    if (bNegative) psDifference->i32Months = -psDifference->i32Months;
    
    psDifference->i32Years = (int32_t)(u64DiffDays / 365);
    if (bNegative) psDifference->i32Years = -psDifference->i32Years;
    
    return true;
}

bool bTimeUtils_AddMilliseconds(sDateTime_t *psDateTime, int64_t i64Milliseconds)
{
    if (psDateTime == NULL)
    {
        return false;
    }
    
    uint64_t u64EpochMs = 0;
    if (!bTimeUtils_DateTimeToEpochMs(psDateTime, &u64EpochMs))
    {
        return false;
    }
    
    int64_t i64NewMs = (int64_t)u64EpochMs + i64Milliseconds;
    if (i64NewMs < 0)
    {
        return false; // Can't go before epoch
    }
    
    return bTimeUtils_EpochMsToDateTime((uint64_t)i64NewMs, psDateTime);
}

bool bTimeUtils_AddSeconds(sDateTime_t *psDateTime, int64_t i64Seconds)
{
    return bTimeUtils_AddMilliseconds(psDateTime, i64Seconds * MILLISECONDS_PER_SECOND);
}

bool bTimeUtils_AddMinutes(sDateTime_t *psDateTime, int32_t i32Minutes)
{
    return bTimeUtils_AddMilliseconds(psDateTime, (int64_t)i32Minutes * MILLISECONDS_PER_MINUTE);
}

bool bTimeUtils_AddHours(sDateTime_t *psDateTime, int32_t i32Hours)
{
    return bTimeUtils_AddMilliseconds(psDateTime, (int64_t)i32Hours * MILLISECONDS_PER_HOUR);
}

bool bTimeUtils_AddDays(sDateTime_t *psDateTime, int32_t i32Days)
{
    return bTimeUtils_AddMilliseconds(psDateTime, (int64_t)i32Days * MILLISECONDS_PER_DAY);
}

// Comparison Functions =======================================================

int iTimeUtils_CompareDateTime(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2)
{
    if (psDateTime1 == NULL || psDateTime2 == NULL)
    {
        return 0;
    }
    
    uint64_t u64EpochMs1 = 0;
    uint64_t u64EpochMs2 = 0;
    
    if (!bTimeUtils_DateTimeToEpochMs(psDateTime1, &u64EpochMs1) ||
        !bTimeUtils_DateTimeToEpochMs(psDateTime2, &u64EpochMs2))
    {
        return 0;
    }
    
    if (u64EpochMs1 < u64EpochMs2) return -1;
    if (u64EpochMs1 > u64EpochMs2) return 1;
    return 0;
}

bool bTimeUtils_IsBefore(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2)
{
    return iTimeUtils_CompareDateTime(psDateTime1, psDateTime2) < 0;
}

bool bTimeUtils_IsAfter(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2)
{
    return iTimeUtils_CompareDateTime(psDateTime1, psDateTime2) > 0;
}

bool bTimeUtils_IsEqual(const sDateTime_t *psDateTime1, const sDateTime_t *psDateTime2)
{
    return iTimeUtils_CompareDateTime(psDateTime1, psDateTime2) == 0;
}

// Utility Functions ===========================================================

bool bTimeUtils_GetCurrentDateTime(sDateTime_t *psDateTime)
{
    if (psDateTime == NULL)
    {
        return false;
    }
    
    const sTimeInterface_t *psTimeInterface = psHalGetTimeInterface();
    if (psTimeInterface == NULL || psTimeInterface->u64HalGetTimeMillisecFunc == NULL)
    {
        return false;
    }
    
    uint64_t u64EpochMs = psTimeInterface->u64HalGetTimeMillisecFunc();
    return bTimeUtils_EpochMsToDateTime(u64EpochMs, psDateTime);
}

bool bTimeUtils_IsValidDateTime(const sDateTime_t *psDateTime)
{
    if (psDateTime == NULL)
    {
        return false;
    }
    
    // Check year (reasonable range)
    if (psDateTime->u16Year < 1970 || psDateTime->u16Year > 2100)
    {
        return false;
    }
    
    // Check month
    if (psDateTime->u8Month < 1 || psDateTime->u8Month > 12)
    {
        return false;
    }
    
    // Check day
    uint8_t u8MaxDays = u8DaysInMonth(psDateTime->u16Year, psDateTime->u8Month);
    if (psDateTime->u8Day < 1 || psDateTime->u8Day > u8MaxDays)
    {
        return false;
    }
    
    // Check hour
    if (psDateTime->u8Hour > 23)
    {
        return false;
    }
    
    // Check minute
    if (psDateTime->u8Minute > 59)
    {
        return false;
    }
    
    // Check second
    if (psDateTime->u8Second > 59)
    {
        return false;
    }
    
    // Check milliseconds
    if (psDateTime->u16Milliseconds > 999)
    {
        return false;
    }
    
    return true;
}

uint8_t u8TimeUtils_DaysInMonth(uint16_t u16Year, uint8_t u8Month)
{
    return u8DaysInMonth(u16Year, u8Month);
}

bool bTimeUtils_IsLeapYear(uint16_t u16Year)
{
    return bIsLeapYear(u16Year);
}

bool bTimeUtils_FormatDateTime(const sDateTime_t *psDateTime, char *pcBuffer, uint32_t u32BufferSize)
{
    if (psDateTime == NULL || pcBuffer == NULL || u32BufferSize < 24)
    {
        return false;
    }
    
    // Format: YYYY-MM-DD HH:MM:SS.mmm
    int iWritten = snprintf(pcBuffer, u32BufferSize, 
                           "%04d-%02d-%02d %02d:%02d:%02d.%03d",
                           psDateTime->u16Year,
                           psDateTime->u8Month,
                           psDateTime->u8Day,
                           psDateTime->u8Hour,
                           psDateTime->u8Minute,
                           psDateTime->u8Second,
                           psDateTime->u16Milliseconds);
    
    return (iWritten > 0 && (uint32_t)iWritten < u32BufferSize);
}

bool bTimeUtils_ParseDateTime(const char *pcString, sDateTime_t *psDateTime)
{
    if (pcString == NULL || psDateTime == NULL)
    {
        return false;
    }
    
    // Parse format: YYYY-MM-DD HH:MM:SS.mmm
    int iYear, iMonth, iDay, iHour, iMinute, iSecond, iMilliseconds;
    
    int iScanned = sscanf(pcString, "%d-%d-%d %d:%d:%d.%d",
                          &iYear, &iMonth, &iDay,
                          &iHour, &iMinute, &iSecond, &iMilliseconds);
    
    if (iScanned < 6) // At least 6 fields required
    {
        return false;
    }
    
    psDateTime->u16Year = (uint16_t)iYear;
    psDateTime->u8Month = (uint8_t)iMonth;
    psDateTime->u8Day = (uint8_t)iDay;
    psDateTime->u8Hour = (uint8_t)iHour;
    psDateTime->u8Minute = (uint8_t)iMinute;
    psDateTime->u8Second = (uint8_t)iSecond;
    psDateTime->u16Milliseconds = (iScanned >= 7) ? (uint16_t)iMilliseconds : 0;
    
    return bTimeUtils_IsValidDateTime(psDateTime);
}

// Private Functions ===========================================================

static bool bIsLeapYear(uint16_t u16Year)
{
    return ((u16Year % 4 == 0) && (u16Year % 100 != 0)) || (u16Year % 400 == 0);
}

static uint8_t u8DaysInMonth(uint16_t u16Year, uint8_t u8Month)
{
    static const uint8_t au8DaysPerMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (u8Month < 1 || u8Month > 12)
    {
        return 0;
    }
    
    uint8_t u8Days = au8DaysPerMonth[u8Month - 1];
    
    // February in leap year
    if (u8Month == 2 && bIsLeapYear(u16Year))
    {
        u8Days = 29;
    }
    
    return u8Days;
}

