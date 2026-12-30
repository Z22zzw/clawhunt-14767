"""UE client-only fixture. UE runs the unmodified packaged game, processes Enhanced Input and saves actual RHI backbuffers. No OS keyboard or mouse access."""
import sys,datetime,os,msvcrt,re,hashlib,json
from pathlib import Path as P
sys.path.insert(0,str(P(__file__).resolve().parent))
import NativeLean as n
from PackageNative import digest
def frames(order, parent):
 cmds={};stills={}
 def add(f,cmd):cmds.setdefault(f,[]).append(cmd)
 def key(f,name,ticks):
  add(f,'Input.+key '+name+' 1')
  add(f+ticks+1,'Input.-key '+name)
 def shot(f,name):
  while f in stills:f+=1
  stills[f]=name
 shot(34,'title');key(47,'Enter',3)
 if order in ('14767','14768'):
  key(50,'W',195); shot(174,'accelerate')
  key(202,'D',92);key(203,'SpaceBar',40)
  shot(225,'drift');shot(263,'rail')
  key(257,'S',26);shot(280,'brake')
  key(294,'P',3);shot(306,'paused');key(314,'P',3)
  base=330
 else:
  key(57,'W',3);key(57,'D',18);shot(76,'jump');key(95,'SpaceBar',3);shot(100,'dash')
  key(105,'J',3);shot(112,'jab')
  key(140,'P',3);shot(150,'paused');key(163,'P',3)
  base=190
 inputs=sorted(parent.glob('input-*'))[-1]
 for trial in ['loss','win']:
  if len(sys.argv)>3 and sys.argv[3] in ('loss','win') and sys.argv[3]!=trial:continue
  key(base-1,'R',3)
  events=(inputs/(trial+'.txt')).read_text(encoding='ascii').splitlines()
  end,_,outcome=events[-1].split()
  assert int(outcome)==int(trial=='win')
  last={}
  for line in events[:-1]:
   frame,sign,name=line.split()
   t=base+int(frame)
   if sign==':':
    if trial=='win' or name in ('waiting','miss','gate','lap2'):shot(t,trial+'-'+name)
    continue
   assert name in ('A','D','W','S','J','K','SpaceBar')
   if sign=='+':last[name]=t
   else:
    assert sign=='-' and name in last
    start=last.pop(name)
    span=t-start
    key(start,name,max(3,span) if name in ('J','K') else span)
  assert not last
  shot(base+int(end)+98,trial+'-result')
  base+=int(end)+125
 key(base,'R',3);shot(base+13,'restarted')
 for tick in range(0,base+30,48):cmds.setdefault(tick,[])
 cmds[base+40]=['quit']
 return cmds,stills
def main():
 assert __debug__ and len(sys.argv) in (3,4) and sys.argv[1] in ('--plan','--run')
 n.audit()
 order=sys.argv[2];assert order in ("14767","14730","14768")
 out=n.root/"outputs"/order
 client=next(P(x).stem for x in n.manifest[order]["projects"] if "Starter" not in x)
 jobs,stills=frames(order,out)
 if sys.argv[1]=='--plan':
  print(len(jobs),len(stills),'input plan only')
  return 0
 lock=(n.root/'tmp'/'native.lock').open('a+b')
 lock.seek(0);msvcrt.locking(lock.fileno(),msvcrt.LK_NBLCK,1)
 pkg=sorted(out.glob('package-*'))[-1]
 verified=n.load(pkg/'verified.json')
 exe,=[pkg/file for file in verified['files'] if P(file).name==client+'.exe' and P(file).parent.name=='Win64']
 for file,meta in verified['files'].items():assert digest(pkg/file)==meta['sha256']
 assert exe.is_file() and exe.resolve().is_relative_to(pkg.resolve())
 gate=n.gate()
 if gate['blocked']:print(gate);return 12
 folder=out/('play-'+datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f'))
 folder.mkdir()
 shots=folder/'Frames';shots.mkdir()
 user=folder/'User';user.mkdir()
 stills={f:('%03d-'%(i+1))+stills[f] for i,f in enumerate(sorted(stills))}
 for f,name in stills.items():jobs.setdefault(f,[]).append('Shot filename='+str((shots/(name+'.png')).as_posix())+' -nosuffix')
 assert [f for f in jobs if 'quit' in jobs[f]]==[max(jobs)]
 queue=','.join(str(f)+':'+action for f in sorted(jobs) for action in jobs[f])
 assert ',' not in str(shots)
 commands=folder/'Binaries';commands.mkdir()
 jobs[0]=[]
 frameset=sorted(jobs)
 for i,tick in enumerate(frameset):
  lines=list(jobs[tick])
  if i+1<len(frameset):
   nxt=frameset[i+1]
   lines.append(('defer '*(nxt-tick))+'exec '+(commands/(str(nxt)+'.txt')).as_posix())
  (commands/(str(tick)+'.txt')).write_text('\n'.join(lines)+'\n',encoding='ascii')
 env=os.environ.copy()
 env.update(OMP_NUM_THREADS='1',TEMP=str(n.root/'tmp/tmp'),TMP=str(n.root/'tmp/tmp'),TMPDIR=str(n.root/'tmp/tmp'))
 log=folder/'Player.log'
 args=[exe,'-unattended','-RenderOffscreen','-NoSplash','-NoP4','-NoSound','-windowed','-ResX=1920','-ResY=1080','-UseFixedTimeStep','-fps=60','-seconds='+str(int(max(jobs)/60)+8),'-Exec='+(commands/'0.txt').as_posix(),'-UserDir='+str(user),'-AbsLog='+str(log)]
 n.save(folder/'plan.json',dict(gate=gate,package=pkg.name,sha=digest(exe),args=list(map(str,args)),frameIntents=stills,method='Packaged Windows Development EXE with UE Enhanced Input key commands and UE Shot. Offscreen RHI. Programmed inputs, not a manual play or performance benchmark.'))
 r=n.bounded(args,exe.parent,env)
 n.save(folder/'exit.json',r)
 print(folder,r)
 if not log.exists():return 1
 from PIL import Image,ImageStat
 meta={}
 for path in sorted(shots.glob('*.png')):
  with Image.open(path) as im:
   im.load()
   meta[path.stem]=dict(size=list(im.size),sha256=digest(path),pixelSha=hashlib.sha256(im.tobytes()).hexdigest(),sigma=ImageStat.Stat(im).stddev[:3])
 text=log.read_text(encoding='utf-8-sig',errors='replace')
 errors=[s[:240] for s in text.splitlines() if ('Fatal error' in s or 'LogWindows: Error:' in s) and 'token' not in s.lower()][:4]
 n.save(folder/'capture.json',dict(images=meta,logSHA=digest(log),errorCount=len(errors),registered=text.count('LogPlayerManagement: Execing'),visualCheck='pending',RHI='Null' if 'Using Null RHI' in text else 'see Player.log'))
 print(len(meta),'captures',len({r['pixelSha'] for r in meta.values()}),'different frames')
 if r['stop'] or r['exitCode'] or errors or set(meta)!=set(stills.values()):return 1
 if len({r['pixelSha'] for r in meta.values()})<8 or any(v['size']!=[1920,1080] or max(v['sigma'])<8 for v in meta.values()):return 1
 print('Technical capture checks passed. Content and input effects still require inspection.')
 return 0
if __name__=='__main__':
 if not __debug__:raise RuntimeError()
 sys.exit(main())