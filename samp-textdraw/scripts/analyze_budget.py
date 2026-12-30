#!/usr/bin/env python3
"""Подсчёт одновременных TextDraw по полным отчётам TextDrawLab."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path


FIELDS = ("created_global", "created_player", "visible_font4", "visible_font5")
LIMITS = {"created_global": 2048, "created_player": 256,
          "visible_font4": 100, "visible_font4_5": 200}
STATUSES = ("ok", "exceeded", "error", "unknown")


def load_report(path):
    data = json.loads(Path(path).read_text(encoding="utf-8-sig"))
    scene = data.get("scene") if isinstance(data, dict) else None
    if not isinstance(scene, dict) or not isinstance(scene.get("layers"), list):
        raise ValueError(f"{path}: нужен полный .report.json с scene.layers")
    counts = dict.fromkeys(FIELDS, 0)
    visible = 0
    for i, layer in enumerate(scene["layers"]):
        if not isinstance(layer, dict):
            raise ValueError(f"{path}: неверный слой {i}")
        scope, font = layer.get("scope", "global"), layer.get("font")
        shown = layer.get("visible", True)
        if (scope not in ("global", "player") or type(font) is not int
                or not 0 <= font <= 5 or type(shown) is not bool):
            raise ValueError(f"{path}: проверь scope, font и visible слоя {i}")
        counts["created_" + scope] += 1
        if shown:
            visible += 1
            if font in (4, 5):
                counts[f"visible_font{font}"] += 1
    expected = dict(total=len(scene["layers"]), visible=visible,
                    globalTD=counts["created_global"], playerTD=counts["created_player"],
                    textures=counts["visible_font4"] + counts["visible_font5"])
    summary = data.get("counts", {})
    if not isinstance(summary, dict) or any(
            k in summary and summary[k] != v for k, v in expected.items()):
        raise ValueError(f"{path}: counts расходится с scene.layers")
    return {**counts, "report_ok": data.get("ok")}


def parse_background(values):
    result = {}
    for field, raw in zip(FIELDS, values):
        if not re.fullmatch(r"[0-9]+|\?", raw):
            raise ValueError(f"Фон {field} должен быть неотрицательным целым числом или ?")
        result[field] = None if raw == "?" else int(raw)
    g, p, f4, f5 = result.values()
    if g is not None and p is not None and g + p < (f4 or 0) + (f5 or 0):
        raise ValueError("В фоне видимых спрайтов и моделей больше, чем созданных TD")
    return result


def summarize(screens, visible, hidden, background):
    minimum, unknown = {}, []
    for key in FIELDS:
        active = visible + hidden if key.startswith("created") else visible
        minimum[key] = sum(screens[name][key] for name in active) + (background[key] or 0)
        if background[key] is None:
            unknown.append(key)
    minimum["visible_font4_5"] = minimum["visible_font4"] + minimum["visible_font5"]
    if "visible_font4" in unknown or "visible_font5" in unknown:
        unknown.append("visible_font4_5")
    totals = {k: None if k in unknown else v for k, v in minimum.items()}
    margins = {k: None if k in unknown else cap - minimum[k] for k, cap in LIMITS.items()}
    exceeded = [k for k, cap in LIMITS.items() if minimum[k] > cap]
    return dict(status="exceeded" if exceeded else "unknown" if unknown else "ok",
                visible=visible, hidden=hidden, background=background,
                totals=totals, minimum=minimum, remaining=margins, exceeded=exceeded)


def analyze(options):
    screens = {"main": load_report(options.report)}
    for name, path in options.overlap:
        if name in screens or not name or name == "-" or "," in name or name.strip() != name:
            raise ValueError(f"Неверное или повторное имя экрана {name!r}")
        screens[name] = load_report(path)
    default = parse_background(options.background)
    overrides = {}
    for name, *values in options.state_background:
        if name in overrides:
            raise ValueError(f"Фон {name!r} задан дважды")
        overrides[name] = parse_background(values)
    states, used = {}, set()
    for name, shown, hidden in options.state or [("all", ",".join(screens), "-")]:
        if name in states or not name:
            raise ValueError(f"Неверное или повторное имя состояния {name!r}")
        visible, retained = (list(map(str.strip, s.split(","))) if s != "-" else []
                             for s in (shown, hidden))
        items = visible + retained
        if len(set(items)) != len(items) or set(items) - screens.keys():
            raise ValueError(f"{name}: экран указан дважды или не объявлен")
        used.update(items)
        states[name] = summarize(screens, visible, retained, overrides.pop(name, default))
    if overrides:
        raise ValueError("Неизвестное состояние для фона: " + ", ".join(overrides))
    if screens.keys() - used:
        raise ValueError("Экраны без состояния: " + ", ".join(sorted(screens.keys() - used)))
    peaks = {}
    for key, limit in LIMITS.items():
        maximum = max(s["minimum"][key] for s in states.values())
        known = all(s["totals"][key] is not None for s in states.values())
        peaks[key] = dict(total=maximum if known else None, minimum=maximum,
                          remaining=limit - maximum if known else None,
                          minimum_at=[n for n, s in states.items() if s["minimum"][key] == maximum])
    statuses = {s["status"] for s in states.values()}
    status = "exceeded" if "exceeded" in statuses else "unknown" if "unknown" in statuses else "ok"
    return dict(status=status, limits=LIMITS, peaks=peaks, screens=screens, states=states)


def main():
    parser = argparse.ArgumentParser(
        description="Проверить бюджет SA-MP для одного игрока и всех созданных глобальных TD.",
        epilog="Код 0 — в пределах бюджета, 1 — превышение, 2 — ошибка, 3 — неизвестный фон.")
    parser.add_argument("report", help="полный .report.json основного экрана main")
    parser.add_argument("--overlap", nargs=2, action="append", default=[], metavar=("NAME", "REPORT"),
                        help="добавить отдельный экран, разрешено повторять")
    parser.add_argument("--state", nargs=3, action="append", metavar=("NAME", "VISIBLE", "HIDDEN"),
                        help="имена экранов через запятую или - для пустого списка. "
                             "Отсутствующие экраны уничтожены. Без --state все показаны вместе")
    cols = ("GLOBAL", "PLAYER", "FONT4", "FONT5")
    parser.add_argument("--background", nargs=4, default=["?"] * 4, metavar=cols,
                        help="созданные TD и PTD, видимые спрайты и модели вне отчётов. "
                             "Неизвестные значения помечай знаком ?")
    parser.add_argument("--state-background", nargs=5, action="append", default=[],
                        metavar=("NAME", *cols), help="заменить фон для одного состояния")
    parser.add_argument("--out", type=Path, help="записать результат в .json вместо stdout")
    options = parser.parse_args()
    try:
        result = analyze(options)
        payload = json.dumps(result, ensure_ascii=False, indent=2) + "\n"
        if options.out:
            if options.out.suffix.lower() != ".json" or any(
                    options.out.resolve() == Path(p).resolve()
                    for p in [options.report] + [path for _, path in options.overlap]):
                raise ValueError("Для --out нужен отдельный файл .json")
            options.out.write_text(payload, encoding="utf-8")
        else:
            sys.stdout.buffer.write(payload.encode("utf-8"))
    except (ValueError, OSError) as exc:
        parser.error(str(exc))
    return STATUSES.index(result["status"])


if __name__ == "__main__":
    raise SystemExit(main())
