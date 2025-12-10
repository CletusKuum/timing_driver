//==============================================================================
// Time Library - Configuration Header
//------------------------------------------------------------------------------
//! @file
//! @brief Compile-time configuration options for Time Library
//!
//! This header allows customization of the library for different environments:
//! - Embedded systems (disable HTTP, use static buffers)
//! - Desktop applications (enable all features)
//! - Safety-critical systems (MISRA C compliance)
//------------------------------------------------------------------------------

#ifndef TIME_LIB_CONFIG_H
#define TIME_LIB_CONFIG_H

// Feature Flags ===============================================================

/**
 * @brief Enable HTTP time source implementation
 * 
 * Set to 0 to disable HTTP support (useful for bare-metal embedded systems)
 * Set to 1 to enable HTTP support (requires network stack)
 */
#ifndef TIME_LIB_ENABLE_HTTP
#define TIME_LIB_ENABLE_HTTP 1
#endif

/**
 * @brief Enable RTC hardware time source
 * 
 * Set to 0 to disable RTC support
 * Set to 1 to enable RTC support (requires hardware implementation)
 */
#ifndef TIME_LIB_ENABLE_RTC
#define TIME_LIB_ENABLE_RTC 1
#endif

/**
 * @brief Enable system time source
 * 
 * Set to 0 to disable system time (gettimeofday/time)
 * Set to 1 to enable system time (default for most platforms)
 */
#ifndef TIME_LIB_ENABLE_SYSTEM_TIME
#define TIME_LIB_ENABLE_SYSTEM_TIME 1
#endif

// Memory Configuration ========================================================

/**
 * @brief Use static buffers instead of dynamic allocation
 * 
 * Set to 1 for embedded systems that cannot use malloc/free
 * Set to 0 to allow dynamic memory allocation (default)
 */
#ifndef TIME_LIB_USE_STATIC_BUFFERS
#define TIME_LIB_USE_STATIC_BUFFERS 0
#endif

/**
 * @brief Maximum buffer size for static allocations
 * 
 * Only used when TIME_LIB_USE_STATIC_BUFFERS is 1
 */
#ifndef TIME_LIB_STATIC_BUFFER_SIZE
#define TIME_LIB_STATIC_BUFFER_SIZE 1024
#endif

// HTTP Configuration ==========================================================

/**
 * @brief HTTP request timeout in milliseconds
 * 
 * Timeout for HTTP requests to time server
 */
#ifndef TIME_LIB_HTTP_TIMEOUT_MS
#define TIME_LIB_HTTP_TIMEOUT_MS 5000
#endif

/**
 * @brief HTTP response cache timeout in milliseconds
 * 
 * How long to cache HTTP responses before fetching new time
 */
#ifndef TIME_LIB_HTTP_CACHE_TIMEOUT_MS
#define TIME_LIB_HTTP_CACHE_TIMEOUT_MS 1000
#endif

/**
 * @brief HTTP server URL (can be overridden at runtime)
 */
#ifndef TIME_LIB_HTTP_DEFAULT_URL
#define TIME_LIB_HTTP_DEFAULT_URL "http://localhost:8080/api/time"
#endif

// Validation Configuration ====================================================

/**
 * @brief Minimum valid year
 * 
 * Dates before this year will be considered invalid
 */
#ifndef TIME_LIB_MIN_YEAR
#define TIME_LIB_MIN_YEAR 1970
#endif

/**
 * @brief Maximum valid year
 * 
 * Dates after this year will be considered invalid
 */
#ifndef TIME_LIB_MAX_YEAR
#define TIME_LIB_MAX_YEAR 2100
#endif

// Debug Configuration ========================================================

/**
 * @brief Enable debug logging
 * 
 * Set to 1 to enable debug printf statements
 * Set to 0 to disable (production builds)
 */
#ifndef TIME_LIB_DEBUG
#define TIME_LIB_DEBUG 0
#endif

// Debug macro (only active when TIME_LIB_DEBUG is 1)
#if TIME_LIB_DEBUG
#define TIME_LIB_DEBUG_PRINTF(...) printf(__VA_ARGS__)
#else
#define TIME_LIB_DEBUG_PRINTF(...) ((void)0)
#endif

// Safety Configuration =======================================================

/**
 * @brief Enable MISRA C compliance checks
 * 
 * Set to 1 to enable stricter checks for MISRA C compliance
 * Set to 0 for standard C compliance
 */
#ifndef TIME_LIB_MISRA_C_COMPLIANT
#define TIME_LIB_MISRA_C_COMPLIANT 0
#endif

/**
 * @brief Enable null pointer checks
 * 
 * Set to 1 to add runtime null pointer validation
 * Set to 0 to skip checks (faster, but less safe)
 */
#ifndef TIME_LIB_ENABLE_NULL_CHECKS
#define TIME_LIB_ENABLE_NULL_CHECKS 1
#endif

// Platform Configuration =====================================================

/**
 * @brief Target platform
 * 
 * Automatically detected, but can be overridden:
 * - TIME_LIB_PLATFORM_WINDOWS
 * - TIME_LIB_PLATFORM_LINUX
 * - TIME_LIB_PLATFORM_MACOS
 * - TIME_LIB_PLATFORM_EMBEDDED
 */
#ifndef TIME_LIB_PLATFORM
#ifdef _WIN32
#define TIME_LIB_PLATFORM TIME_LIB_PLATFORM_WINDOWS
#elif defined(__linux__)
#define TIME_LIB_PLATFORM TIME_LIB_PLATFORM_LINUX
#elif defined(__APPLE__)
#define TIME_LIB_PLATFORM TIME_LIB_PLATFORM_MACOS
#else
#define TIME_LIB_PLATFORM TIME_LIB_PLATFORM_EMBEDDED
#endif
#endif

// Platform constants
#define TIME_LIB_PLATFORM_WINDOWS 1
#define TIME_LIB_PLATFORM_LINUX 2
#define TIME_LIB_PLATFORM_MACOS 3
#define TIME_LIB_PLATFORM_EMBEDDED 4

#endif // TIME_LIB_CONFIG_H

