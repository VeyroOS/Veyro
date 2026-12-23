#!/usr/bin/env python3
"""Относительный путь от файла 1 к файлу 2 (оба пути заданы от src/).

    python3 tools/relpath.py                       спросит оба пути
    python3 tools/relpath.py файл1 файл2           сразу ответит
"""
import posixpath
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parent.parent / "src"


def clean(path):
    """'src/os/a.c', './os/a.c', 'os\\a.c' -> 'os/a.c'"""
    p = path.strip().strip("\"'").replace("\\", "/")
    if not p:
        raise ValueError("пустой путь")
    p = posixpath.normpath(p.lstrip("/"))
    if p == "src":
        p = "."
    elif p.startswith("src/"):
        p = p[4:]
    if p == ".." or p.startswith("../"):
        raise ValueError(f"путь выходит за пределы src/: {path.strip()}")
    return p


def relative(from_file, to_file):
    start = posixpath.dirname(clean(from_file)) or "."
    return posixpath.relpath(clean(to_file), start)


def main():
    args = sys.argv[1:]
    if len(args) not in (0, 2):
        sys.exit(__doc__)
    try:
        a, b = args or (input("файл 1 (откуда): "), input("файл 2 (куда):   "))
        result = relative(a, b)
    except ValueError as e:
        sys.exit(f"ошибка: {e}")
    except (EOFError, KeyboardInterrupt):
        sys.exit(1)

    for p in (a, b):
        if not (SRC / clean(p)).is_file():
            print(f"внимание: нет файла src/{clean(p)}", file=sys.stderr)
    print(result)


if __name__ == "__main__":
    main()
