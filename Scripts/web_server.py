"""Loopback only. Serve the browser distribution, never the checkout or saves."""
import functools
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import sys
from urllib.request import urlopen
import webbrowser


class WebServer(ThreadingHTTPServer):
    # A browser can open many sockets at once for the module graph, fonts
    # and fleet textures. The default five-slot queue drops local iOS tests.
    request_queue_size = 128


class Files(SimpleHTTPRequestHandler):
    extensions_map = {**SimpleHTTPRequestHandler.extensions_map, ".mjs": "text/javascript",
                      ".wasm": "application/wasm"}

    def end_headers(self):
        self.send_header("Cache-Control", "no-cache")
        super().end_headers()

    def log_message(self, fmt, *args):
        if str(args[1]) not in ("200", "304"):
            super().log_message(fmt, *args)


root = Path(__file__).resolve().parents[1] / "BuildLocal" / "Web"
auto_open = sys.argv[1] == "run"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 8787
url = f"http://127.0.0.1:{port}/"
try:
    server = WebServer(("127.0.0.1", port), functools.partial(Files, directory=str(root)))
except OSError:
    if auto_open and urlopen(url, timeout=2).read(65536) == (root / "index.html").read_bytes():
        webbrowser.open(url)
        sys.exit(0)
    raise
url = f"http://127.0.0.1:{server.server_port}/"
print(f"DreamRail is running at {url}   Press Ctrl+C to stop.", flush=True)
if auto_open:
    webbrowser.open(url)
try:
    server.serve_forever()
except KeyboardInterrupt:
    pass
finally:
    server.server_close()
