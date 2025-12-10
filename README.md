# Time Library - Simple HAL Interface for Embedded Systems

A lightweight, hardware-agnostic time library for embedded systems with a simple HAL interface pattern. Supports multiple time sources (system clock, RTC, HTTP simulator) with a unified API.

![Time Library Architecture](image/README/1765369864972.png)

## Features

- **Simple HAL Interface** - Just 3 functions: Init, GetTimeSec, GetTimeMillisec
- **Multiple Implementations** - System time, Windows time, RTC, HTTP simulator
- **DateTime Utilities** - Conversion, arithmetic, comparison, formatting
- **Event Checking** - Perfect for schedulers, non-blocking sleep, timeouts
- **Hardware Agnostic** - Switch implementations without changing application code
- **Zero Dependencies** - Pure C, no external libraries required (except WinHTTP on Windows)

## Quick Start

### 1. Include the library

```c
#include "timeLib.h"

// Choose your implementation:
#ifdef _WIN32
#include "implementations/timeLib_windows.h"
#else
#include "implementations/timeLib_system.h"
#endif
```

### 2. Register and use

```c
int main(void)
{
    // Register time interface
    vHalRegisterTimeInterface(&sTimeInterfaceWindows);
    
    // Initialize
    const sTimeInterface_t *psTimeInterface = psHalGetTimeInterface();
    if (psTimeInterface && psTimeInterface->vHalTimeInitFunc)
    {
        psTimeInterface->vHalTimeInitFunc();
    }
    
    // Use it!
    uint64_t u64TimeSec = psTimeInterface->u64HalGetTimeSecFunc();
    uint64_t u64TimeMs = psTimeInterface->u64HalGetTimeMillisecFunc();
    
    return 0;
}
```

## Building

### Windows

```bash
.\build.bat
```

### Linux/Mac

```bash
gcc -c timeLib.c -o build/timeLib.o -I. -std=c99 -Wall
gcc -c implementations/timeLib_system.c -o build/timeLib_system.o -I. -std=c99 -Wall
gcc -c timeLib_utils.c -o build/timeLib_utils.o -I. -std=c99 -Wall
gcc -c examples/example_main.c -o build/example_main.o -I. -std=c99 -Wall
gcc build/timeLib.o build/timeLib_system.o build/timeLib_utils.o build/example_main.o -o build/example -std=c99
```

## Project Structure

```
timing_driver/
├── timeLib.h/c            # Main library interface
├── timeLib_utils.h/c      # DateTime utility functions
├── timeLib_config.h        # Configuration options
├── common.h               # Common definitions
├── implementations/       # Time source implementations
│   ├── timeLib_system.c/h # System time (Linux/Mac)
│   ├── timeLib_windows.c/h# Windows time
│   ├── timeLib_rtc.c/h    # RTC hardware (template)
│   └── timeLib_http.c/h   # HTTP simulator
├── examples/
│   └── example_main.c     # Complete example
├── tests/                 # Unit tests
│   ├── test_timeLib.c     # Core tests
│   ├── test_edge_cases.c  # Edge case tests
│   └── unity.h            # Test framework
├── simulator/             # Python HTTP simulator
├── .github/workflows/     # CI/CD workflows
└── build.bat              # Windows build script
```


## Available Implementations

### System Time (`timeLib_system`)
- Uses `gettimeofday()` (Linux/Mac)
- No initialization needed
- Simple and reliable

### Windows Time (`timeLib_windows`)
- Uses Windows `GetSystemTimeAsFileTime()`
- No initialization needed
- Windows-specific

### RTC (`timeLib_rtc`)
- Real-time clock hardware
- Requires hardware initialization
- Replace with your actual RTC code

### HTTP Simulator (`timeLib_http`)
- Fetches time from Python HTTP simulator
- Useful for testing/simulation
- Requires simulator running on `localhost:8080`

## DateTime Utilities

The library includes comprehensive utility functions for datetime operations:

### Conversion
```c
sDateTime_t sDateTime;
bTimeUtils_EpochMsToDateTime(u64EpochMs, &sDateTime);
bTimeUtils_DateTimeToEpochMs(&sDateTime, &u64EpochMs);
bTimeUtils_GetCurrentDateTime(&sDateTime);
```

### Arithmetic
```c
bTimeUtils_AddSeconds(&sDateTime, 60);    // Add 1 minute
bTimeUtils_AddMinutes(&sDateTime, 5);     // Add 5 minutes
bTimeUtils_AddHours(&sDateTime, 2);       // Add 2 hours
bTimeUtils_AddDays(&sDateTime, 1);        // Add 1 day
```

