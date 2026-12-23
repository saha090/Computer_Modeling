import concurrent.futures as cf,subprocess as sp,pathlib as p,sys,os
P=p.Path
import shutil
root=P(__file__).resolve().parent
src=root.parents[1]/'glscene_rep/newton-dynamics/newton-4.00'
n=root/'build'
n.mkdir(exist_ok=True)
os.chdir(n)
def patch(path,a,c):
 f=n/path
 data=f.read_bytes()
 assert a in data,path
 f.write_bytes(b'// Adapted for C++Builder 12 Win32\n'+data.replace(a,c))
if not P('sdk').exists():
 shutil.copytree(src/'sdk','sdk')
 f=P('sdk/dCore/ndTypes.h')
 a=f.read_bytes().split(b'#define D_LIBRARY_EXPORT')[0].rfind(b'#if defined(_MSC_VER)')
 assert a>0
 data=f.read_bytes()
 f.write_bytes(b'// Adapted for C++Builder 12 Win32\n'+data[:a]+data[a:].replace(b'#if defined(_MSC_VER)',b'#if defined(_WIN32)',1))
 patch('sdk/dCore/ndThread.cpp',b'handle = std::thread::native_handle();',b'handle = std::thread::native_handle()._Hnd;')
 patch('sdk/dCore/ndVectorScalar.h',b'inline ndVector Floor()',b'inline ndVector Ceiling() const { return ndVector(ceilf(m_x),ceilf(m_y),ceilf(m_z),ceilf(m_w)); }\n inline ndVector Floor()')
 patch('sdk/dCollision/ndBodyKinematic.cpp',b'const ndFastRay& ray, ndFloat32 maxT',b'const ndFastRay& ray, const ndFloat32 maxT')
b=P('C:/Program Files (x86)/Embarcadero/Studio/23.0/bin')
dirs=[n/'sdk'/s for s in 'dCore dNewton dCollision dCore/tinyxml dNewton/dModels dNewton/dJoints dCollision/dMesh dNewton/dIkSolver dNewton/dModels/dVehicle dDependencies/hacd/src/VHACD_Lib/src dDependencies/hacd/src/VHACD_Lib/public dDependencies/hacd/src/VHACD_Lib/inc'.split()]
flags='-c -DD_USE_DEFAULT_NEW_AND_DELETE -w -D_D_CORE_DLL -D_D_NEWTON_DLL -D_D_COLLISION_DLL -D_D_TINY_DLL -DD_SCALAR_VECTOR_CLASS -D_D_SINGLE_LIBRARY -D_D_CORE_EXPORT_DLL -D_D_NEWTON_EXPORT_DLL -D_D_TINYXML_EXPORT_DLL -D_D_COLLISION_EXPORT_DLL'.split()

def build(f):
 obj=P(f.stem+'.obj')
 options=['-msse2'] if f.stem=='ndThreadSyncUtils' else []
 if obj.exists() and obj.stat().st_mtime>f.stat().st_mtime:return True
 r=sp.run([b/'bcc32x.exe',*flags,*options,*['-I'+str(d) for d in dirs],f],stdout=sp.PIPE,stderr=sp.STDOUT)
 P(f.stem+'.log').write_bytes(r.stdout)
 if r.returncode: print(f.name,'failed',flush=True)
 return not r.returncode

def compile_all(files):
 print('Compiling',len(files),'modules',flush=True)
 with cf.ThreadPoolExecutor(9) as ex:
  if not all(list(ex.map(build,files))):raise SystemExit(1)

files=[f for d in dirs for f in d.glob('*.cpp')]
compile_all(files)
lib=b.parent/'lib'
paths=';'.join(str(lib/x) for x in ['win32c/release','win32/release','win32/release/psdk'])
objs=' '.join(f.stem+'.obj' for f in files)
P('dll.rsp').write_text(f'-Tpd -aa -Gn -m -L"{paths}" c0d32.obj {objs},ndNewton.dll,,import32.lib cw32mti.lib,,')
sp.run([b/'ilink32.exe','@dll.rsp'],check=True)
sp.run([b/'implib.exe','ndNewton.lib','ndNewton.dll'],check=True)

for sub in ['applications/ndSandbox','thirdParty']:
 if not P(sub).exists():shutil.copytree(src/sub,sub,ignore=shutil.ignore_patterns('opencl','swigwin','tracy'))
if not P('applications/media').exists():
 shutil.copytree(src/'applications/media','applications/media',ignore=shutil.ignore_patterns('*.exe'))
if not P('thirdParty/.patched').exists():
 patch('thirdParty/imgui/imgui_draw.cpp',b'const ImVec2* points, const int points_count',b'const ImVec2* points, int points_count')
 patch('thirdParty/glatter/include/glatter/glatter_def.h',b'static __declspec(thread) DWORD thread_id;',b'static DWORD thread_id;')
 patch('thirdParty/glfw/src/osmesa_context.h',b'inline ',b'static inline ')
 P('thirdParty/.patched').touch()
from scenes import adapt
adapt(n,src)
extra=[n/d for d in 'sdk/dBrain sdk/dBrain/cpuEmulation sdk/dModel sdk/dRender sdk/dRender/Backends/RenderOpenGl applications/ndSandbox applications/ndSandbox/demos applications/ndSandbox/toolbox thirdParty/imgui thirdParty/openFBX/src thirdParty/png'.split()]
dirs+=extra+[n/'thirdParty'/d for d in 'glfw glfw/include glfw/include/GLFW glatter/include/glatter glatter/include imgui/backends'.split()]
flags=[x for x in flags if 'EXPORT' not in x]+['-D_GLFW_WIN32']
files=[f for d in extra for f in d.glob('*.cpp')]+[n/'thirdParty'/d for d in 'imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_opengl3.cpp openFBX/src/miniz.c glatter/src/glatter/glatter.c'.split()]+[f for f in P('thirdParty/glfw/src').glob('*.c') if f.name.startswith(('win32','wgl')) or f.stem in 'init input vulkan window context monitor egl_context'.split()]
files += list(P('applications/ndSandbox/plaforms/opengl').glob('*.cpp')) + list(P('applications/ndSandbox/reiforcementLearning').glob('*.cpp'))
compile_all(files)
objs=' '.join(f.stem+'.obj' for f in files)

P('exe.rsp').write_text(f'-Tpe -ap -Gn -m -L"{paths}" c0x32.obj {objs},ndSandbox.exe,,ndNewton.lib opengl32.lib glu32.lib import32.lib cw32mti.lib,,')
sp.run([b/'ilink32.exe','@exe.rsp'],check=True)

for name in ['ndNewton.dll','ndSandbox.exe']:
 import filecmp
 dest=P('applications')/name
 if not dest.exists() or not filecmp.cmp(name,dest,shallow=False): shutil.copy2(name,dest)

P('SandboxObjects.h').write_text(''.join('#pragma link "build\\\\'+f.stem+'.obj"\n' for f in files))




