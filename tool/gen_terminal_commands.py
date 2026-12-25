#!/usr/bin/env python3
import re
import sys
from pathlib import Path


def main():
    output = Path(sys.argv[1])
    config = Path(sys.argv[2])
    commands = {}
    for line_no, raw_line in enumerate(config.read_text().splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        function = line.split("=", 1)[0].strip()
        match = re.fullmatch(r"(bash|terminal)\.([A-Za-z][A-Za-z0-9_]*)", function)
        if not match:
            continue
        namespace, name = match.groups()
        symbol = f"{namespace}_cmd_{name}"
        if len(function) >= 40:
            raise SystemExit(f"{config}:{line_no}: command function name is too long: {function}")
        commands[function] = symbol

    lines = [
        '#include "os/bin/terminal/commands.h"',
        "",
        "typedef struct { const char *name; terminal_command_handler_t handler; } auto_command_t;",
    ]
    for symbol in sorted(set(commands.values())):
        lines.append(f"extern int {symbol}(int argc, char **argv);")
    lines.extend(["", "static const auto_command_t commands[] = {"])
    for function, symbol in sorted(commands.items()):
        lines.append(f'    {{ "{function}", {symbol} }},')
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
