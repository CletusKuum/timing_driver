//==============================================================================
// Time Library - Windows Time Implementation
//------------------------------------------------------------------------------
//! @file
//! @brief Windows-specific time implementation
//------------------------------------------------------------------------------

#ifdef _WIN32

// Includes ====================================================================
#include "../timeLib.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>

// Functions ===================================================================

/**
 * @brief Initialize the Windows time interface
 */
void vTimeWindowsInit(void)
{
    // Windows time doesn't need initialization
}

/**
 * @brief Get current time in seconds from Windows
 */
uint64_t u64TimeWindowsGetTimeSec(void)
{
    FILETIME ft;
    ULARGE_INTEGER uli;
    
    GetSystemTimeAsFileTime(&ft);
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    
    // Convert from 100-nanosecond intervals since 1601-01-01 to seconds since 1970-01-01
    // Windows epoch: 1601-01-01 00:00:00 UTC
    // Unix epoch: 1970-01-01 00:00:00 UTC
    // Difference: 11644473600 seconds
    return (uli.QuadPart / 10000000ULL) - 11644473600ULL;
}

/**
 * @brief Get current time in milliseconds from Windows
 */
uint64_t u64TimeWindowsGetTimeMillisec(void)
{
    FILETIME ft;
    ULARGE_INTEGER uli;
    
    GetSystemTimeAsFileTime(&ft);
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    
    // Convert from 100-nanosecond intervals since 1601-01-01 to milliseconds since 1970-01-01
    return (uli.QuadPart / 10000ULL) - 11644473600000ULL;
}

// Export interface structure
const sTimeInterface_t sTimeInterfaceWindows = {
    .vHalTimeInitFunc = vTimeWindowsInit,
    .u64HalGetTimeSecFunc = u64TimeWindowsGetTimeSec,
    .u64HalGetTimeMillisecFunc = u64TimeWindowsGetTimeMillisec
};

#endif // _WIN32

