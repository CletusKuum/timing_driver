//==============================================================================
// Time Library - HAL Interface
//------------------------------------------------------------------------------
//! @file
//! @brief Simple time interface for HAL registration pattern
//------------------------------------------------------------------------------

#ifndef TIME_LIB_H
#define TIME_LIB_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Type Definitions ============================================================

/**
 * @brief Time interface structure
 * 
 * Simple interface with three functions that any time source must implement.
 * Register this interface in main() with your chosen implementation.
 */
typedef struct {
    /**
     * @brief Initialize the time interface (if needed)
     */
    void (*vHalTimeInitFunc)(void);
    
    /**
     * @brief Get current time in seconds since epoch
     * @return uint64_t Time in seconds
     */
    uint64_t (*u64HalGetTimeSecFunc)(void);
    
    /**
     * @brief Get current time in milliseconds since epoch
     * @return uint64_t Time in milliseconds
     */
    uint64_t (*u64HalGetTimeMillisecFunc)(void);
} sTimeInterface_t;

// Function Prototypes =========================================================

/**
 * @brief Register time interface
 * @param psInterface Time interface structure
 */
void vHalRegisterTimeInterface(const sTimeInterface_t *psInterface);

/**
 * @brief Get registered time interface
 * @return const sTimeInterface_t* Registered interface, or NULL if not registered
 */
const sTimeInterface_t *psHalGetTimeInterface(void);

#ifdef __cplusplus
}
#endif

#endif // TIME_LIB_H

