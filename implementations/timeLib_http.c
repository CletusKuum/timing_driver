//==============================================================================
// Time Library - HTTP Implementation (Simulator)
//------------------------------------------------------------------------------
//! @file
//! @brief HTTP time implementation for Python simulator
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "../timeLib.h"
#include "../common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#else
#include <unistd.h>
#endif

// Static Variables ============================================================
static bool bHTTPInitialized = false;
static uint64_t u64CachedTimeSec = 0;
static uint64_t u64CachedTimeMs = 0;
static uint64_t u64LastUpdateTime = 0;  // System time when we last fetched from HTTP
static uint64_t u64CachedEpochMs = 0;   // Epoch time we fetched from HTTP
static const uint64_t CACHE_TIMEOUT_MS = 1000; // Cache for 1 second

// Private Function Prototypes ================================================
static eRetType_t eHTTP_MakeRequest(const char *pcURL, char **ppcResponse);
static uint64_t u64GetCurrentTimeMs(void);

// Functions ===================================================================

/**
 * @brief Initialize the HTTP time interface
 * Tests connection to the server on initialization
 */
void vTimeHTTPInit(void)
{
    bHTTPInitialized = true;
    
    // Test connection to server
    char *pcTestResponse = NULL;
    printf("[HTTP] Initializing HTTP time source...\n");
    printf("[HTTP] Connecting to: http://localhost:8080/api/time\n");
    
    if (eHTTP_MakeRequest("http://localhost:8080/api/time", &pcTestResponse) == RET_TYPE_SUCCESS && pcTestResponse != NULL)
    {
        printf("[HTTP] [OK] Server connection successful!\n");
        printf("[HTTP] Response: %s\n", pcTestResponse);
        free(pcTestResponse);
    }
    else
    {
        printf("[HTTP] [ERROR] Warning: Could not connect to server!\n");
        printf("[HTTP] Make sure Python simulator is running: python time_simulator_simple.py\n");
        printf("[HTTP] Falling back to system time if server unavailable.\n");
    }
}

/**
 * @brief Get current time in seconds from HTTP simulator
 */
uint64_t u64TimeHTTPGetTimeSec(void)
{
    if (!bHTTPInitialized)
    {
        return 0;
    }
    
    // Check cache - if still valid, advance time based on elapsed system time
    uint64_t u64CurrentTime = u64GetCurrentTimeMs();
    if ((u64CurrentTime - u64LastUpdateTime) < CACHE_TIMEOUT_MS && u64CachedEpochMs > 0)
    {
        // Time has advanced since last fetch - add elapsed time to cached epoch
        uint64_t u64ElapsedMs = u64CurrentTime - u64LastUpdateTime;
        uint64_t u64CurrentEpochMs = u64CachedEpochMs + u64ElapsedMs;
        return u64CurrentEpochMs / 1000ULL;
    }
    
    // Make HTTP request
    char *pcResponse = NULL;
    if (eHTTP_MakeRequest("http://localhost:8080/api/time", &pcResponse) == RET_TYPE_SUCCESS && pcResponse != NULL)
    {
        // Parse JSON response: {"year":2025,"month":1,"day":19,"hour":14,"minute":30,"second":45,"milliseconds":123}
        // Handle both with and without spaces: {"year": 2025, ...} or {"year":2025,...}
        int iYear, iMonth, iDay, iHour, iMinute, iSecond, iMilliseconds;
        bool bParsed = false;
        
        // Try parsing with spaces first (Python json.dumps format)
        if (sscanf(pcResponse, "{\"year\": %d, \"month\": %d, \"day\": %d, \"hour\": %d, \"minute\": %d, \"second\": %d, \"milliseconds\": %d}",
                   &iYear, &iMonth, &iDay, &iHour, &iMinute, &iSecond, &iMilliseconds) == 7)
        {
            bParsed = true;
        }
        // Try parsing without spaces (compact format)
        else if (sscanf(pcResponse, "{\"year\":%d,\"month\":%d,\"day\":%d,\"hour\":%d,\"minute\":%d,\"second\":%d,\"milliseconds\":%d}",
                       &iYear, &iMonth, &iDay, &iHour, &iMinute, &iSecond, &iMilliseconds) == 7)
        {
            bParsed = true;
        }
        
        if (bParsed)
        {
            // Convert to epoch time
            struct tm sTime = {0};
            sTime.tm_year = iYear - 1900;
            sTime.tm_mon = iMonth - 1;
            sTime.tm_mday = iDay;
            sTime.tm_hour = iHour;
            sTime.tm_min = iMinute;
            sTime.tm_sec = iSecond;
            
            time_t tTime = mktime(&sTime);
            u64CachedTimeSec = (uint64_t)tTime;
            u64CachedTimeMs = (uint64_t)tTime * 1000ULL + (uint64_t)iMilliseconds;
            u64CachedEpochMs = u64CachedTimeMs;  // Store the epoch time we fetched
            u64LastUpdateTime = u64CurrentTime;  // Store when we fetched it
            
            free(pcResponse);
            return u64CachedTimeSec;
        }
        
        free(pcResponse);
    }
    
    // Use cached value if available
    if (u64CachedTimeSec > 0)
    {
        return u64CachedTimeSec;
    }
    
    // Fallback to system time
    return (uint64_t)time(NULL);
}

