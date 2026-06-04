#!/usr/bin/env python3
import http.server
import socketserver
import webbrowser
import threading
import sys
import os

PORT = 8000

class PortalHTTPHandler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        # Prevent caching so code changes are visible immediately
        self.send_header('Cache-Control', 'no-store, no-cache, must-revalidate')
        super().end_headers()

def open_browser():
    print(f"Launching default web browser to http://localhost:{PORT}...")
    webbrowser.open(f"http://localhost:{PORT}")

if __name__ == '__main__':
    # Set current directory to the script's directory
    script_dir = os.path.dirname(os.path.realpath(__file__))
    os.chdir(script_dir)
    
    socketserver.TCPServer.allow_reuse_address = True
    
    try:
        with socketserver.TCPServer(("", PORT), PortalHTTPHandler) as httpd:
            print(f"\n=======================================================")
            print(f"  CustomSTL Developer Portal is running locally!")
            print(f"  URL: http://localhost:{PORT}")
            print(f"=======================================================")
            print("  Press Ctrl+C to terminate the server.\n")
            
            # Start a timer thread to open the browser 1 second after server starts
            threading.Timer(0.8, open_browser).start()
            
            httpd.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down server. Goodbye!")
        sys.exit(0)
    except Exception as e:
        print(f"Error starting server: {e}", file=sys.stderr)
        sys.exit(1)
