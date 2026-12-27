"""Bring the engine's named constants along with an extracted piece of its code.

A fixture compiles a few real function bodies against small stand-in types. Those
bodies use the engine's own names for flags and settings, which live in headers a
stand-in build cannot include. This finds the names a piece of code needs and
writes just those, with the values the engine gives them.
"""

from functools import lru_cache
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[3]
COMMENTS = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
ENUM = re.compile(r"\benum\b(?:\s+\w+)?(?:\s*:\s*[\w ]+)?\s*\{([^{}]*)\}")
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*(?:=\s*(.+?))?\s*$", re.S)
NAME = re.compile(r"\b(?:_[a-z]\w*|k_\w+)\b")


def entries(body):
    """Yield each name in an enum with its expression, counting on from the last one."""
    base, step = "", 0
    depth, item, items = 0, "", []
    for char in body:
        depth += (char == "(") - (char == ")")
        if char == "," and not depth:
            items.append(item)
            item = ""
        else:
            item += char
    for item in (*items, item):
        found = ENTRY.match(re.sub(r"^\s*#[^\n]*$", "", item, flags=re.M))
        if not found:
            continue
        name, value = found.groups()
        if value:
            base, step = value, 0
        yield name, f"({base}) + {step}" if base and step else base or str(step)
        step += 1


@lru_cache(maxsize=1)
def constants():
    """The expressions behind every named constant in the engine's headers and sources."""
    result = {}
    for folder in ("include", "tu"):
        for path in sorted((ROOT / folder).rglob("*")):
            if path.suffix not in (".h", ".inl", ".cpp"):
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            if "enum" not in text:
                continue
            for body in ENUM.finditer(COMMENTS.sub(" ", text)):
                for name, value in entries(body[1]):
                    result.setdefault(name, {}).setdefault(value)
    return result


def literal(name, active=()):
    """The value of a constant with every other constant in it written out."""
    if name in active:
        raise ValueError(f"{name} is defined by itself")
    table = constants()
    if len(table[name]) > 1:
        raise ValueError(f"{name} means different things in different places. Declare the right one in the fixture")
    return re.sub(r"\b[A-Za-z_]\w*\b", lambda m: f"({literal(m[0], (*active, name))})" if m[0] in table else m[0],
                  next(iter(table[name])))


def declarations(code):
    """Constants used in preprocessed code that it does not declare itself."""
    code = COMMENTS.sub(" ", code)
    declared = {name for body in ENUM.finditer(code) for name, _ in entries(body[1])}
    for statement in re.findall(r"\b(?:const|constexpr)\b[^;(){}]*=[^;]*;", code):
        declared.update(re.findall(r"\b(\w+)\s*(?:\[[^\]]*\]\s*)?=(?!=)", statement))
    declared.update(re.findall(r"^\s*#\s*define\s+(\w+)", code, re.M))
    needed = [name for name in dict.fromkeys(NAME.findall(code)) if name in constants() and name not in declared]
    text = "#ifndef FLAG\n#define FLAG(bit) (1 << (bit))\n#endif\n"
    if needed:
        text += "enum {\n" + "".join(f"    {name} = {literal(name)},\n" for name in needed) + "};\n"
    return text


def arguments(command, folder):
    """Compiler arguments that give a fixture the constants its lifted code needs."""
    code = subprocess.run([*map(str, command), "-E", "-dD", "-o", "-"], cwd=folder, check=True,
                          stdout=subprocess.PIPE, encoding="utf-8", errors="replace").stdout
    path = Path(folder) / "engine_names.h"
    path.write_text(declarations(code), encoding="utf-8")
    return ["-include", str(path)]
