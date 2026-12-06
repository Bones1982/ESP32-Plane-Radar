"""Export reviewable source only; never package device dumps or local tooling."""
from pathlib import Path
import argparse,zipfile
root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('output');a=p.parse_args()
allowed={'README.md','LICENSE','platformio.ini','.gitignore','docs','scripts','src','include','data','partitions','tests','licenses','.github','hardware','3d-printing','photos'}
blocked={'.git','.pio','.vscode','__pycache__','private','backups','node_modules'}
files=[]
for f in root.rglob('*'):
 if not f.is_file():continue
 rel=f.relative_to(root)
 if rel.parts[0] not in allowed or any(v in blocked for v in rel.parts):continue
 if f.name.startswith(('.env','secrets','credentials')) or f.suffix.lower() in {'.log','.bin','.elf','.map','.pyc','.zip'}:continue
 files.append((f,rel))
with zipfile.ZipFile(a.output,'w',zipfile.ZIP_DEFLATED) as z:
 for f,rel in sorted(files,key=lambda v:str(v[1])):z.write(f,Path('airline-radar')/rel)
print(f'Exported {len(files)} source/document files to {a.output}')
