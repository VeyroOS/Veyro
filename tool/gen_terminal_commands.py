#!/usr/bin/env python3
import re
import subprocess
import sys
from pathlib import Path


def main():
    output = Path(sys.argv[1])
    nm = sys.argv[2]
    build_dir = Path(sys.argv[3])
    objects = sorted(str(path) for path in build_dir.rglob("*.o"))
    if objects:
        result = subprocess.run(
            [nm, "-g", "--defined-only", "--format=posix", *objects],
            check=True,
            capture_output=True,
            text=True,
        )
        symbols = result.stdout.splitlines()
    else:
        symbols = []

    commands = {}
    for line in symbols:
        fields = line.split()
        if len(fields) < 2 or fields[1] != "T":
            continue
        match = re.fullmatch(r"bash_cmd_([A-Za-z][A-Za-z0-9_]*)", fields[0])
        if not match:
            continue
        name = match.group(1)
        if len("bash." + name) >= 40:
            raise SystemExit(f"terminal command name is too long: bash.{name}")
        if name in commands:
            raise SystemExit(f"duplicate terminal command handler: bash_cmd_{name}")
        commands[name] = fields[0]

    lines = [
        '#include "os/bin/terminal/commands.h"',
        "",
        "typedef struct { const char *name; terminal_command_handler_t handler; } auto_command_t;",
    ]
    for symbol in commands.values():
        lines.append(f"extern int {symbol}(int argc, char **argv);")
    lines.extend(["", "static const auto_command_t commands[] = {"])
    for name, symbol in sorted(commands.items()):
        lines.append(f'    {{ "bash.{name}", {symbol} }},')
    lines.extend(
        [
            "    { 0, 0 }",
            "};",
            "",
            "terminal_command_handler_t terminal_auto_resolve(const char *name) {",
            "    unsigned int i;",
            "    if (!name) return 0;",
            "    for (i = 0; commands[i].name; i++) {",
            "        const char *a = name, *b = commands[i].name;",
            "        while (*a && *b && *a == *b) { a++; b++; }",
            "        if (*a == *b) return commands[i].handler;",
            "    }",
            "    return 0;",
            "}",
            "",
        ]
    )
    content = "\n".join(lines)
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists() or output.read_text() != content:
        output.write_text(content)


if __name__ == "__main__":
    main()
