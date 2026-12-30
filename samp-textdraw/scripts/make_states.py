"""Build test scenes by applying named changes to the exact rendered Pawn scene."""
import argparse
from copy import deepcopy
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from game_path import game_directory


def load(data):
    def unique(pairs):
        result={}
        for key, value in pairs:
            if key in result:
                raise ValueError(f'Повтор ключа {key!r}')
            result[key]=value
        return result
    return json.loads(data.decode('utf-8-sig'),object_pairs_hook=unique)


def build(scene, changes):
    if not isinstance(scene,dict) or not isinstance(scene.get('layers'),list):
        raise ValueError('Нужен .report.json с исходной сценой')
    if not isinstance(changes,dict) or not changes:
        raise ValueError('Укажите состояния и меняемые параметры')
    results={}
    for name, updates in changes.items():
        if not re.fullmatch(r'[a-z][a-z0-9_-]{0,62}',name) or not isinstance(updates,dict):
            raise ValueError(f'Недопустимое имя состояния или набор изменений {name!r}')
        copy=deepcopy(scene)
        for ref, props in updates.items():
            found=[l for l in copy['layers'] if isinstance(l,dict) and l.get('name')==ref]
            if len(found)!=1:
                raise ValueError(f'{name} · ожидался один слой {ref!r}, найдено {len(found)}')
            layer=found[0]
            if not isinstance(props,dict) or not props:
                raise ValueError(f'{name} · нужны свойства слоя {ref!r}')
            for field,value in props.items():
                if field not in layer or field in {'scope','name','id'}:
                    raise ValueError(f'{name} · неизвестное или неизменяемое свойство {field!r}')
                layer[field]=value
        results[name]=copy
    return results


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('report',type=Path)
    parser.add_argument('changes',type=Path)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--game',default=os.getenv('TDLAB_GAME') or game_directory(),type=Path)
    args=parser.parse_args()
    try:
        report=args.report.read_bytes()
        source=load(report)
        states=build(source.get('scene') if isinstance(source,dict) else None,load(args.changes.read_bytes()))
        out=args.out.resolve()
        inputs={args.report.resolve(),args.changes.resolve()}
        outputs={}
        for name,state in states.items():
            path=(out/(name+'.json')).resolve()
            if path in inputs or path.parent!=out or path.is_relative_to(args.game.resolve()) or re.fullmatch(r'con|prn|aux|nul|com[1-9]|lpt[1-9]',name):
                raise ValueError(f'Недопустимый путь {path}')
            outputs[path]=json.dumps(state,ensure_ascii=False,indent=2,allow_nan=False)
        out.mkdir(parents=True,exist_ok=True)
        for path,text in outputs.items():
            path.write_text(text+'\n','utf-8')
        print(json.dumps(dict(ok=True,sourceSHA256=sha256(report).hexdigest(),files=list(map(str,outputs)))))
        return 0
    except (ValueError,OSError) as exc:
        print(json.dumps(dict(ok=False,error=str(exc))))
        return 1


if __name__=='__main__':sys.exit(main())
