"""Check contrast, overlaps, draw order and UseBox drift in TextDrawLab reports."""
import argparse
from itertools import combinations
import json
from pathlib import Path


def rgba(value):
    return tuple(int(value[index:index+2], 16) / 255 for index in range(0, 8, 2))


def composite(foreground, background):
    alpha = foreground[3]
    return tuple(foreground[i] * alpha + background[i] * (1 - alpha) for i in range(3)) + (1.0,)


def luminance(color):
    linear = [value / 12.92 if value <= 0.04045 else ((value + 0.055) / 1.055)**2.4 for value in color[:3]]
    return sum(weight * value for weight, value in zip((.2126, .7152, .0722), linear))


def contrast(a, b):
    high, low = sorted((luminance(a), luminance(b)), reverse=True)
    return (high + .05) / (low + .05)


def rectangle(values):
    if values:
        a, b, c, d = values
        return min(a, c), min(b, d), max(a, c), max(b, d)
    return None


def area(rect):
    return max(0, rect[2] - rect[0]) * max(0, rect[3] - rect[1])


def intersection(a, b):
    return max(a[0], b[0]), max(a[1], b[1]), min(a[2], b[2]), min(a[3], b[3])


def contains(rect, point):
    return rect[0] <= point[0] <= rect[2] and rect[1] <= point[1] <= rect[3]


def inspect(report):
    scene = report["scene"]
    layers = scene["layers"]
    rows = [row for row in report["layers"] if row["drawn"]]
    drawn = [(row, layers[row["id"]], rectangle(row.get("rect"))) for row in rows]
    surfaces = [(row, data, rect) for row, data, rect in drawn
                if rect and (data["font"] >= 4 or data["box"])]
    warnings = []
    for row, layer, _ in drawn:
        if layer["font"] >= 4 or not row.get("resolved", "").strip(" _."):
            continue
        if not row.get("lines") or not row.get("pos"):
            continue
        # The anchor samples nearby surfaces. Photos and textured backgrounds need visual review.
        background = rgba(scene["clear"])
        anchor = row["pos"]
        for other, surface, bounds in surfaces:
            if not contains(bounds, anchor):
                continue
            if surface["box"] and surface["font"] < 4:
                background = composite(rgba(surface["boxColor"]), background)
            elif surface["font"] == 4 and surface["text"].lower() == "ld_spac:white":
                background = composite(rgba(surface["color"]), background)
                if other["id"] > row["id"]:
                    warnings.append(dict(kind="draw-order", layer=row["name"], surface=other["name"]))
        foreground = composite(rgba(layer["color"]), background)
        ratio = contrast(foreground, background)
        if ratio < 4.5:
            warnings.append(dict(kind="anchor-contrast", layer=row["name"], ratio=round(ratio, 2)))
    hits = [(row["name"], row.get("hit")) for row in rows if row["selectable"]]
    hits = [(name, tuple(hit)) for name, hit in hits if hit and area(hit)]
    for (first, a), (second, b) in combinations(hits, 2):
        overlap = area(intersection(a, b))
        if overlap:
            warnings.append(dict(kind="click-overlap", layers=[first, second], pixels=overlap))
    return warnings


def usebox_heights(report):
    layers = report["scene"]["layers"]
    return {
        row["id"]: (row["name"], (rect[3] - rect[1]) * 448 / report["height"])
        for row in report["layers"]
        if row["drawn"] and layers[row["id"]]["box"] and layers[row["id"]]["font"] < 4
        and (rect := rectangle(row.get("rect")))
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reports", type=Path, nargs="+", help="Reports for the same scene at different sizes")
    parser.add_argument("--strict", action="store_true", help="Return 2 if there are warnings")
    args = parser.parse_args()
    reports = [json.loads(path.read_text(encoding="utf-8-sig")) for path in args.reports]
    first = reports[0]
    baseline = usebox_heights(first)
    warnings = []
    for report in reports:
        if report["scene"]["layers"] != first["scene"]["layers"]:
            parser.error("Use reports from the same layout and state")
        size = f'{report["width"]}x{report["height"]}'
        warnings.extend(dict(size=size, **issue) for issue in inspect(report))
        for index, (name, height) in usebox_heights(report).items():
            if index not in baseline:
                continue
            difference = abs(height - baseline[index][1])
            if difference >= 1.0:
                warnings.append(dict(kind="usebox-drift", layer=name, size=size,
                                     difference=round(difference, 2)))
    print(json.dumps(dict(ok=not warnings, warnings=warnings), ensure_ascii=True))
    return 2 if args.strict and warnings else 0


if __name__ == "__main__":
    raise SystemExit(main())
