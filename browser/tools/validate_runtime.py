#!/usr/bin/env python3
"""Validate a staged PGlove CEF runtime directory before packaging."""
from __future__ import annotations
import argparse
import hashlib
import json
import platform
import sys
from pathlib import Path

REQUIRED = {
    "Windows": ["libcef.dll", "PGloveSubprocess.exe", "icudtl.dat", "snapshot_blob.bin", "v8_context_snapshot.bin"],
    "Linux": ["libcef.so", "pglove_subprocess", "icudtl.dat", "snapshot_blob.bin", "v8_context_snapshot.bin"],
    "Darwin": ["Chromium Embedded Framework.framework/Chromium Embedded Framework",
               "PGloveSubprocess.app/Contents/MacOS/PGloveSubprocess", "Resources/icudtl.dat"],
}

def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runtime", type=Path, help="staged CEF runtime directory")
    parser.add_argument("--platform", choices=REQUIRED, default=platform.system())
    parser.add_argument("--manifest", type=Path, help="write a JSON SHA-256 manifest")
    args = parser.parse_args()
    root = args.runtime.resolve()
    if not root.is_dir():
        parser.error(f"runtime directory does not exist: {root}")
    missing = [item for item in REQUIRED[args.platform] if not (root / item).is_file()]
    if missing:
        print("Runtime validation FAILED; missing files:", file=sys.stderr)
        for item in missing:
            print(f"  - {item}", file=sys.stderr)
        return 1
    files = sorted(p for p in root.rglob("*") if p.is_file())
    manifest = {
        "product": "PGlove",
        "platform": args.platform,
        "runtime_root": root.name,
        "files": [{"path": str(p.relative_to(root)), "sha256": sha256(p)} for p in files],
    }
    if args.manifest:
        args.manifest.parent.mkdir(parents=True, exist_ok=True)
        args.manifest.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"Runtime file check passed: {len(files)} files; platform={args.platform}")
    print("This validates presence and hashes, not CEF startup, sandboxing or compatibility.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
