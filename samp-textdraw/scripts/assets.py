"""Search model names and installed sprites, or render eight model angles offline."""
import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from lab import locate


def search_models(query, kind, limit):
    catalog = Path(__file__).resolve().parents[1] / "data/model_catalog.json"
    models = json.loads(catalog.read_text(encoding="utf-8"))
    matches = [
        dict(id=model_id, name=name, title=title, kind=category)
        for model_id, name, title, category in models
        if (kind is None or category == kind)
        and (query == str(model_id) if query.isdecimal() else query in f"{name} {title}".casefold())
    ]
    return dict(ok=True, total=len(matches), models=matches[:limit])


def rotation_sheet(model, zoom, output, game):
    layers = []
    for index, angle in enumerate(range(0, 360, 45)):
        x = 14 + (index % 4) * 156
        y = 16 + (index // 4) * 214
        layers.append(dict(x=x, y=y, font=5, size=[144, 164], text="_", model=model,
                           background="202C3FFF", rotation=[0, 0, angle], zoom=zoom))
        layers.append(dict(x=x+72, y=y+171, align=2, font=1, letter=[.37, 1.65],
                           text=f"{model}   Z {angle}", outline=1))
    with TemporaryDirectory(prefix="textdraw-angles-") as directory:
        scene = Path(directory) / "angles.json"
        scene.write_text(json.dumps(dict(width=1280, height=896, layers=layers)), encoding="utf-8")
        cmd = [locate(), scene, "--font-profile", "game", "-o", output]
        if game:
            cmd.extend(["--game", game])
        result = subprocess.run(cmd)
        return result.returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path)
    subcommands = parser.add_subparsers(dest="action", required=True)
    models = subcommands.add_parser("models")
    models.add_argument("query", nargs="?", default="")
    models.add_argument("--kind", choices=("s", "v", "o"))
    models.add_argument("--limit", type=int, default=20)
    sprites = subcommands.add_parser("sprites")
    sprites.add_argument("query", nargs="?", default="")
    sprites.add_argument("--limit", type=int, default=50)
    angles = subcommands.add_parser("angles")
    angles.add_argument("model", type=int)
    angles.add_argument("--zoom", type=float, default=1.0)
    angles.add_argument("-o", type=Path, required=True)
    args = parser.parse_args()
    if args.action == "angles":
        return rotation_sheet(args.model, args.zoom, args.o, args.game)
    if args.limit < 1:
        parser.error("--limit must be positive")
    key = args.query.casefold()
    if args.action == "models":
        result = search_models(key, args.kind, args.limit)
    else:
        cmd = [locate(), "--sprites"]
        if args.game:
            cmd.extend(["--game", args.game])
        source = json.loads(subprocess.check_output(cmd))
        matches = [name for name in source["sprites"] if key in name.casefold()]
        result = dict(ok=True, total=len(matches), sprites=matches[:args.limit])
    print(json.dumps(result, ensure_ascii=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
