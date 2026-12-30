"""Проверка одной или нескольких сцен SA-MP через TextDrawLab --stdio."""
import argparse
from hashlib import sha256
from itertools import combinations
import json
import math
import os
from pathlib import Path
import subprocess
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from game_path import game_directory
from tempfile import TemporaryDirectory


DEFAULT_SIZES = '1280x1024,1024x768,1280x800,1366x768,1920x1080,2560x1080'


def parse_args():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('inputs', nargs='+', type=Path, help='Файлы Pawn или scene.json, по одному на состояние')
    p.add_argument('--out', required=True, type=Path, help='Каталог PNG и отчётов')
    p.add_argument('--lab', default=os.getenv('TDLAB_EXE'), help='Путь к TextDrawLab.exe или каталогу с ним')
    p.add_argument('--player-id', type=int, default=0, help='Viewer for Pawn calls')
    p.add_argument('--pawn-mode', choices=['layout','replay'],default='layout')
    p.add_argument('--hover-target',help='Name of the hovered TextDraw')
    p.add_argument('--game', default=os.getenv('TDLAB_GAME'), help='Каталог GTA SA для чтения ресурсов')
    p.add_argument('--font-profile', choices=['auto','sanltd','game'], help='Источник атласа и метрик')
    p.add_argument('--font-dat', type=Path, help='Метрики для внешнего атласа')
    p.add_argument('--font-txd', type=Path, help='Дополнительный файл шрифтов TXD для всей серии')
    p.add_argument('--encoding', help='Кодировка текста в сцене, например cp1251, sanltd или translit')
    p.add_argument('--sizes', default=DEFAULT_SIZES, help='Разрешения через запятую. По умолчанию %(default)s')
    p.add_argument('--targets', type=Path, help='JSON с привязками областей клика к кнопкам')
    p.add_argument('--strict', action='store_true', help='Считать предупреждения причиной неуспеха')
    return p.parse_args()


def resolutions(spec):
    sizes = []
    for item in spec.split(','):
        try:
            w, h = map(int, item.lower().replace('×', 'x').split('x'))
        except ValueError:
            raise ValueError(f'Некорректное разрешение {item!r}. Пример 1920x1080') from None
        if not (64 <= w <= 7680 and 64 <= h <= 4320 and w*h <= 16777216):
            raise ValueError(f'Разрешение {w}x{h} за пределами возможностей стенда')
        if (w, h) not in sizes:
            sizes.append((w, h))
    return sizes


def command(args):
    from lab import locate
    cmd = [locate(args.lab), '--stdio','--player-id',str(args.player_id),'--pawn-mode',args.pawn_mode]
    if args.hover_target:cmd += ['--hover-target',args.hover_target]
    if args.game:
        cmd += ['--game', str(Path(args.game).expanduser().resolve())]
    if args.font_profile:cmd += ['--font-profile',args.font_profile]
    if args.font_dat:cmd += ['--font-dat',str(args.font_dat.expanduser().resolve(strict=True))]
    if args.font_txd:
        cmd += ['--font-txd', str(args.font_txd.expanduser().resolve(strict=True))]
    return cmd


def area(rect):
    left, top, right, bottom = rect
    return max(0, right-left) * max(0, bottom-top)


def intersection(a, b):
    return [max(a[0], b[0]), max(a[1], b[1]), min(a[2], b[2]), min(a[3], b[3])]


def outside(rect, width, height):
    return rect[0] < 0 or rect[1] < 0 or rect[2] > width or rect[3] > height


def ratio(n):
    return type(n) in (float, int) and 0 <= n <= 1


def read_targets(path):
    if not path:
        return []
    data = json.loads(path.expanduser().read_text('utf-8-sig'))
    if not isinstance(data, list) or not data:
        raise ValueError('--targets ожидает непустой массив JSON')
    for i, t in enumerate(data):
        prefix = f'Цель #{i}'
        if (not isinstance(t, dict) or set(t) - {'hit', 'visual', 'rect', 'minCoverage', 'minPrecision'}
                or 'hit' not in t or ('visual' in t) == ('rect' in t)):
            raise ValueError(f'{prefix} требует hit и ровно одно поле visual или rect')
        for key in ('hit', 'visual'):
            if key in t:
                v = t[key]
                if not ((type(v) is int and v >= 0) or (isinstance(v, str) and v)):
                    raise ValueError(f'{prefix} требует имя или числовой id в поле {key}')
        if 'rect' in t:
            r = t['rect']
            if (not isinstance(r, list) or len(r) != 4
                    or not all(type(v) in (int, float) and math.isfinite(v) for v in r)
                    or not area(r) or outside(r, 640, 448)):
                raise ValueError(f'{prefix} требует rect [лево, верх, право, низ] в сетке 640×448')
        if not ratio(t.get('minCoverage', .95)) or not ratio(t.get('minPrecision', 0)):
            raise ValueError(f'{prefix} требует пороги от 0 до 1')
    return data


