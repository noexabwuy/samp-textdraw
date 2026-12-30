"""Local end-to-end checks for the skill and the external CLI. No server or game."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'scripts'))
from game_path import game_directory
import tempfile


def check(value, message):
    if not value:
        raise ValueError(message)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out',required=True,type=Path)
    parser.add_argument('--api',choices=['openmp','samp'],default='openmp')
    parser.add_argument('--game',default=os.getenv('TDLAB_GAME') or game_directory(),type=Path)
    parser.add_argument('--lab',type=Path)
    parser.add_argument('--compiler',type=Path)
    parser.add_argument('--include',action='append',default=[],type=Path)
    parser.add_argument('--define',action='append',default=[])
    args=parser.parse_args()
    base=Path(__file__).resolve().parents[1]
    shared=base/'examples'/'shop'
    shop=shared if args.api=='openmp' else base/'examples'/'samp'
    game=args.game.resolve()
    out=args.out.resolve()
    check(not out.is_relative_to(game),'Выберите папку вне игры')
    out.mkdir(exist_ok=True,parents=True)
    job=Path(tempfile.mkdtemp(dir=out,prefix='smoke-'))
    env=dict(os.environ,TDLAB_GAME=str(game))
    if args.lab:env['TDLAB_EXE']=str(args.lab.resolve())

    def run(script,*params,code=0):
        proc=subprocess.run([sys.executable,'-B','-X','utf8',base/'scripts'/script,*params],
                            cwd=job,env=env,capture_output=True,timeout=240)
        check(proc.returncode==code,script+' · '+(proc.stdout+proc.stderr).decode('utf-8','replace')[-650:])
        return json.loads(proc.stdout)

    lab='lab.py'
    profile=['--font-profile','sanltd']
    check(run(lab,*profile,'--fonts')['fonts']['sanltd'],'Пара шрифтов не распознана')
    # The per-viewer override belongs to the shown client copy. The global string remains shared.
    if args.api=='openmp':
        sample=base/'examples'/'openmp'/'viewer.pwn'
        for pid,expected in [(7,"FARE 07   $1280"),(8,"FARE 08   $3888"),(9,"NO FARE")]:
            rendered=run(lab,sample,'--player-id',str(pid),'--pawn-mode','replay','--strict',
                         '-o',job/('viewer-'+str(pid)+'.png'))
            viewer=json.loads(Path(rendered['report']).read_text('utf8'))
            check(viewer['scene']['layers'][0]['text']==expected,'Wrong per-player label')
            check(viewer['pawn']['queries'][0]['outputs']['globalText']=='NO FARE','Shared string was changed')
    ru=job/'source.inc'
    ru.write_text('Menu=TextDrawCreate(80.0,90.0,"Шефролл");\nTextDrawFont(Menu,1);\n','utf-8')
    baked=run(lab,'--bake-pawn',ru)
    check(baked['converted']==1 and r'\x98;' in Path(baked['file']).read_text('ascii'),'Конвертация Pawn')
    original=run(lab,*profile,ru,'--strict')
    again=run(lab,*profile,baked['file'],'--strict','--compare',original['png'])
    check(again['comparison']['equal'],'Изменился рендер при конвертации')
    rendered=run(lab,*profile,shop/'shop_ui.inc','--strict','-o',job/'shop.png')
    counts=rendered['counts']
    check([counts[k] for k in ('globalTD','playerTD','textures')]==[5,4,3],'Состав магазина')
    report=rendered['report']
    budget='analyze_budget.py'
    check(run(budget,report,code=3)['status']=='unknown','Неизвестный фон')
    check(run(budget,report,'--background','0','0','0','0')['status']=='ok','Пустой фон')
    check(run(budget,report,'--background','98','0','98','0',code=1)['status']=='exceeded','Пик спрайтов')
    exact = run(budget, report, '--background', '12', '252', '8', '0')
    check(exact['status'] == 'ok' and exact['peaks']['created_player']['remaining'] == 0,
          'Shop plus HUD should fit exactly in the PTD pool')
    excess = run(budget, report, '--background', '12', '253', '8', '0', code=1)
    check(excess['status'] == 'exceeded' and excess['peaks']['created_player']['remaining'] == -1,
          'One more retained HUD ID should exceed the PTD pool')
    states=run('make_states.py',report,shared/'states.json','--out',job/'states')
    matrix='render_matrix.py'
    result=run(matrix,*states['files'],*profile,'--targets',shared/'targets.json','--out',job/'matrix','--strict')
    frames=[f for s in json.loads(Path(result['report']).read_text('utf-8'))['states'] for f in s['frames']]
    check(len(frames)==18 and all(f['fontProfile']=='sanltd' and len(f['coverage'])==1 for f in frames),'Матрица')
    bad=job/'bad.json'
    bad.write_text(json.dumps([dict(hit='ShopP[playerid][2]',rect=[0,0,20,20])]),'ascii')
    failed=run(matrix,states['files'][0],*profile,'--targets',bad,'--out',job/'negative','--sizes','1024x768',code=2)
    check(failed['errors']>0,'Неверная область клика осталась незамеченной')
    result=dict(ok=True,api=args.api,folder=str(job),frames=len(frames),counts=counts,
                minCoverage=min(f['coverage'][0]['coverage'] for f in frames),
                minPrecision=min(f['coverage'][0]['precision'] for f in frames),
                pawn='skipped',sanltdRoundtrip=again['comparison']['different'])
    if args.compiler:
        flags=['--compiler',args.compiler.resolve(),'--build-dir',job/'build']
        for path in args.include:flags.extend(['--include',path.resolve()])
        for name in args.define:flags.extend(['--define',name])
        compiled=run('compile_check.py',shop/'shop.pwn',*flags)
        check(compiled['ok'] and not compiled['warnings'],'Компиляция Pawn')
        if args.api=='openmp':
            run('compile_check.py',sample,*flags)
        result['pawn']='ok'
    (job/'summary.json').write_text(json.dumps(result,indent=2),'utf-8')
    print(json.dumps(result))
    return 0


if __name__=='__main__':
    try:sys.exit(main())
    except (OSError,ValueError,subprocess.TimeoutExpired) as exc:
        print(json.dumps(dict(ok=False,error=str(exc))))
        sys.exit(1)
