#!/usr/bin/env python3
"""
Time Simulator - HTTP Server for Multi-Source Timing Driver
------------------------------------------------------------------------------
This Python script simulates time data via HTTP, allowing the embedded system
to receive datetime without real hardware.

The embedded system can use this as a fallback or primary time source.
"""

from flask import Flask, jsonify
from datetime import datetime
import time
import threading

app = Flask(__name__)

# Simulated time state
simulated_time_offset = 0  # Offset in seconds from real time

@app.route('/api/time', methods=['GET'])
def get_time():
    """
    Get current simulated datetime
    
    Returns JSON:
    {
        "year": 2025,
        "month": 1,
        "day": 19,
        "hour": 14,
        "minute": 30,
        "second": 45,
        "milliseconds": 123
    }
    """
    # Get current time with offset
    now = datetime.now()
    adjusted_time = datetime.fromtimestamp(now.timestamp() + simulated_time_offset)
    
    response = {
        "year": adjusted_time.year,
        "month": adjusted_time.month,
        "day": adjusted_time.day,
        "hour": adjusted_time.hour,
        "minute": adjusted_time.minute,
        "second": adjusted_time.second,
        "milliseconds": int(adjusted_time.microsecond / 1000)
    }
    
    return jsonify(response)

@app.route('/api/time/set', methods=['POST'])
def set_time():
    """
    Set simulated time offset
    
    POST data:
    {
        "offset_seconds": 3600  // Add 1 hour
    }
    """
    from flask import request
    data = request.get_json()
    
    if data and 'offset_seconds' in data:
        global simulated_time_offset
        simulated_time_offset = data['offset_seconds']
        return jsonify({"status": "ok", "offset": simulated_time_offset})
    
    return jsonify({"error": "Invalid request"}), 400

@app.route('/api/time/scenario', methods=['POST'])
def set_scenario():
    """
    Set time scenario (for testing)
    
    POST data:
    {
        "scenario": "fast_forward",  // or "slow_motion", "freeze"
        "speed": 2.0  // 2x speed for fast_forward
    }
    """
    from flask import request
    data = request.get_json()
    
    # In a full implementation, this would control time simulation
    # For now, just acknowledge
    return jsonify({"status": "scenario_set", "data": data})

def simulate_time_progression():
    """Background thread to simulate time progression"""
    global simulated_time_offset
    
    while True:
        # Example: Gradually increase time offset (simulating time passing)
        # simulated_time_offset += 1
        time.sleep(1)

if __name__ == '__main__':
    print("=" * 50)
    print("Time Simulator - HTTP Server")
    print("=" * 50)
    print("Endpoint: http://localhost:8080/api/time")
    print("Starting server...")
    print()
    
    # Start background simulation thread
    sim_thread = threading.Thread(target=simulate_time_progression, daemon=True)
    sim_thread.start()
    
    # Start Flask server
    app.run(host='0.0.0.0', port=8080, debug=False)