def resolve(rows, ref):
    key = 'id' if isinstance(ref, int) else 'name'
    found = [row for row in rows if row[key] == ref]
    if len(found) != 1:
        raise ValueError(f'Слой {ref!r} скрыт или отсутствует' if not found
                         else f'Имя {ref!r} повторяется, укажите числовой id')
    return found[0]


def visual_rect(rows, target, w, h):
    if 'rect' in target:
        return [v * scale for v, scale in zip(target['rect'], (w/640, h/448, w/640, h/448))]
    row = resolve(rows, target['visual'])
    if not row.get('drawn') or not row.get('rect'):
        raise ValueError(f"У слоя #{row['id']} нет видимого rect. Задайте rect явно")
    # Отражённая картинка допустима. Упорядочиваем только её края, никогда не hit.
    x, y, x2, y2 = row['rect']
    return [min(x, x2), min(y, y2), max(x, x2), max(y, y2)]


def inspect(report, targets, frame):
    w, h, rows = report['width'], report['height'], report['layers']
    errors = frame['errors']
    valid = []
    frame['models'] = []
    for row in rows:
        preview = row.get('preview')
        if preview is not None:
            frame['models'].append(dict(id=row['id'], name=row['name'], **preview))
            if preview.get('changedPixels') == 0:
                errors.append(f"#{row['id']} Font 5 · модель не видна внутри превью 256×256")
            elif preview.get('touchesEdge'):
                frame['warnings'].append(f"#{row['id']} Font 5 · модель касается края превью, проверьте кадрирование")
        if not row['selectable']:
            continue
        i, hit = row['id'], row['hit']
        frame['hits'].append(dict(id=i, name=row['name'], hit=hit, drawn=row['drawn']))
        if not row['drawn']:
            errors.append(f'#{i} кликабельный слой не отрисован')
        if area(hit) <= 0:
            errors.append(f'#{i} нулевая или отрицательная ширина либо высота hit {hit}')
            continue
        if outside(hit, w, h):
            errors.append(f'#{i} hit выходит за экран {hit}')
        if row['drawn']:
            valid.append(row)

    overlaps = 0
    for a, b in combinations(valid, 2):
        common = intersection(a['hit'], b['hit'])
        if area(common):
            overlaps += 1
            if overlaps <= 100:
                errors.append(f"#{a['id']} и #{b['id']} пересекаются в {common}, {area(common)} пикс.")
    if overlaps > 100:
        errors.append(f'Ещё {overlaps-100} пересечений')
    frame['overlaps'] = overlaps

    for t in targets:
        try:
            row = resolve(rows, t['hit'])
            if not row['selectable']:
                raise ValueError(f"Слой #{row['id']} не отмечен как selectable")
            hit = row['hit']
            rect = visual_rect(rows, t, w, h)
            if not area(rect) or outside(rect, w, h):
                raise ValueError(f'Визуальная область пуста или выходит за экран {rect}')
            common = area(intersection(hit, rect)) if row['drawn'] and area(hit) else 0
            coverage = common / area(rect)
            precision = common / area(hit) if area(hit) else 0
            frame['coverage'].append(dict(target=t, id=row['id'], visualRect=rect,
                                          coverage=coverage, precision=precision))
            if coverage < t.get('minCoverage', .95) or precision < t.get('minPrecision', 0):
                raise ValueError(f'Кликом покрыто {coverage:.2%} цели, внутри цели {precision:.2%} hit')
        except ValueError as exc:
            errors.append(f"Цель {t['hit']!r} · {exc}")


