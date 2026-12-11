#!/usr/bin/env python3
import json
import re
import sys
import yaml
from pathlib import Path

REQ_PATTERN = re.compile(r"\bREQ-[A-Z]+-\d{3}\b")


def collect_tags(folder: Path, exts: tuple[str, ...]) -> dict[str, list[str]]:
    found: dict[str, list[str]] = {}
    if not folder.exists():
        return found
    for path in folder.rglob("*"):
        if path.suffix in exts and path.is_file():
            text = path.read_text(encoding="utf-8", errors="ignore")
            for match in REQ_PATTERN.findall(text):
                found.setdefault(match, [])
                rel = str(path)
                if rel not in found[match]:
                    found[match].append(rel)
    return found


def main() -> int:
    spec = yaml.safe_load(Path("config/exigence.yaml").read_text(encoding="utf-8"))
    expected = {item["id"]: item for item in spec["requirements"]}

    src_tags = collect_tags(Path("src"), (".c", ".h"))

    errors = 0
    print(f"{'ID':<14} {'Implémentation':<28} {'Statut'}")
    print("-" * 82)

    for req_id, meta in expected.items():
        impls = src_tags.get(req_id, [])
        ok = len(impls) > 0

        status = "OK" if ok else "MANQUANT"
        if not ok and meta.get("priority") == "CRITIQUE":
            errors += 1

        print(
            f"{req_id:<14} "
            f"{', '.join(impls)[:26] or '-':<28} "
            f"{status}"
        )

    unknown_src = set(src_tags) - set(expected)
    if unknown_src:
        print("\n[AVERTISSEMENT] IDs inconnus dans src/ :", sorted(unknown_src))

    return 1 if errors > 0 else 0


if __name__ == "__main__":
    sys.exit(main())