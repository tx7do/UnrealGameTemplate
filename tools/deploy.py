#!/usr/bin/env python3
"""
将 Content/Games/ 清单部署到本地 ServerData/ 目录（可选生成 HMAC-SHA1 签名文件 games.json.sig）。
用法:
    python tools/deploy.py [--out ServerData] [--secret your-hmac-secret]
"""
import argparse
import hashlib
import hmac
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC_MANIFEST = ROOT / "Content" / "Games" / "games.json"


def main() -> int:
    parser = argparse.ArgumentParser(description="Stage games.json (and optional HMAC-SHA1 signature) into ServerData/")
    parser.add_argument("--out", default=str(ROOT / "ServerData"), help="Output directory")
    parser.add_argument("--secret", default="", help="Optional HMAC-SHA1 secret key for games.json.sig")
    args = parser.parse_args()

    out_dir = Path(args.out) / "Games"
    out_dir.mkdir(parents=True, exist_ok=True)

    dst_manifest = out_dir / "games.json"
    shutil.copy2(SRC_MANIFEST, dst_manifest)
    payload = dst_manifest.read_bytes()

    md5_hex = hashlib.md5(payload).hexdigest()
    print(f"[deploy] staged {dst_manifest} (bytes={len(payload)}, md5={md5_hex})")

    if args.secret:
        sig_hex = hmac.new(args.secret.encode("utf-8"), payload, hashlib.sha1).hexdigest()
        sig_path = out_dir / "games.json.sig"
        sig_path.write_text(sig_hex + "\n", encoding="utf-8")
        print(f"[deploy] wrote HMAC-SHA1 signature -> {sig_path}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
