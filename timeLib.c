//==============================================================================
// Time Library - HAL Interface Implementation
//------------------------------------------------------------------------------
//! @file
//! @brief Time interface implementation for HAL registration pattern
//------------------------------------------------------------------------------

// Includes ====================================================================
#include "timeLib.h"
#include <stddef.h>

// Static Variables ============================================================
static const sTimeInterface_t *g_psTimeInterface = NULL;

// Functions ===================================================================

void vHalRegisterTimeInterface(const sTimeInterface_t *psInterface)
{
    g_psTimeInterface = psInterface;
}

const sTimeInterface_t *psHalGetTimeInterface(void)
{
    return g_psTimeInterface;
}

