# Time Simulator

Python HTTP server for simulating time data for the multi-source timing driver.

## Quick Start

### Simple Simulator (Recommended - No Dependencies)

```bash
python time_simulator_simple.py
```

This uses Python's built-in `http.server` module - no installation required!

### Flask Simulator (Optional)

If you prefer Flask:

```bash
pip install flask
python time_simulator.py
```

## Usage

1. **Start the simulator:**
   ```bash
   python time_simulator_simple.py
   ```

2. **The server runs on:** `http://localhost:8080`

3. **Test the endpoint:**
   ```bash
   curl http://localhost:8080/api/time
   ```

   Response:
   ```json
   {
     "year": 2025,
     "month": 1,
     "day": 19,
     "hour": 14,
     "minute": 30,
     "second": 45,
     "milliseconds": 123
   }
   ```

## API Endpoints

### GET `/api/time`
Returns current simulated datetime in JSON format.

### POST `/api/time/set`
Set time offset (in seconds).

Request body:
```json
{
  "offset_seconds": 3600
}
```

### POST `/api/time/scenario`
Set time scenario for testing.

Request body:
```json
{
  "scenario": "fast_forward",
  "speed": 2.0
}
```

## Integration with Timing Driver

The timing driver's HTTP driver (`timing_http.c`) will automatically connect to this simulator when:
1. The simulator is running on `localhost:8080`
2. The HTTP driver is registered with the timing library
3. The HTTP driver is selected as the active source (or used as fallback)

## Example Workflow

1. **Terminal 1 - Start Simulator:**
   ```bash
   cd simulator
   python time_simulator_simple.py
   ```

2. **Terminal 2 - Run Embedded Code:**
   ```bash
   cd ..
   build\example.exe
   ```

The embedded code will automatically use the HTTP simulator as a time source!

