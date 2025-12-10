//==============================================================================
// Time Library - Windows Time Implementation Header
//------------------------------------------------------------------------------
//! @file
//! @brief Windows time implementation header
//------------------------------------------------------------------------------

#ifndef TIME_LIB_WINDOWS_H
#define TIME_LIB_WINDOWS_H

#ifdef __cplusplus
extern "C" {
#endif

// Includes ====================================================================
#include "../timeLib.h"

#ifdef _WIN32
// External Variables ==========================================================
extern const sTimeInterface_t sTimeInterfaceWindows;
#endif

#ifdef __cplusplus
}
#endif

#endif // TIME_LIB_WINDOWS_H

