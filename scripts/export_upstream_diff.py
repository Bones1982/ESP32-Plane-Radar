"""Regenerate the reviewable text-source patch against the original radar baseline."""
from pathlib import Path
import subprocess,difflib,hashlib,json
r=Path(__file__).resolve().parents[1];d=r/'docs'
base='139a3ac7d173d0f1a03ac66d121e2dc8aba35718'
tracked=subprocess.check_output(['git','-C',str(r),'ls-tree','-r','--name-only',base],text=True).splitlines()
paths=set(tracked)
for p in r.rglob('*'):
 if p.is_file() and not any(x in {'.git','.pio','.vscode','docs','licenses','3d-printing','photos'} for x in p.relative_to(r).parts):paths.add(p.relative_to(r).as_posix())
patch=[];manifest=[]
for rel in sorted(paths):
 p=r/rel
 if rel.startswith(('docs/','licenses/','.vscode/')):continue
 try:old=subprocess.check_output(['git','-C',str(r),'show',f'{base}:{rel}'],stderr=subprocess.DEVNULL)
 except subprocess.CalledProcessError:old=b''
 new=p.read_bytes() if p.is_file() else b''
 if old==new:continue
 manifest.append({'path':rel,'kind':'modified' if rel in tracked else 'added','sha256':hashlib.sha256(new).hexdigest()})
 if b'\x00' not in old+new:
  try:patch.extend(difflib.unified_diff(old.decode().splitlines(True),new.decode().splitlines(True),fromfile='a/'+rel if old else '/dev/null',tofile='b/'+rel))
  except UnicodeDecodeError:pass
(d/'upstream/firmware-changes.patch').write_text(''.join(line if line.endswith('\n') else line+'\n\\ No newline at end of file\n' for line in patch))
(d/'upstream/change-manifest.json').write_text(json.dumps({'baseline':base,'files':manifest},indent=2)+'\n')
print('Upstream source comparison updated.')
