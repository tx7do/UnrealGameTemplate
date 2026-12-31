#!/usr/bin/env python3
"""
本地热更/清单静态 HTTP 服务器（对应 UnityGameTemplate/tools/serve_hotupdate.py）。
默认绑定 127.0.0.1:8080，提供 ServerData/ 或 Content/Games/ 目录。
"""
import argparse
import functools
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    parser = argparse.ArgumentParser(description="Local static server for manifests and pak chunks")
    parser.add_argument("--port", type=int, default=8080)
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--dir", default="", help="Directory to serve (default: ServerData or Content)")
    args = parser.parse_args()

    serve_dir = Path(args.dir) if args.dir else (ROOT / "ServerData")
    if not serve_dir.exists():
        serve_dir = ROOT / "Content"

    handler = functools.partial(SimpleHTTPRequestHandler, directory=str(serve_dir))
    server = ThreadingHTTPServer((args.host, args.port), handler)
    print(f"[HotUpdateServer] Serving {serve_dir} at http://{args.host}:{args.port}")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\n[HotUpdateServer] Stopped.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
