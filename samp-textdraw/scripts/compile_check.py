"""Проверка Pawn через явно выбранный pawncc. Печатает один объект JSON."""
import argparse
import json
import locale
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


_DIAGNOSTIC = re.compile(
    r"^\s*(?:(.+?)\((\d+)(?:\s*--\s*(\d+))?\)\s*:\s*)?"
    r"(fatal error|error|user warning|warning)(?:\s+(\d+))?\s*:\s*(.*)$", re.I
)


class Parser(argparse.ArgumentParser):
    def error(self, message):
        raise ValueError(message)


def arguments():
    parser = Parser(description=__doc__, allow_abbrev=False)
    parser.add_argument("entry", type=Path, help="входной .pwn мода или примера")
    parser.add_argument("--compiler", type=Path, required=True, help="путь к доверенному pawncc")
    parser.add_argument("--include", type=Path, required=True, action="append",
                        help="каталог заголовков, можно указать несколько раз")
    parser.add_argument("--build-dir", type=Path, required=True, help="каталог временных сборок")
    parser.add_argument("--define", action="append", default=[], help="константа NAME=123")
    parser.add_argument("--allow-warnings",action="store_true",help="Report warnings without failing the build")
    parser.add_argument("--timeout", type=int, default=90, help="лимит времени в секундах")
    args = parser.parse_args()
    args.compiler = args.compiler.resolve(strict=True)
    args.entry = args.entry.resolve(strict=True)
    args.include = [path.resolve(strict=True) for path in args.include]
    if not args.compiler.is_file() or args.compiler.name.lower() not in ("pawncc", "pawncc.exe"):
        raise ValueError("Укажите файл pawncc или pawncc.exe в --compiler")
    if os.name == "nt" and args.compiler.suffix.lower() != ".exe":
        raise ValueError("Для Windows требуется pawncc.exe")
    if not args.entry.is_file() or args.entry.suffix.lower() != ".pwn":
        raise ValueError("Точка входа должна быть файлом .pwn")
    for path in args.include:
        if not path.is_dir():
            raise ValueError(f"Нет каталога заголовков {path}")
    if any(not re.fullmatch(r"[a-zA-Z_][a-zA-Z_0-9]*=-?[0-9]+", arg) for arg in args.define):
        raise ValueError("Для --define требуется имя и целое число в формате NAME=123")
    if args.timeout < 1:
        raise ValueError("--timeout должен быть положительным")
    return args


def read_diagnostics(log):
    data = log.read_bytes()
    try:
        text = data.decode("utf-8-sig")
    except UnicodeDecodeError:
        text = data.decode(locale.getpreferredencoding(False), "replace")
    result = []
    for line in text.splitlines():
        match = _DIAGNOSTIC.match(line)
        if not match:
            continue
        path, first, last, kind, code, message = match.groups()
        result.append(dict(file=path, line=int(first) if first else None,
                           end_line=int(last) if last else None, kind=kind.lower(),
                           code=code, message=message))
    return result


def main():
    result = dict(ok=False, returncode=None, errors=0, warnings=0,
                  diagnostics=[], amx=None, log=None)
    try:
        args = arguments()
        root = args.build_dir.resolve()
        root.mkdir(parents=True, exist_ok=True)
        build = Path(tempfile.mkdtemp(prefix="pawn-", dir=root))
        log, amx = build / "pawncc.log", build / "check.amx"
        result.update(entry=str(args.entry), compiler=str(args.compiler), log=str(log),
                      include=list(map(str, args.include)), defines=args.define)
        command = [str(args.compiler), str(args.entry), "-ocheck.amx",
                   *(f"-i{p}" for p in args.include), f"-i{args.entry.parent}", *args.define]
        with log.open("wb") as stream:
            try:
                status = subprocess.run(command, cwd=build, stdin=subprocess.DEVNULL,
                                        stdout=stream, stderr=subprocess.STDOUT, shell=False,
                                        timeout=args.timeout, check=False)
                result["returncode"] = status.returncode
            except subprocess.TimeoutExpired:
                result["failure"] = f"Истёк лимит {args.timeout} с"
        diagnostics = read_diagnostics(log)
        errors = sum(d["kind"].endswith("error") for d in diagnostics)
        result.update(diagnostics=diagnostics, errors=errors, warnings=len(diagnostics) - errors)
        if result["returncode"] == 0 and not errors:
            if amx.is_file() and amx.stat().st_size:
                result.update(ok=True, amx=str(amx))
                if result["warnings"] and not args.allow_warnings:
                    result.update(ok=False,failure="Warnings are errors for this check. Fix the source and build again.")
            else:
                result["failure"] = "Компилятор не создал непустой AMX"
        elif not errors and "failure" not in result:
            result["failure"] = "Сбой компилятора. Проверьте полный журнал"
    except (ValueError, OSError) as exc:
        result["failure"] = str(exc)
    print(json.dumps(result, ensure_ascii=True))
    return 0 if result["ok"] else (1 if result["returncode"] is not None else 2)


if __name__ == "__main__":
    sys.exit(main())
