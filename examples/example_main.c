//==============================================================================
// Time Library - Complete Example
//------------------------------------------------------------------------------
//! @file
//! @brief Complete example showing time library and utility functions usage
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "../timeLib.h"
#include "../timeLib_utils.h"

// Choose your implementation for testing:
// Uncomment ONE of the following to test different time sources:

// Option 1: System time (Linux/Mac) or Windows time (Windows)
#ifdef _WIN32
#include "../implementations/timeLib_windows.h"
#define TIME_SOURCE sTimeInterfaceWindows
#else
#include "../implementations/timeLib_system.h"
#define TIME_SOURCE sTimeInterfaceSystem
#endif

// Option 2: RTC hardware (template - replace with your RTC code)
// #include "../implementations/timeLib_rtc.h"
// #define TIME_SOURCE sTimeInterfaceRTC

// // Option 3: HTTP simulator (requires Python simulator running)
// #include "../implementations/timeLib_http.h"
// #define TIME_SOURCE sTimeInterfaceHTTP

#include <stdio.h>
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// Main Function ===============================================================

int main(void)
{
    sDateTime_t sCurrentDateTime;
    sDateTime_t sFutureDateTime;
    sTimeDifference_t sDifference;
    char acBuffer[64];
    uint32_t u32LoopCount = 0;
    
    //==========================================================================
    // Register and Initialize Time Interface
    //==========================================================================
    // Change TIME_SOURCE above to test different implementations
    vHalRegisterTimeInterface(&TIME_SOURCE);
    
    const sTimeInterface_t *psTimeInterface = psHalGetTimeInterface();
    if (psTimeInterface && psTimeInterface->vHalTimeInitFunc)
    {
        psTimeInterface->vHalTimeInitFunc();
    }
    
    printf("========================================\n");
    printf("Time Library - Complete Example\n");
    printf("========================================\n\n");
    
    //==========================================================================
    // Basic Time Interface Usage (One-time)
    //==========================================================================
    printf("1. Basic Time Interface Usage:\n");
    uint64_t u64TimeSec = psTimeInterface->u64HalGetTimeSecFunc();
    uint64_t u64TimeMs = psTimeInterface->u64HalGetTimeMillisecFunc();
    printf("   Time (seconds): %llu\n", (unsigned long long)u64TimeSec);
    printf("   Time (milliseconds): %llu\n", (unsigned long long)u64TimeMs);
    
    // Show formatted time
    sDateTime_t sTestDateTime;
    if (bTimeUtils_EpochSecToDateTime(u64TimeSec, &sTestDateTime))
    {
        char acTimeStr[64];
        bTimeUtils_FormatDateTime(&sTestDateTime, acTimeStr, sizeof(acTimeStr));
        printf("   Formatted: %s\n", acTimeStr);
    }
    printf("\n");
    
    //==========================================================================
    // Main Loop - Continuous Operation
    //==========================================================================
    printf("2. Entering Main Loop (Continuous Operation):\n");
    printf("   Demonstrating event checking, schedulers, and non-blocking operations\n");
    printf("   Press Ctrl+C to exit\n\n");
    
    // Schedule initial event (5 seconds from now)
    bTimeUtils_GetCurrentDateTime(&sCurrentDateTime);
    sFutureDateTime = sCurrentDateTime;
    bTimeUtils_AddSeconds(&sFutureDateTime, 5);
    
    printf("   Event scheduled for: ");
    bTimeUtils_FormatDateTime(&sFutureDateTime, acBuffer, sizeof(acBuffer));
    printf("%s\n\n", acBuffer);
    
    while (1)
    {
        // Get current time
        bTimeUtils_GetCurrentDateTime(&sCurrentDateTime);
        
        //==========================================================================
        // Event Check - Has scheduled time been reached?
        //==========================================================================
        if (bTimeUtils_IsAfter(&sCurrentDateTime, &sFutureDateTime) || 
            bTimeUtils_IsEqual(&sCurrentDateTime, &sFutureDateTime))
        {
            printf("[EVENT] Scheduled time reached!\n");
            printf("   Current: ");
            bTimeUtils_FormatDateTime(&sCurrentDateTime, acBuffer, sizeof(acBuffer));
            printf("%s\n", acBuffer);
            
            // Calculate how long it took to execute the event
            if (bTimeUtils_DateTimeDifference(&sCurrentDateTime, &sFutureDateTime, &sDifference))
            {
                printf("   Elapsed: %lld milliseconds to execute the event\n", (long long)sDifference.i64TotalMs);
            }
            
            // Schedule next event (5 seconds from now)
            sFutureDateTime = sCurrentDateTime;
            bTimeUtils_AddSeconds(&sFutureDateTime, 5);
            
            printf("   Next event scheduled for: ");
            bTimeUtils_FormatDateTime(&sFutureDateTime, acBuffer, sizeof(acBuffer));
            printf("%s\n\n", acBuffer);
        }
        
        //==========================================================================
        // Periodic Task - Every 2 seconds
        //==========================================================================
        static sDateTime_t sLastPeriodicTime = {0};
        static bool bFirstPeriodic = true;
        
        if (bFirstPeriodic)
        {
            sLastPeriodicTime = sCurrentDateTime;
            bFirstPeriodic = false;
        }
        else
        {
            sTimeDifference_t sPeriodicDiff;
            if (bTimeUtils_DateTimeDifference(&sCurrentDateTime, &sLastPeriodicTime, &sPeriodicDiff))
            {
                if (sPeriodicDiff.i64TotalMs >= 2000) // 2 seconds
                {
                    printf("[PERIODIC] Task executed (every 2 seconds)\n");
                    printf("   Loop count: %u\n", u32LoopCount);
                    printf("   Current time: ");
                    bTimeUtils_FormatDateTime(&sCurrentDateTime, acBuffer, sizeof(acBuffer));
                    printf("%s\n\n", acBuffer);
                    
                    sLastPeriodicTime = sCurrentDateTime;
                }
            }
        }
        
        //==========================================================================
        // Non-Blocking Work
        //==========================================================================
        // Do other work here (non-blocking)
        // This loop doesn't block - it continuously checks time and executes tasks
        u32LoopCount++;
        
        // Small delay to prevent CPU spinning (optional, for demonstration)
        // In real applications, you might do actual work here instead
        #ifdef _WIN32
            Sleep(10); // 10ms delay
        #else
            usleep(10000); // 10ms delay
        #endif
    }
    
    return 0;
}
