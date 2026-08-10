#!/usr/bin/env python3

from __future__ import annotations

import re
import sys
from pathlib import Path
from urllib.parse import unquote, urlsplit


LINK_PATTERN = re.compile(r"(?<!!)\[[^\]]+\]\(([^)]+)\)")
FENCE_PATTERN = re.compile(r"```.*?```", re.DOTALL)
EXCLUDED_PARTS = {
    ".git",
    "inbox",
    "third-party-examples",
}


def local_target(raw_target: str) -> str | None:
    target = raw_target.strip()
    if target.startswith("<") and target.endswith(">"):
        target = target[1:-1]

    if " " in target and not target.startswith(("./", "../")):
        target = target.split(maxsplit=1)[0]

    parsed = urlsplit(target)
    if parsed.scheme or parsed.netloc or target.startswith("#"):
        return None

    path = unquote(parsed.path)
    return path or None


def should_check(markdown: Path) -> bool:
    return not any(part in EXCLUDED_PARTS for part in markdown.parts)


def main() -> int:
    root = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()
    failures: list[str] = []

    for markdown in sorted(root.rglob("*.md")):
        if not should_check(markdown):
            continue

        content = FENCE_PATTERN.sub("", markdown.read_text(encoding="utf-8"))
        for match in LINK_PATTERN.finditer(content):
            target = local_target(match.group(1))
            if target is None:
                continue

            resolved = (markdown.parent / target).resolve()
            try:
                resolved.relative_to(root)
            except ValueError:
                relative_file = markdown.relative_to(root)
                failures.append(f"{relative_file}: link escapes repository {target}")
                continue

            if not resolved.exists():
                relative_file = markdown.relative_to(root)
                failures.append(f"{relative_file}: missing link target {target}")

    if failures:
        print("\n".join(failures))
        return 1

    print("Markdown links passed")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
