#!/usr/bin/env python3
"""Локальный поиск точек интеграции TextDraw в исходниках Pawn."""
from __future__ import annotations

import argparse
import codecs
import json
import os
import re
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path


SKIP = {".git", ".svn", ".hg", ".venv", "node_modules", "logs", "log", "profile",
        "profiles", "secrets", "scriptfiles", "plugins", "runtime", "__pycache__"}
EXTENSIONS = {".pwn", ".inc", ".pawn"}
TOKEN = re.compile(r'''//[^\n]*|/\*[\s\S]*?(?:\*/|\Z)|"(?:\\[^\n]|[^"\\\n])*"|''' +
                   r"""'(?:\\[^\n]|[^'\\\n])*'""")
INCLUDE = re.compile(r'^\s*#\s*(?:try)?include\s*[<"]([^>"]+)[>"]', re.I)
CODEPAGE = re.compile(r'^\s*#\s*pragma\s+codepage\s+(\w+)', re.I)
ARRAY = re.compile(r'\b(?:new|static|const)\s+(?:const\s+)?(PlayerText|Text)\s*:\s*'
                   r'(\w+)\s*((?:\[\s*[\w +*/()-]*\s*\]\s*)*)')
HANDLER = re.compile(r'^\s*(?:(?:stock|public|hook|static|function|const)\s+)*'
                     r'(?:\w+\s*:\s*)?(OnPlayerClickPlayerTextDraw|OnPlayerClickTextDraw|'
                     r'OnPlayerDisconnect|RusToGame)\s*\((?![^{}]*\)\s*;)')
CONVERTER = re.compile(r'^\s*#\s*define\s+RusToGame\b')
CALL_GROUPS = {
    "create_global": ("TextDrawCreate",),
    "create_player": ("CreatePlayerTextDraw",),
    "show": ("PlayerTextDrawShow", "TextDrawShowForPlayer", "TextDrawShowForAll"),
    "hide": ("PlayerTextDrawHide", "TextDrawHideForPlayer", "TextDrawHideForAll"),
    "destroy": ("PlayerTextDrawDestroy", "TextDrawDestroy"),
    "update": ("PlayerTextDrawSetString", "TextDrawSetString"),
    "viewer_override": ("TextDrawSetStringForPlayer",),
    "position": ("TextDrawSetPos", "PlayerTextDrawSetPos"),
    "validity": ("IsValidTextDraw","IsValidPlayerTextDraw","IsTextDrawVisibleForPlayer","IsPlayerTextDrawVisible"),
    "select": ("SelectTextDraw", "CancelSelectTextDraw"),
    "selectable": ("PlayerTextDrawSetSelectable", "TextDrawSetSelectable"),
    "rus_to_game_calls": ("RusToGame",),
}
CALLS = {symbol: kind for kind, group in CALL_GROUPS.items() for symbol in group}
CALL = re.compile(r'\b(' + '|'.join(CALLS) + r')\s*\(')
ESC = re.compile(r'\bINVALID_TEXT_DRAW\b')


def decode(raw):
    if raw.startswith(codecs.BOM_UTF8):
        return "utf-8-sig", raw.decode("utf-8-sig")
    if raw.startswith((codecs.BOM_UTF16_LE, codecs.BOM_UTF16_BE)):
        return "utf-16", raw.decode("utf-16")
    if b"\x00" in raw:
        raise ValueError("binary")
    if raw.isascii():
        return "ascii", raw.decode("ascii")
    try:
        return "utf-8", raw.decode("utf-8")
    except UnicodeDecodeError:
        return "cp1251?", raw.decode("cp1251", errors="replace")


def lines(source):
    # Preserve line numbers and quoted include targets. Ignore strings in ordinary code.
    code = TOKEN.sub(lambda m: " " + "\n" * m[0].count("\n")
                     if m[0].startswith("/") else m[0], source)
    for number, line in enumerate(code.split("\n"), 1):
        inc = INCLUDE.match(line)
        if inc:
            yield number, "", inc[1]
        else:
            if '"' in line or "'" in line:
                line = TOKEN.sub(" ", line)
            yield number, line, None


def hits(code, callback):
    if "#" in code:
        if m := CODEPAGE.match(code):
            yield "codepage", m[1]
        if CONVERTER.match(code):
            yield "converter", "RusToGame"
            return
    if "Text" in code:
        for tag, symbol, shape in ARRAY.findall(code):
            yield ("player_storage" if tag == "PlayerText" else "global_storage"), \
                symbol + re.sub(r"\s+", "", shape)
    declaration = HANDLER.match(code)
    if declaration:
        if declaration[1] == "RusToGame":
            yield "converter", "RusToGame"
        else:
            yield declaration[1], declaration[1]
    if ESC.search(code) and ("==" in code or "case" in code or "!=" in code):
        yield ("escape" if callback == "OnPlayerClickTextDraw" else "invalid_global"), "INVALID_TEXT_DRAW"
    if ("Draw" in code or "RusToGame" in code) and not re.match(r"^\s*(native|forward)\b", code):
        for m in CALL.finditer(code):
            if not declaration or declaration.start(1) != m.start(1):
                yield CALLS[m[1]], m[1]


