"""Run host C++17 checks without placing executables in the source tree."""
from pathlib import Path
import os,platform,subprocess,tempfile
root=Path(__file__).resolve().parents[1]
compiler=os.environ.get('CXX','c++')
base=[compiler,'-std=c++17','-I'+str(root/'include')]
if platform.system()=='Darwin':
 sdk=subprocess.check_output(['xcrun','--sdk','macosx','--show-sdk-path'],text=True).strip()
 base+=['-isysroot',sdk]
 if Path(sdk,'usr/include/c++/v1').exists():base+=['-isystem',str(Path(sdk,'usr/include/c++/v1'))]
with tempfile.TemporaryDirectory(prefix='airline-radar-tests-') as tmp:
 Path(tmp,'work').mkdir()
 for source in sorted((root/'tests').glob('*_test.cpp')):
  cmd=base.copy()
  if source.stem=='json_array_cursor_test':
   dep=root/'.pio/libdeps/supermini/ArduinoJson/src'
   if not dep.exists():raise SystemExit("Run pio run -e supermini first to install ArduinoJson")
   cmd+=['-I'+str(dep)]
  if source.stem=='trail_store_test':cmd+=['-I'+str(root/'tests/host_stubs'),str(root/'src/services/trail_store.cpp')]
  if source.stem in {'airport_cycles_test','agl_test'}:cmd+=[str(root/'src/data/hub_terrain_data.cpp')]
  binary=str(Path(tmp,source.stem))
  subprocess.run(cmd+[str(source),'-o',binary],check=True)
  subprocess.run([binary],cwd=tmp,check=True)
  print(source.stem,'passed',flush=True)
