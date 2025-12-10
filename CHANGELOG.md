# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2025-12-10

### Added
- Simple HAL interface with 3 core functions (Init, GetTimeSec, GetTimeMillisec)
- Multiple time source implementations:
  - System time (gettimeofday) for Linux/Mac
  - Windows time (GetSystemTimeAsFileTime)
  - RTC hardware template
  - HTTP simulator support
- Comprehensive DateTime utility functions:
  - Conversion between epoch time and datetime structures
  - DateTime arithmetic (add/subtract seconds, minutes, hours, days)
  - DateTime comparison functions
  - Formatting and parsing
- Complete example demonstrating:
  - Basic time interface usage
  - Event checking
  - Periodic tasks
  - Non-blocking operations
- Python HTTP simulator for testing
- Windows build script
- Documentation and examples

### Features
- Hardware-agnostic design
- Zero external dependencies (except WinHTTP on Windows)
- Simple interface pattern
- Perfect for embedded systems
- Support for event checking, schedulers, and non-blocking sleep

