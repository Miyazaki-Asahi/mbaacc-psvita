"""Compile a cheap normal-entry branch, retaining every alternate PC.
Only the build copy is changed. If a table also contains its primary PC
or differs from the known lifted template, leave the function untouched.
"""
from pathlib import Path
import re

table=re.compile(
 rb"    \{\n        static const struct \{ uint32_t a; void \*p; \} _t\[\] = \{\n"
 rb"(?P<rows>(?:    \{ 0x[0-9a-fA-F]{8}u, &&L_[0-9a-fA-F]{8} \},\n){5,})"
 rb"        \};\n        int _i; *\n"
 rb"        for \(_i = 0; _i < \(int\)\(sizeof\(_t\)/sizeof\(_t\[0\]\)\); _i\+\+\)\n"
 rb"            if \(_t\[_i\]\.a == _at\) \{ goto \*_t\[_i\]\.p; \}\n"
 rb"        if \(_at != 0x(?P<pc>[0-9a-fA-F]{8})u\) return;\n    \}")
def guarded(data):
 def replace(m):
  pc=m['pc']
  if b'0x'+pc.lower()+b'u' in m['rows'].lower():return m[0]
  # Matching interior entries branch away. Only failed lookups return.
  return b'    if (_at != 0x'+pc+b'u) '+m[0][4:].rsplit(b'        if (',1)[0]+b'        return;\n    }'
 from tools.sparse62 import accelerate
 if b'void f_004B8530_enter(' in data:data=fall76(data)
 return accelerate(table.sub(replace,data))
def stage(src,build):
 src=Path(src)
 raw=src.read_bytes().replace(b'\r\n',b'\n')
 out=guarded(raw)
 if raw==out:return src
 dest=Path(build)/'entry58'/src.name
 dest.parent.mkdir(exist_ok=True)
 if not dest.exists() or dest.read_bytes()!=out:dest.write_bytes(out)
 return dest


def fall76(data):
 # Keep the lifted image unchanged. R76 accelerates only the main,
 # five-lane BG16 movement loop. Its interior labels are untouched.
 if b'mb_fall76(' not in data:
  marker=b'    /* R43 PC loop 004B8580 */'
  assert data.count(marker)==1
  data=data.replace(marker,b'''#if defined(__vita__) && defined(__arm__)
    { extern void mb_fall76(X86Guest *); mb_fall76(g); }
#endif
'''+marker)
 # Only the normal start of the drawing loop owns the full particle list.
 # The translated loop and its interior entry points remain the fallback.
 if b'void f_004B5CC0_enter(' in data and b'mb_blossom94(' not in data:
  tick=b'L_004b5284: ;'
  draw=b'L_004b60d0: ;'
  assert data.count(tick)==data.count(draw)==1
  data=data.replace(tick,tick+b"""
#if defined(__vita__) && defined(__arm__)
    { extern void mb_petals94(X86Guest *); mb_petals94(g); }
#endif""")
  data=data.replace(draw,b"""#if defined(__vita__) && defined(__arm__)
    { extern int mb_blossom94(X86Guest *); if(mb_blossom94(g))goto L_004b62df; }
#endif
"""+draw)
 return data