### Comparison
```c
bool bAfter = bTimeUtils_IsAfter(&dt1, &dt2);
bool bBefore = bTimeUtils_IsBefore(&dt1, &dt2);
bool bEqual = bTimeUtils_IsEqual(&dt1, &dt2);
```

### Formatting
```c
char acBuffer[64];
bTimeUtils_FormatDateTime(&sDateTime, acBuffer, sizeof(acBuffer));
// Result: "2025-12-10 11:34:15.191"
```

## Use Cases

### Event Checking
```c
sDateTime_t sEventTime, sCurrentTime;
bTimeUtils_GetCurrentDateTime(&sEventTime);
bTimeUtils_AddSeconds(&sEventTime, 5);

while (1)
{
    bTimeUtils_GetCurrentDateTime(&sCurrentTime);
    if (bTimeUtils_IsAfter(&sCurrentTime, &sEventTime))
    {
        // Event time reached!
        vHandleEvent();
    }
}
```

### Non-Blocking Sleep
```c
sDateTime_t sTargetTime = sCurrentTime;
bTimeUtils_AddSeconds(&sTargetTime, 2);

while (bTimeUtils_IsBefore(&sCurrentTime, &sTargetTime))
{
    // Do other work (non-blocking!)
    bTimeUtils_GetCurrentDateTime(&sCurrentTime);
}
```

### Periodic Tasks
```c
sDateTime_t sLastRunTime, sCurrentTime;
sTimeDifference_t sDiff;

bTimeUtils_GetCurrentDateTime(&sLastRunTime);

while (1)
{
    bTimeUtils_GetCurrentDateTime(&sCurrentTime);
    bTimeUtils_DateTimeDifference(&sCurrentTime, &sLastRunTime, &sDiff);
    
    if (sDiff.i64TotalMs >= 10000) // 10 seconds
    {
        vRunPeriodicTask();
        sLastRunTime = sCurrentTime;
    }
}
```

## Running the Example

```bash
# Build
.\build.bat

# Run
.\build\example.exe
```

The example demonstrates:
- Basic time interface usage
- DateTime conversion and formatting
- Time arithmetic
- Event checking
- Periodic tasks
- Non-blocking operations

## Testing with HTTP Simulator

![HTTP Server-Client Architecture](image/README/1765373411245.png)

1. Start the Python simulator:
```bash
cd simulator
python time_simulator_simple.py
```

2. Use HTTP implementation in your code:
```c
#include "implementations/timeLib_http.h"
vHalRegisterTimeInterface(&sTimeInterfaceHTTP);
```

![HTTP Time Source Flow](image/README/1765373450425.png)

## License

MIT License - see LICENSE file for details

## Testing

The project includes a comprehensive unit test suite using a lightweight Unity-style test framework.

### Running Tests

**Windows:**
```bash
cd tests
.\build_tests.bat
.\build\tests\test_timeLib.exe
```

**Linux/Mac:**
```bash
cd tests
mkdir -p build/tests
gcc -c ../timeLib.c -o build/timeLib.o -I.. -std=c99 -Wall
gcc -c ../timeLib_utils.c -o build/timeLib_utils.o -I.. -std=c99 -Wall
gcc -c test_timeLib.c -o build/tests/test_timeLib.o -I.. -I. -std=c99 -Wall
gcc build/timeLib.o build/timeLib_utils.o build/tests/test_timeLib.o -o build/tests/test_timeLib -std=c99
./build/tests/test_timeLib
```

### Test Coverage

- ✅ Interface registration and retrieval
- ✅ DateTime conversion (epoch ↔ datetime)
- ✅ DateTime validation
- ✅ DateTime comparison
- ✅ DateTime arithmetic
- ✅ Edge cases (null pointers, invalid dates, leap years)
- ✅ Error handling

See `tests/` directory for all test files.

## Continuous Integration

The project uses GitHub Actions for automated testing on:
- Windows (MinGW)
- Linux (GCC)

See `.github/workflows/ci.yml` for CI configuration.

## Code Quality

- **Memory Safety**: Uses portable memory allocation patterns (no `strdup()` dependency)
- **Error Handling**: Comprehensive null pointer checks and error codes
- **Portability**: Fixed-width types, platform-agnostic design
- **Documentation**: Inline comments and API documentation
- **Testing**: Unit tests with edge case coverage

## Configuration

The library can be configured via `timeLib_config.h` for different environments:

- **Embedded Systems**: Disable HTTP, use static buffers
- **Desktop Applications**: Enable all features
- **Safety-Critical**: MISRA C compliance options

See `timeLib_config.h` for all configuration options.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

See `CONTRIBUTING.md` for guidelines.

## Author

Created for embedded systems development with a focus on hardware abstraction and simulation support.

