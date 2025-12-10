//==============================================================================
// Time Library - System Time Implementation (gettimeofday)
//------------------------------------------------------------------------------
//! @file
//! @brief System time implementation using gettimeofday
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "../timeLib.h"
#include <sys/time.h>
#include <stdint.h>
#include <stddef.h>

// Functions ===================================================================

/**
 * @brief Initialize the time interface (if needed)
 */
void vTimeLibInit(void)
{
    // Initialization code, if any
    // System time doesn't need initialization
}

/**
 * @brief Get current time in seconds since epoch
 */
uint64_t u64TimeLibGetTimeSec(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec;
}

/**
 * @brief Get current time in milliseconds since epoch
 */
uint64_t u64TimeLibGetTimeMillisec(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)(tv.tv_sec * 1000ULL + tv.tv_usec / 1000);
}

// Export interface structure
const sTimeInterface_t sTimeInterfaceSystem = {
    .vHalTimeInitFunc = vTimeLibInit,
    .u64HalGetTimeSecFunc = u64TimeLibGetTimeSec,
    .u64HalGetTimeMillisecFunc = u64TimeLibGetTimeMillisec
};
