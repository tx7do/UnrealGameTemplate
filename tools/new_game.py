#!/usr/bin/env python3
"""
向 Content/Games/games.json 追加一个新游戏条目，并创建对应的 Content/Games/<id>/ 目录骨架。
用法:
    python tools/new_game.py mygame "我的游戏" [--name-en "My Game"] [--map "/Game/Games/mygame/Maps/Main"]
"""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = ROOT / "Content" / "Games" / "games.json"


def main() -> int:
    parser = argparse.ArgumentParser(description="Scaffold a new game entry in UnrealGameTemplate")
    parser.add_argument("game_id", help="Game id (lowercase + digits + underscore)")
    parser.add_argument("name", help="Display name (zh-CN)")
    parser.add_argument("--name-en", default="", help="Display name (English)")
    parser.add_argument("--map", default="", help="Entry map path")
    parser.add_argument("--version", default="1.0.0", help="Initial version")
    args = parser.parse_args()

    game_id = args.game_id.strip().lower()
    if not re.fullmatch(r"[a-z][a-z0-9_]*", game_id):
        print(f"ERROR: invalid game_id '{args.game_id}'. Use lowercase letters, digits, and underscores.")
        return 1

    data = json.loads(MANIFEST.read_text(encoding="utf-8"))
    games = data.setdefault("games", [])
    if any(g.get("id") == game_id for g in games):
        print(f"ERROR: game_id '{game_id}' already exists in {MANIFEST}")
        return 1

    next_chunk = max((int(g.get("chunkId", 0)) for g in games), default=0) + 1
    entry_map = args.map or f"/Game/Games/{game_id}/Maps/Main"
    games.append({
        "id": game_id,
        "name": args.name,
        "nameEn": args.name_en or game_id,
        "version": args.version,
        "entryMap": entry_map,
        "description": f"{args.name} ({game_id})",
        "chunkId": next_chunk,
        "enabled": True,
    })

    MANIFEST.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    game_dir = ROOT / "Content" / "Games" / game_id
    for sub in ("Maps", "Blueprints", "Audio", "UI"):
        (game_dir / sub).mkdir(parents=True, exist_ok=True)

    print(f"Created game '{game_id}' (chunkId={next_chunk})")
    print(f"  Manifest: {MANIFEST}")
    print(f"  Content:  {game_dir}")
    print(f"  EntryMap: {entry_map}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
