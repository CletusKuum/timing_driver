#!/usr/bin/env python3
"""
Time Simulator - Simple HTTP Server (No Flask Required)
------------------------------------------------------------------------------
This Python script simulates time data via HTTP using Python's built-in
http.server module. No external dependencies required!

The embedded system can use this as a fallback or primary time source.
"""

from http.server import HTTPServer, BaseHTTPRequestHandler
from datetime import datetime
import json
import urllib.parse

# Simulated time state
simulated_time_offset = 0  # Offset in seconds from real time

class TimeHandler(BaseHTTPRequestHandler):
    """HTTP request handler for time API"""
    
    def do_GET(self):
        """Handle GET requests"""
        if self.path == '/api/time':
            self.send_time()
        else:
            self.send_error(404, "Not Found")
    
    def do_POST(self):
        """Handle POST requests"""
        if self.path == '/api/time/set':
            self.set_time()
        elif self.path == '/api/time/scenario':
            self.set_scenario()
        else:
            self.send_error(404, "Not Found")
    
    def send_time(self):
        """Send current simulated datetime"""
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
        
        self.send_response(200)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Access-Control-Allow-Origin', '*')
        self.end_headers()
        self.wfile.write(json.dumps(response).encode())
    
    def set_time(self):
        """Set simulated time offset"""
        global simulated_time_offset
        
        content_length = int(self.headers['Content-Length'])
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode())
            if 'offset_seconds' in data:
                simulated_time_offset = data['offset_seconds']
                response = {"status": "ok", "offset": simulated_time_offset}
            else:
                response = {"error": "Invalid request"}
                self.send_response(400)
        except:
            response = {"error": "Invalid JSON"}
            self.send_response(400)
            self.send_header('Content-Type', 'application/json')
            self.end_headers()
            self.wfile.write(json.dumps(response).encode())
            return
        
        self.send_response(200)
        self.send_header('Content-Type', 'application/json')
        self.end_headers()
        self.wfile.write(json.dumps(response).encode())
    
    def set_scenario(self):
        """Set time scenario (for testing)"""
        content_length = int(self.headers['Content-Length'])
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode())
            response = {"status": "scenario_set", "data": data}
        except:
            response = {"error": "Invalid JSON"}
            self.send_response(400)
            self.send_header('Content-Type', 'application/json')
            self.end_headers()
            self.wfile.write(json.dumps(response).encode())
            return
        
        self.send_response(200)
        self.send_header('Content-Type', 'application/json')
        self.end_headers()
        self.wfile.write(json.dumps(response).encode())
    
    def log_message(self, format, *args):
        """Override to reduce log noise"""
        pass

def run_server(port=8080):
    """Run the HTTP server"""
    server_address = ('', port)
    httpd = HTTPServer(server_address, TimeHandler)
    
    print("=" * 50)
    print("Time Simulator - Simple HTTP Server")
    print("=" * 50)
    print(f"Endpoint: http://localhost:{port}/api/time")
    print("Starting server...")
    print("Press Ctrl+C to stop")
    print()
    
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down server...")
        httpd.shutdown()

if __name__ == '__main__':
    run_server(8080)

