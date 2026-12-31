#!/usr/bin/env python3
"""
启动冒烟自检（对应 UnityGameTemplate/tools/player_smoke.py）。
支持两种模式：
  1) 默认（不传 --exe）：UnrealEditor-Cmd.exe <uproject> -game -smoke-test -NullRHI
  2) 打包产物（传 --exe Build/Windows/UnrealGameTemplate.exe）：直接启动打包后的独立 exe 做 -smoke-test
"""
import argparse
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
UPROJECT = ROOT / "UnrealGameTemplate.uproject"
DEFAULT_ENGINE = Path(os.environ.get("UE_ROOT", r"C:\Program Files\Epic Games\UE_5.9"))


def main() -> int:
    parser = argparse.ArgumentParser(description="Run UE headless -smoke-test check")
    parser.add_argument("--engine", default=str(DEFAULT_ENGINE), help="UE 5.9 installation root")
    parser.add_argument("--exe", default="", help="Optional path to packaged UnrealGameTemplate.exe")
    parser.add_argument("--timeout", type=int, default=120, help="Timeout in seconds")
    args = parser.parse_args()

    if args.exe:
        exe_path = Path(args.exe)
        if not exe_path.exists():
            print(f"ERROR: packaged exe not found at {exe_path}", file=sys.stderr)
            return 2
        cmd = [str(exe_path), "-smoke-test", "-NullRHI", "-NoSound", "-Unattended"]
    else:
        editor_cmd = Path(args.engine) / "Engine" / "Binaries" / "Win64" / "UnrealEditor-Cmd.exe"
        if not editor_cmd.exists():
            print(f"ERROR: UnrealEditor-Cmd.exe not found at {editor_cmd}", file=sys.stderr)
            return 2
        cmd = [
            str(editor_cmd),
            str(UPROJECT),
            "-game",
            "-smoke-test",
            "-NullRHI",
            "-NoSound",
            "-Unattended",
            "-NoSplash",
            "-stdout",
        ]

    print(f"[smoke] running: {' '.join(cmd)}")
    try:
        proc = subprocess.run(cmd, timeout=args.timeout)
    except subprocess.TimeoutExpired:
        print(f"[smoke] FAIL: timed out after {args.timeout}s", file=sys.stderr)
        return 2

    if proc.returncode == 0:
        print("[smoke] PASS (exit code 0)")
    else:
        print(f"[smoke] FAIL (exit code {proc.returncode})", file=sys.stderr)
    return proc.returncode


if __name__ == "__main__":
    raise SystemExit(main())