def scan(options):
    project = options.project.resolve(strict=True)
    root = project.parent if project.is_file() else project
    if not root.is_dir():
        raise ValueError("Нужен каталог проекта или файл Pawn")

    def rel(p):
        return p.relative_to(root).as_posix()

    def local(p):
        p = p.resolve()
        if p.is_relative_to(root) and not any(
                d.lower() in SKIP for d in p.relative_to(root).parts):
            return p
        return None

    def checked(p, directory=False):
        target = local(root / p)
        if target and (target.is_dir() if directory else
                       target.is_file() and target.suffix.lower() in EXTENSIONS):
            return target
        raise ValueError(f"Недоступен путь проекта Pawn: {p}")

    tools = ("", "pawno", "qawno", "compiler", "bin")
    compilers = [rel(p) for d in tools for f in ("pawncc.exe", "pawncc")
                 if (p := local(root / d / f)) and p.is_file()]
    include_dirs = [checked(p, True) for p in options.include]
    for d in [f"{base}/include" if base else "include" for base in tools] + ["includes", "gamemodes"]:
        p = local(root / d)
        if p and p.is_dir() and p not in include_dirs:
            include_dirs.append(p)

    def resolve_include(source, target):
        name = Path(target.replace("\\", "/"))
        if name.is_absolute() or name.drive or ":" in target:
            return None
        for base in (source.parent, root, *include_dirs):
            for suffix in ("", ".inc", ".pwn"):
                candidate = base / (str(name) + suffix)
                if candidate.suffix.lower() in EXTENSIONS:
                    p = local(candidate)
                    if p and p.is_file():
                        return p
        return None

    api_headers = set()
    queue = deque(checked(p) for p in options.entry)
    if project.is_file():
        queue.appendleft(checked(project))
    if not queue:
        for here, folders, files in os.walk(root):
            folders[:] = sorted(f for f in folders if f.lower() not in SKIP and
                                not f.startswith(".") and local(Path(here) / f) == Path(here) / f)
            for file in sorted(files):
                if file.lower().endswith((".pwn", ".pawn")):
                    if p := local(Path(here) / file):
                        queue.append(p)
    if not queue:
        raise ValueError("В проекте нет .pwn, задай --entry с путём к исходнику")
    files, encodings, examples = set(), Counter(), defaultdict(dict)
    unreadable, missing = [], 0
    focus = options.focus.casefold()
    while queue:
        path = queue.popleft()
        if path in files:
            continue
        files.add(path)
        filename = rel(path)
        try:
            encoding, source = decode(path.read_bytes())
        except (ValueError, OSError):
            unreadable.append(filename)
            continue
        encodings[encoding] += 1
        preferred = focus and focus in filename.casefold()

        def remember(kind, symbol):
            rank = (bool(focus and not preferred and focus not in symbol.casefold()
                         and focus not in code.casefold()), path.suffix.lower() == ".inc", number)
            distinct = {"select", "include", "unresolved_include", "player_storage", "global_storage"}
            key = (filename, symbol if kind in distinct else number if kind == "escape" else "")
            old = examples[kind].get(key)
            if old is None or rank < old[0]:
                examples[kind][key] = (rank, dict(file=filename, line=number, symbol=symbol,
                                                  encoding=encoding))

        callback, depth = None, 0
        for number, code, target in lines(source):
            if target:
                header = Path(target.replace(chr(92), "/")).name.lower().removesuffix(".inc")
                if header in ("a_samp","open.mp","omp_textdraw"):
                    api_headers.add(header)
                included = resolve_include(path, target)
                if included:
                    remember("include", rel(included))
                    queue.append(included)
                else:
                    missing += 1
                    remember("unresolved_include", Path(target.replace("\\", "/")).name)
                continue
            if declaration := HANDLER.match(code):
                callback = declaration[1]
            depth += code.count("{") - code.count("}")
            for kind, symbol in hits(code, callback):
                remember(kind, symbol)
            if depth <= 0 and ("}" in code or ";" in code):
                callback, depth = None, 0
    sites = {kind: [row for _, row in sorted(rows.values(), key=lambda item: item[0])[:options.limit]]
             for kind, rows in sorted(examples.items())}
    profile = ("openmp" if api_headers & {"open.mp","omp_textdraw"} else
               "samp" if "a_samp" in api_headers else "undetermined")
    return dict(status="partial" if unreadable or missing else "ok",
                api_hint=profile, api_headers=sorted(api_headers),
                files_read=sum(encodings.values()), encodings=dict(encodings),
                unreadable_count=len(unreadable), unreadable=unreadable[:options.limit],
                unresolved_includes=missing, compiler_candidates=compilers,
                include_dirs=list(map(rel, include_dirs)), sites=sites,
                note="Выборка строк, не число созданных TD. cp1251? — предположение. "
                     "Условия компиляции, макросы и фактическую кодировку проверь вручную.")


def main():
    parser = argparse.ArgumentParser(description="Найти точки интеграции SA-MP TextDraw без запуска мода.")
    parser.add_argument("project", type=Path, help="каталог проекта или один исходник Pawn")
    parser.add_argument("--entry", type=Path, action="append", default=[], metavar="FILE",
                        help="начать с файла от корня проекта и его явных include, можно повторять")
    parser.add_argument("-I", "--include", type=Path, action="append", default=[], metavar="DIR",
                        help="каталог поиска include внутри проекта, можно повторять")
    parser.add_argument("--focus", default="", help="вывести выше совпадения с путём, символом или строкой кода")
    parser.add_argument("--limit", type=int, default=3, help="число примеров в категории (по умолчанию 3)")
    parser.add_argument("--out", type=Path, help="записать результат в .json вместо stdout")
    options = parser.parse_args()
    if options.limit < 1:
        parser.error("--limit должен быть положительным")
    try:
        result = scan(options)
        payload = json.dumps(result, ensure_ascii=False, indent=2) + "\n"
        if options.out:
            if options.out.suffix.lower() != ".json":
                raise ValueError("Для --out нужен файл .json")
            options.out.write_text(payload, encoding="utf-8")
        else:
            sys.stdout.buffer.write(payload.encode("utf-8"))
    except (ValueError, OSError, RuntimeError) as exc:
        parser.error(str(exc))
    return 0 if result["files_read"] else 2


if __name__ == "__main__":
    raise SystemExit(main())