def render(cmd, path, sizes, directory, encoding, targets, state):
    # Стенд читает исходные байты, включая байты SanLtd, в своей кодировке.
    # Даже если файл в редакторе меняется, у всех кадров один и тот же источник.
    data = path.read_bytes()
    state['sha256'] = sha256(data).hexdigest()
    requests = []
    directory.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=directory) as tmp:
        snapshot = Path(tmp) / path.name
        snapshot.write_bytes(data)
        for w, h in sizes:
            size = f'{w}x{h}'
            req = dict(file=str(snapshot), id=size, width=w, height=h, out=str(directory / f'{size}.png'))
            if encoding:
                req['encoding'] = encoding
            requests.append(req)
        # Один процесс на состояние. EOF завершает --stdio после последнего запроса.
        lines = ''.join(json.dumps(q) + '\n' for q in requests)
        proc = subprocess.run(cmd, input=lines.encode('ascii'), capture_output=True)
    if proc.returncode:
        msg = proc.stderr.decode('utf-8', 'replace').strip()
        if not msg and proc.stdout:
            msg = json.loads(proc.stdout.splitlines()[-1]).get('error', '')
        raise ValueError(f'TextDrawLab завершился с кодом {proc.returncode}. {msg[-1200:]}')
    replies = proc.stdout.splitlines()
    if len(replies) != len(requests):
        raise ValueError(f'Ответов --stdio {len(replies)}, ожидалось {len(requests)}')
    for req, line in zip(requests, replies):
        reply = json.loads(line)
        if reply.get('id') != req['id']:
            raise ValueError(f"Неверный id в ответе для {req['id']}")
        frame = dict(size=req['id'], errors=[], warnings=reply.get('warnings', []), hits=[], coverage=[])
        if not reply.get('ok'):
            frame['failure'] = reply.get('error', 'Стенд не создал кадр')
        else:
            report = json.loads(Path(reply['report']).read_text('utf-8-sig'))
            if (report['width'], report['height']) != (req['width'], req['height']):
                raise ValueError(f"Размер кадра отличается от {req['id']}")
            frame.update(png=reply['png'], report=reply['report'], pixelSHA256=reply['pixelSHA256'],
                         encoding=report['scene']['encoding'], fontProfile=report.get('fontProfile'))
            inspect(report, targets, frame)
        yield frame


def run(args, out, summary):
    cmd = command(args)
    targets = read_targets(args.targets)
    sizes = resolutions(args.sizes)
    summary.update(playerId=args.player_id,pawnMode=args.pawn_mode,hoverTarget=args.hover_target,sizes=[f'{w}x{h}' for w, h in sizes], targets=targets,
                   encoding=args.encoding, fontTxd=str(args.font_txd) if args.font_txd else None,
                   fontDat=str(args.font_dat) if args.font_dat else None, fontProfile=args.font_profile)
    paths = [p.expanduser().resolve() for p in args.inputs]
    folders = [out / f'{i:02d}-{p.stem}' for i, p in enumerate(paths, 1)]
    outputs = {folder / f'{w}x{h}{ext}' for folder in folders for w, h in sizes
               for ext in ('.report.json', '.png')}
    protected = paths + [p.expanduser().resolve() for p in (args.targets, args.font_txd, args.font_dat) if p]
    if outputs.intersection(protected):
        raise ValueError('Выходной файл совпадает с исходным. Укажите другой --out')
    for path, folder in zip(paths, folders):
        state = dict(file=str(path), frames=[])
        summary['states'].append(state)
        try:
            for frame in render(cmd, path, sizes, folder, args.encoding, targets, state):
                state['frames'].append(frame)
                label = f"{folder.name}/{frame['size']}"
                if 'failure' in frame:
                    summary['failures'].append(f"{label} · {frame['failure']}")
                for field in ('errors', 'warnings'):
                    summary[field].extend(f'{label} · {msg}' for msg in frame[field])
        except (OSError, ValueError, KeyError, TypeError, OverflowError) as exc:
            summary['failures'].append(f'{path} · {exc}')


def main():
    args = parse_args()
    out = args.out.expanduser().resolve()
    dest = out / 'matrix.json'
    game = Path(args.game or game_directory()).expanduser().resolve()
    protected = [*args.inputs, args.targets, args.font_txd, args.font_dat]
    if out.is_relative_to(game) or any(p and p.expanduser().resolve() == dest for p in protected):
        print('Укажите отдельный каталог --out вне папки игры и исходных файлов', file=sys.stderr)
        return 1
    summary = dict(states=[], failures=[], errors=[], warnings=[], strict=args.strict)
    try:
        run(args, out, summary)
    except (OSError, ValueError, OverflowError) as exc:
        summary['failures'].append(str(exc))
    code = 0
    if summary['failures']:
        code = 1
    elif summary['errors'] or (args.strict and summary['warnings']):
        code = 2
    summary.update(ok=code == 0, exitCode=code)
    try:
        out.mkdir(parents=True, exist_ok=True)
        dest.write_text(json.dumps(summary, ensure_ascii=False, indent=2, allow_nan=False), 'utf-8')
    except (OSError, ValueError) as exc:
        print(f'Не удалось сохранить {dest} · {exc}', file=sys.stderr)
        return 1
    print(json.dumps(dict(ok=summary['ok'], report=str(dest), failures=len(summary['failures']),
                          errors=len(summary['errors']), warnings=len(summary['warnings']))))
    return code


if __name__ == '__main__':
    sys.exit(main())