/**
 * @brief Get current time in milliseconds from HTTP simulator
 */
uint64_t u64TimeHTTPGetTimeMillisec(void)
{
    if (!bHTTPInitialized)
    {
        return 0;
    }
    
    // Check cache - if still valid, advance time based on elapsed system time
    uint64_t u64CurrentTime = u64GetCurrentTimeMs();
    if ((u64CurrentTime - u64LastUpdateTime) < CACHE_TIMEOUT_MS && u64CachedEpochMs > 0)
    {
        // Time has advanced since last fetch - add elapsed time to cached epoch
        uint64_t u64ElapsedMs = u64CurrentTime - u64LastUpdateTime;
        return u64CachedEpochMs + u64ElapsedMs;
    }
    
    // Update cache by calling seconds function
    u64TimeHTTPGetTimeSec();
    
    // Recalculate with elapsed time
    if (u64CachedEpochMs > 0)
    {
        uint64_t u64ElapsedMs = u64GetCurrentTimeMs() - u64LastUpdateTime;
        return u64CachedEpochMs + u64ElapsedMs;
    }
    
    return u64CachedTimeMs;
}

// Private Functions ==========================================================

static eRetType_t eHTTP_MakeRequest(const char *pcURL, char **ppcResponse)
{
    if (pcURL == NULL || ppcResponse == NULL)
    {
        return RET_TYPE_NULL_POINTER;
    }

#ifdef _WIN32
    // Use WinHTTP on Windows
    HINTERNET hSession = NULL;
    HINTERNET hConnect = NULL;
    HINTERNET hRequest = NULL;
    eRetType_t eRet = RET_TYPE_FAIL;

    hSession = WinHttpOpen(L"TimeLib/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                           WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (hSession == NULL) goto winhttp_cleanup;

    // Set timeout (5 seconds)
    DWORD dwTimeout = 5000;
    WinHttpSetTimeouts(hSession, dwTimeout, dwTimeout, dwTimeout, dwTimeout);

    hConnect = WinHttpConnect(hSession, L"localhost", 8080, 0);
    if (hConnect == NULL) goto winhttp_cleanup;

    hRequest = WinHttpOpenRequest(hConnect, L"GET", L"/api/time", NULL,
                                  WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
    if (hRequest == NULL) goto winhttp_cleanup;
    
    WinHttpSetTimeouts(hRequest, dwTimeout, dwTimeout, dwTimeout, dwTimeout);

    if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0))
        goto winhttp_cleanup;

    if (!WinHttpReceiveResponse(hRequest, NULL))
        goto winhttp_cleanup;

    // Read response
    DWORD dwBytesAvailable = 0;
    DWORD dwBytesRead = 0;
    char *pcBuffer = NULL;
    DWORD dwTotalBytesRead = 0;
    DWORD dwBufferSize = 1024;

    pcBuffer = (char *)malloc(dwBufferSize);
    if (pcBuffer == NULL) goto winhttp_cleanup;

    do
    {
        if (!WinHttpQueryDataAvailable(hRequest, &dwBytesAvailable)) break;
        if (dwBytesAvailable == 0) break;

        if (dwTotalBytesRead + dwBytesAvailable > dwBufferSize)
        {
            dwBufferSize = dwTotalBytesRead + dwBytesAvailable + 1;
            char *pcNewBuffer = (char *)realloc(pcBuffer, dwBufferSize);
            if (pcNewBuffer == NULL) break;
            pcBuffer = pcNewBuffer;
        }

        if (!WinHttpReadData(hRequest, pcBuffer + dwTotalBytesRead, dwBytesAvailable, &dwBytesRead))
            break;

        dwTotalBytesRead += dwBytesRead;
    } while (dwBytesAvailable > 0);

    if (dwTotalBytesRead > 0)
    {
        pcBuffer[dwTotalBytesRead] = '\0';
        *ppcResponse = pcBuffer;
        pcBuffer = NULL;
        eRet = RET_TYPE_SUCCESS;
    }

winhttp_cleanup:
    if (pcBuffer != NULL) free(pcBuffer);
    if (hRequest != NULL) WinHttpCloseHandle(hRequest);
    if (hConnect != NULL) WinHttpCloseHandle(hConnect);
    if (hSession != NULL) WinHttpCloseHandle(hSession);

    if (eRet == RET_TYPE_SUCCESS)
    {
        return RET_TYPE_SUCCESS;
    }
#else
    // On Linux/Mac, try curl via popen
    char acCommand[512];
    snprintf(acCommand, sizeof(acCommand), "curl -s --max-time 2 \"%s\"", pcURL);
    
    FILE *pFile = popen(acCommand, "r");
    if (pFile != NULL)
    {
        char acBuffer[1024] = {0};
        size_t u32TotalRead = 0;
        size_t u32BytesRead;
        
        while ((u32BytesRead = fread(acBuffer + u32TotalRead, 1, sizeof(acBuffer) - u32TotalRead - 1, pFile)) > 0)
        {
            u32TotalRead += u32BytesRead;
            if (u32TotalRead >= sizeof(acBuffer) - 1) break;
        }
        
        int iStatus = pclose(pFile);
        
        if (iStatus == 0 && u32TotalRead > 0)
        {
            *ppcResponse = (char *)malloc(u32TotalRead + 1);
            if (*ppcResponse != NULL)
            {
                memcpy(*ppcResponse, acBuffer, u32TotalRead);
                (*ppcResponse)[u32TotalRead] = '\0';
                return RET_TYPE_SUCCESS;
            }
        }
    }
#endif

    // Fallback: return mock data
    // Use malloc+strcpy instead of strdup for better portability (strdup is C23)
    const char *pcMockData = "{\"year\":2025,\"month\":1,\"day\":19,\"hour\":14,\"minute\":30,\"second\":45,\"milliseconds\":123}";
    size_t u32Len = strlen(pcMockData);
    *ppcResponse = (char *)malloc(u32Len + 1);
    if (*ppcResponse != NULL)
    {
        memcpy(*ppcResponse, pcMockData, u32Len + 1);
        return RET_TYPE_SUCCESS;
    }
    return RET_TYPE_MEMORY_ERROR;
}

static uint64_t u64GetCurrentTimeMs(void)
{
    return (uint64_t)(time(NULL) * 1000ULL);
}

// Export interface structure
const sTimeInterface_t sTimeInterfaceHTTP = {
    .vHalTimeInitFunc = vTimeHTTPInit,
    .u64HalGetTimeSecFunc = u64TimeHTTPGetTimeSec,
    .u64HalGetTimeMillisecFunc = u64TimeHTTPGetTimeMillisec
};

