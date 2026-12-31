"""Generate primary draw callbacks in a standalone unit. Keep every non-primary entry original."""
from pathlib import Path
from hashlib import sha256
import re
HOT54=(0x4b4dc0,0x4b7060,0x4b8530,0x4b88b0,0x4b8cd0,0x4b8df0,0x4b8f80,0x4c0220,0x4c0ab0)
# Battle actors, effects and the Round/HUD writers dispatched from 00476C70.
HOT58=(0x46e2e0,0x454130,0x476A90,0x476760,0x475F30,0x4762F0,0x476950,0x4760E0)
# R64: isolate the highest repetition character, HUD and layer callbacks.
# Guest register, PC and memory writes are taken from the original lift.
# Alternate PC calls still resolve to the original *_enter implementation.
FIGHT64=(0x4540c0,0x458e80,0x456e90,0x455620,0x45f210,0x462560,0x462c80,0x46b660,
         0x46c760,0x46c7d0,0x46c820,0x46c940,0x46cb90,0x46d510,0x46d680,
         0x46ea20,0x46eaf0,0x46eca0,0x475e70,0x476380,0x4766d0,0x476c70)
QUEUE64=(0x4b4d00,0x4b4d70,0x4b9540,0x4be090,0x4be950,0x4bea20,0x4bfac0,
         0x4c02b0,0x4c0380,0x4be290,0x4bead0,0x4c04e0)
# R80. These are regular, externally dispatched primary entry points.
# Keep the alternate entries in the original object, and use the same
# low-RAM fast path and guarded fallback as the queue and actor code.
DRAW80=(0x4adb10,0x4c0690,0x4c0770,0x4b7d80,0x4b6d10,0x406ae0,0x426100,0x4f4a26)
# Queue builders selected by profiling linked battle frames. Keep all
# alternate entries in funcs_0. For the normal entry the PC is a compile
# time constant, so GCC can drop the backwards label lookup.
SPRITE78=(0x403a70,0x414e20,0x415580,0x415770,0x415a00,0x415ef0,
          0x415f50,0x416110,0x4162b0,0x4163b0,0x4164c0)
def wrap54():return ['-Wl,--wrap=f_%08X'%pc for pc in HOT54+HOT58+FIGHT64+QUEUE64+SPRITE78+DRAW80]

# These three leaves have no calls out and all paths have balanced x87
# pushes/pops at each join. Pin their lifted bodies, including the branches:
# a different lift must be checked again before using fixed slot numbers.
LEAVES90={
 0x415ef0:'d1c90076dffdfc4e613a4e6c5a4e92e8387b1047971b2ec7ea668514cb018aec',
 0x415f50:'882ac2d73d174e5a25d8d2f0fa9993bd74e850052d1e2e54ed5b44d20a63f631',
 0x4163b0:'7f7d5f341d584faf1c96c5df84d4a6a8cca29205a847abe730602577876eacbb'}
def vertex90(block,pc):
 if sha256(block.encode()).hexdigest()!=LEAVES90[pc]:
  raise ValueError('Review vertex leaf %08X before lowering x87'%pc)
 # (register, first byte, end). The two pointer arguments may alias.
 # Keep every read/store in original order, including the stack scratch.
 spans={0x415ef0:[(1,0,48),(0,8,120)],
        0x415f50:[(1,0,64),(2,8,120),(4,-4,0)],
        0x4163b0:[(0,32,136),(4,-16,20)]}[pc]
 header=[f'    extern void f_{pc:08X}_enter(X86Guest*, uint32_t);']
 for r,start,end in spans:
  header.append(f'    uint8_t *const span90_{r}=X86PTR(g,g->r[{r}]+({start}),{end-start});')
 check=' || '.join(f'!span90_{r}' for r,_,_ in spans)
 header.append(f'    if(__builtin_expect({check},0)){{f_{pc:08X}_enter(g,0x{pc:08X}u);return;}}')
 if pc==0x415f50:
  # A signaling NaN in W must be quieted by the exact original spill
  # sequence before division. Keep the slow path for these four lanes.
  header.append('    if(__builtin_expect(nonfinite90(span90_1),0)){full90(g);return;}')
 # Dead x87 slots are guest-visible too. Keep the final value of each
 # modified slot, even if it is popped; all arithmetic stays long double.
 depth=0
 touched=0
 out=[]
 for line in block.splitlines():
  def st(n):
   assert 0<=n<depth
   return 'st90_'+str(depth-n)
  line=re.sub(r'ST\((\d)\)',lambda m:st(int(m[1])),line)
  m=re.search(r'x87_(\w+)\(g, ?(.+?)\);',line)
  if m and m[1] not in ('cc','fnstsw'):
   op,v=m.groups()
   if op in ('push','dup'):
    if op=='dup':v=st(int(v))
    depth+=1
    touched=max(depth,touched)
    x=f'{st(0)} = {v};'
   else:
    a,b=st(0),st(int(v))
    if op=='xch':x=f'{{long double tmp90={a}; {a}={b}; {b}=tmp90;}}'
    elif op=='fdiv':x=f'{a}={a}/{b};'
    elif op=='fdivr':x=f'{a}={b}/{a};'
    elif op=='fstp_st':x=f'{b}={a}; x87_pop(g);'
    else:raise ValueError(op)
   line=line.replace(m[0],x)
  if 'x87_pop(g);' in line:
   depth-=1
   assert depth>=0
   line=line.replace('x87_pop(g);','')
  if line.strip()=='return;':
   assert depth==0
   out.extend(f'    g->st[(g->top+{8-j})&7]=st90_{j};' for j in range(1,touched+1))
  if line.strip():out.append(line)
 assert depth==0 and touched<=8
 header.extend(f'    long double st90_{j};' for j in range(1,touched+1))
 body='\n'.join(out)
 for r,start,end in spans:
  # In 4163B0 ESP temporarily changes twice. Its scratch accesses use
  # the standard helpers. ECX is the descriptor, not the vertex array.
  if pc==0x4163b0 and r==4:continue
  bias=0 if r!=4 else -4
  def access(m):
   off=int(m[2])+bias-start
   assert 0<=off<=end-start-4
   addr=f'span90_{r}+{off}'
   return f'load90({addr})' if m[1]=='rd' else f'save90({addr},'
  body=re.sub(r'(rd|wr)_f32\(g, (\d+) \+ g->r\['+str(r)+r'\](?:\)|, )',access,body)
 return body.replace('    uint8_t *const low86=', '\n'.join(header)+'\n    uint8_t *const low86=',1)

# R110. Only optimize exact lifted straight-line code. A label, a conditional,
# another call or even unfamiliar spelling terminates a run. Alternate entry
# points and the checked slow paths remain in their original units.
_REG110 = r'g->r\[[0-7]\]'
_VAL110 = rf'(?:{_REG110}|0x[\dA-Fa-f]+u|_e[bs]i|_edi|_ebp)'
_MATH110 = re.compile(r'    \{ uint32_t _t = ('+_REG110+r'); op_(?:(add|sub|logic)_sz\(g, &_t, ('+_VAL110+
                      r'), 4(?:, ([012]))?|(shl|shr)32\(g, &_t, \(\(unsigned\)\((0x[\da-fA-F]+u)\)\) & 31)\); \1 = \(uint32_t\)\(_t\); \}')
_CMP110 = re.compile(r'    op_(?:cmp|test)_sz\(g, '+_VAL110+', '+_VAL110+r', [124]\);')
_MOV110 = re.compile(r'    '+_REG110+r' = \(uint32_t\)\('+_VAL110+r'\);')

def dead110(block):
 # Only a full replacement of all six arithmetic flags qualifies. Never
 # propagate through a branch, guest memory access or partial flag writer.
 out=block.split('\n')
 overwritten=False
 for i in range(len(out)-1,-1,-1):
  line=out[i]
  if _MOV110.fullmatch(line):continue
  hit=_MATH110.fullmatch(line)
  if not hit:
   overwritten=bool(_CMP110.fullmatch(line))
   continue
  reg,op,arg,logic,shift,count=hit.groups()
  if overwritten:
   sign={'add':'+','sub':'-','logic':{'0':'&','1':'|','2':'^'}.get(logic),
         'shl':'<<','shr':'>>'}[op or shift]
   out[i]=f'    {reg} {sign}= '+(arg or f'({count} & 31u)')+';'
  # SHL/SHR leave AF unchanged, so don't use them as proof.
  overwritten=overwritten or bool(op)
 return '\n'.join(out)

_PUSH110=re.compile(r'    g->r\[4\] -= 4; WR32\(g, g->r\[4\], (g->r\[[0-35-7]\]|0x[\da-fA-F]+u|_esi|_edi|_ebp)\); ESP_REC\(0x[\dA-F]+u, g->r\[4\]\);')
_POP110=re.compile(r'    \{ uint32_t _v = RD32\(g, g->r\[4\]\); g->r\[4\] \+= 4; (g->r\[[0-35-7]\]) = \(uint32_t\)\(_v\); ESP_REC\(0x[\dA-F]+u, g->r\[4\]\); \}')
_COLOR110=re.compile(r'    WR32\(g, (\d{1,3}) \+ g->r\[4\], \(uint32_t\)\((g->r\[[0-7]\])\)\);')

def stack110(block):
 # WR32/RD32 use memcpy below end86, with one watched write. Use a
 # single conservative range guard for runs of plain stack accesses,
 # retaining guest order and the original checked sequence on failure.
 lines=block.split('\n')
 out=[]
 i=0
 while i<len(lines):
  for pattern in (_PUSH110,_POP110,_COLOR110):
   if pattern.fullmatch(lines[i]):break
  else:
   out.append(lines[i]);i+=1
   continue
  seq=[]
  j=i
  while j<len(lines) and (m:=pattern.fullmatch(lines[j])):
   seq.append(m.groups());j+=1
  if len(seq)<3:
   out.extend(lines[i:j]);i=j
   continue
  size=4*len(seq)
  if pattern==_PUSH110:
   guard=f'sp>={size}u && sp<=end86 && sp<=0x03d00000u'
   fast=[f'put101(low86+(sp-{4*n}u),{reg});' for n,(reg,) in enumerate(seq,1)]
   fast.append(f'g->r[4]=sp-{size}u;')
  elif pattern==_POP110:
   guard=f'sp<0x03d00000u && sp+{size-4}u<end86'
   fast=[f'{reg}=get101(low86+sp+{4*n}u);' for n,(reg,) in enumerate(seq)]
   fast.append(f'g->r[4]=sp+{size}u;')
  else:
   high=max(int(off) for off,_ in seq)
   guard=f'sp<0x03cf0000u && sp+{high}u<end86'
   fast=[f'put101(low86+sp+{off}u,{reg});' for off,reg in seq]
  out.append('    { unsigned sp=g->r[4]; if(__builtin_expect('+guard+',1)){')
  out.extend('        '+x for x in fast)
  out.append('    }else{')
  out.extend('    '+x for x in lines[i:j])
  out.append('    }}')
  i=j
 return '\n'.join(out)


# R111: Prove the six flags dead on BOTH destinations of a lifted
# compare/jump before turning it into an ordinary typed branch. Ignore
# unrecognized lines even when they look harmless. In particular a guest
# call (including a draw or a stack hook) can observe a full EFLAGS word.
_VAL111=rf'(?:{_VAL110}|RD(?:8|16|32)\(g, -?\d+ \+ {_VAL110}(?: \+ {_REG110}\*[1248])?\)|\(uint(?:8|16)_t\)\({_REG110}\))'
_TEST111=re.compile(rf'    op_(cmp|test)_sz\(g, ({_VAL111}), ({_VAL111}), ([124])\);')
_JUMP111=re.compile(r'    if \(cc_(e|ne|g|ge|l|le|a|ae|b|be)\(g\)\) goto (L_[a-f0-9]+);')
_NEUTRAL111=re.compile(rf'    (?:{_REG110} = \(uint32_t\)\({_VAL111}\);|WR(?:8|16|32)\(g, (?:\d+ \+ {_VAL110}|\d+), (?:\(uint32_t\)\({_VAL111}\)|{_VAL111})\);|x87_push\(g, [01]\.0L\);|g_x86_insn = 0x[0-9A-F]+u;|    _fp = g->r\[4\];)')
# R112. Extend the dead flag proof to a single branch successor when
# the other path needs the exact flags (e.g. a device state change).
# Save operands before any interleaved loads or writes; materialize the
# original cmp/test only on the exit that may still observe the flags.
_V112=_VAL111.replace('_e[bs]i','_esi|_ebx')
_OP112=re.compile(_MATH110.pattern.replace(_VAL110,_V112))
_MUL112=re.compile(rf'    \{{ uint32_t _t = ({_REG110}); op_imul32\(g, &_t, ({_V112})\); \1 = \(uint32_t\)\(_t\); \}}')
_CMP112=re.compile(_TEST111.pattern.replace(_VAL111,_V112))
_PLAIN112=re.compile(rf'    (?:{_REG110} = \(uint32_t\)\({_V112}\);|{_REG110} = \({_REG110} & ~0xFFu\) \| \(uint32_t\)\(\(uint8_t\)\({_V112}\)\);|WR8\(g, \d+, \(uint8_t\)\(\(uint8_t\)\({_REG110}\)\)\);)')
def flags112(block):
 lines=block.split('\n')
 out=lines.copy()
 labels={l.strip().split(':')[0]:i for i,l in enumerate(lines) if re.fullmatch(r'\s*L_[a-f0-9]+: ;',l)}
 def neutral(l):
  return (_NEUTRAL111.fullmatch(l) or _PUSH110.fullmatch(l) or _POP110.fullmatch(l) or _PLAIN112.fullmatch(l))
 def dead(k):
  while k<len(lines):
   l=lines[k]
   if _CMP112.fullmatch(l):return True
   m=_OP112.fullmatch(l)
   if m and m[2]:return True
   # Multiply and plain shifts partly modify flags without consuming
   # any of them. Require a full replacement further along the path.
   if not (m or _MUL112.fullmatch(l) or neutral(l) or l.strip().split(':')[0] in labels):return False
   k+=1
  return False
 for i,l in enumerate(lines):
  m=_OP112.fullmatch(l)
  if m and dead(i+1):
   op={'add':'+','sub':'-','logic':{'0':'&','1':'|','2':'^'}.get(m[4]),
       'shl':'<<','shr':'>>'}[m[2] or m[5]]
   out[i]=f'    {m[1]} {op}= '+(m[3] or f'({m[6]} & 31u)')+';'
   continue
  m=_MUL112.fullmatch(l)
  if m and dead(i+1):
   out[i]=f'    {m[1]} *= {m[2]};'
   continue
  m=_CMP112.fullmatch(l)
  if not m:continue
  j=i+1
  while j<len(lines) and neutral(lines[j]):j+=1
  if j>=len(lines):continue
  jump=_JUMP111.fullmatch(lines[j])
  if not jump:continue
  cc,to=jump.groups()
  if labels.get(to,-1)<=j:continue
  branch=dead(labels[to]+1)
  fall=dead(j+1)
  if not (branch or fall):continue
  if m[1]=='test' and cc not in ('e','ne'):continue
  typ=('int' if cc in ('g','ge','l','le') else 'uint')+str(int(m[4])*8)+'_t'
  cmp={'e':'==','ne':'!=','g':'>','ge':'>=','l':'<','le':'<=','a':'>','ae':'>=','b':'<','be':'<='}[cc]
  left,right=f'({typ})(a112)',f'({typ})(b112)'
  if m[1]=='test':left,right=f'({left} & {right})','0'
  restore=f'op_{m[1]}_sz(g,a112,b112,{m[4]});'
  out[i]=f'    {{ const uint32_t a112={m[2]}, b112={m[3]};'
  out[j]=f'      if({left}{cmp}{right}){{{"" if branch else restore}goto {to};}}{"" if fall else restore} }}'
 return '\n'.join(out)

def matrix111(block):
 # Exact identity matrix on a cel with no external transform. The lifted
 # stack uses 12 zero and 4 unit stores. Preserve x87 push/pop including
 # the stale slot and leave every original access for unusual layouts.
 a=block.index('    wr_f32(g, 160 + g->r[4], (float)ST(0));')
 b=block.index('    x87_pop(g);',a)
 text=block[a:b]
 stores=[f'    wr_f32(g, {x} + g->r[4], (float)ST(0));' for x in (160,156,152,148,140,136,132,128,120,116,112,108,164,144,124,104)]
 stores.insert(12,'    x87_push(g, 1.0L);')
 assert text=='\n'.join(stores)+'\n'
 assert block[:a].endswith('    x87_push(g, 0.0L);\n    op_cmp_sz(g, g->r[6], g->r[2], 4);\n    if (cc_ne(g)) goto L_00406bd4;\n')
 return block[:a]+'''    if (__builtin_expect(g->r[4]<0x04000000u && g->r[4]+164u<end86,1)) {
        static const float identity111[16]={[0]=1,[5]=1,[10]=1,[15]=1};
        __builtin_memcpy(low86+g->r[4]+104u,identity111,64);
        x87_push(g,1.0L);
    } else {
'''+text+'    }\n'+block[b:]

def primary54(source,build,hud=False):
 source=Path(source)
 assert source.name==('funcs_2.c' if hud else 'funcs_4.c')
 out=Path(build)/'primary54'/('battle58.c' if hud else 'primary54.c')
 main_text=source.read_text('utf-8-sig')
 from tools import sites100,fast101
 blocks=[main_text[:main_text.index('void f_')],sites100.declarations()]
 if not hud:blocks.append(fast101.HEADER)
 blocks.append(r'''
/* Fast path for valid guest RAM. Use the shared accessors on high
 * memory, invalid pointers and watched writes. Avoid unaligned casts. */
static __attribute__((noinline,cold)) uint32_t read_checked78(X86Guest *g,uint32_t va){
    return RD32(g,va);
}
static __attribute__((noinline,cold)) void write_checked78(X86Guest *g,uint32_t va,uint32_t x){
    WR32(g,va,x);
}
static inline __attribute__((always_inline)) uint32_t read_ram78(X86Guest *g,uint32_t va,uint8_t *base,unsigned end){
    uint32_t x;
    if(__builtin_expect(va<end,1)){
        __builtin_memcpy(&x,base+va,4);
        return x;
    }
    return read_checked78(g,va);
}
static inline __attribute__((always_inline)) void write_ram78(X86Guest *g,uint32_t va,uint32_t x,uint8_t *base,unsigned end){
    if(__builtin_expect(va<end && va!=0x03d00200u,1)){
        __builtin_memcpy(base+va,&x,4);
        return;
    }
    write_checked78(g,va,x);
}
/* The Vita primary allocation starts at guest address 0 and remains
 * mapped for the lifetime of this guest. Snapshot its exclusive bound
 * for 4-byte operations once per callback. Do not cache guest data or a
 * high-memory pointer. Unusual layouts, invalid spans and the watched
 * vtable write still use the unmodified shared accessors. */
static __attribute__((noinline,cold)) float slow_float89(X86Guest *g, uint32_t a) {
    return rd_f32(g,a);
}
static __attribute__((noinline,cold)) void slow_store89(X86Guest *g, uint32_t a, float x) {
    wr_f32(g,a,x);
}
static inline __attribute__((always_inline)) float read_float89(X86Guest *g,uint32_t a,const uint8_t *ram,unsigned end){
    if(__builtin_expect(a<end,1)){
        float x;
        __builtin_memcpy(&x,ram+a,4);
        return x;
    }
    return slow_float89(g,a);
}
static inline __attribute__((always_inline)) void store_float89(X86Guest *g,uint32_t a,float x,uint8_t *ram,unsigned end){
    if(__builtin_expect(a<end,1))__builtin_memcpy(ram+a,&x,4);
    else slow_store89(g,a,x);
}
static inline __attribute__((always_inline)) uint8_t *raw89(X86Guest *g,uint32_t a,uint8_t *ram,unsigned end){
    if(__builtin_expect(a<end,1))return ram+a;
    return X86PTR2(g,a);
}
#define X86PTR2(g,a) raw89((g),(a),low86,end86)
#define rd_f32(g,a) read_float89((g),(a),low86,end86)
#define wr_f32(g,a,x) store_float89((g),(a),(x),low86,end86)
#define RD32(g,a) read_ram78((g),(a),low86,end86)
#define WR32(g,a,x) write_ram78((g),(a),(x),low86,end86)
static inline int nonfinite90(const uint8_t *p){
    unsigned bad=0;
    #pragma GCC unroll 4
    for(unsigned i=12;i<64;i+=16){
        uint32_t bits;
        __builtin_memcpy(&bits,p+i,4);
        bad|=(bits&0x7f800000u)==0x7f800000u;
    }
    return bad;
}
static inline float load90(const void *p){float x;__builtin_memcpy(&x,p,4);return x;}
static inline void save90(void *p,float x){__builtin_memcpy(p,&x,4);}
''')
 if not hud:
  sprites=(source.parent/'funcs_0.c').read_text('utf-8-sig')
 for pc in (HOT58+FIGHT64 if hud else SPRITE78+HOT54+QUEUE64+DRAW80):
  if pc==0x426100:text=(source.parent/'funcs_1.c').read_text('utf-8-sig')
  elif pc==0x4f4a26:text=(source.parent/'funcs_6.c').read_text('utf-8-sig')
  else:text=sprites if pc in SPRITE78 or pc==0x406ae0 else main_text
  name=f'void f_{pc:08X}_enter(X86Guest *g, uint32_t _at)'
  assert text.count(name)==1,name
  start=text.index(name);end=text.index('\n}',start)
  block=text[start:end]
  if pc==0x46d510:
   # Only the primary scan can coalesce calls. Leave direct gate calls
   # and all alternate entry points in the unmodified lifted functions.
   if sha256(block.encode()).hexdigest()!='cf82f917136385217b4c10a992309e448fef3fe630d4473e871ee0ad0c65f196':
    raise ValueError('Review command scan and stack in 0046D510')
   block=block.replace('L_0046d530: ;',"""L_0046d530: ;
    { /* EAX holds the vector on entry, ECX after 0046D58B.
         Avoid a call for direct tables or a live entry, including high
         RAM. This is only a hint. The helper revalidates the entire run. */
      extern void mb_command_gaps104(X86Guest *);
      uint32_t i104=g->r[3],v104=i104 ? g->r[1] : g->r[0];
      const uint8_t *vec104=X86PTR(g,v104,8);
      if(vec104){
          uint32_t indirect104,p104,entry104;
          __builtin_memcpy(&indirect104,vec104,4);
          if(indirect104){
              __builtin_memcpy(&p104,vec104+4,4);
              const uint8_t *row104=X86PTR(g,p104+4u*i104,4);
              if(row104){
                  __builtin_memcpy(&entry104,row104,4);
                  if(!entry104)mb_command_gaps104(g);
              }
          }
      }
    }""")
  if pc==0x403a70:
   # PGTX: keep the PC destination handle and its normal replacement/cleanup.
   if sha256(block.encode()).hexdigest()!='b89410aadc11af10eb13bfaf2d355cb5bbe401317162a9f7d4a39adec195ed69':
    raise ValueError('Review PGTX frame and ownership in 00403A70')
   block=block.replace('L_00403b46: ;',"""L_00403b46: ;
    { extern int mb_pat_upload102(X86Guest *);
      if(mb_pat_upload102(g))goto L_00403c75; }""")
  if not text[end+2:].lstrip().startswith(f'void f_{pc:08X}('):
   raise ValueError(name+' primary wrapper missing')
  if pc not in (0x415580,0x415ef0):
   top=block.index('    {\n        static const struct { uint32_t a; void *p; } _t[] = {')
   tail=f'if (_at != 0x{pc:08X}u) return;\n    }}'
   stop=block.index(tail,top)
   rows=re.findall(r'\{ 0x([0-9A-Fa-f]{8})u, &&L_\1 \},',block[top:stop])
   if not rows or len(rows)!=block[top:stop].count('&&') or any(int(r,16)==pc for r in rows):
    raise ValueError(name+' unexpected alternate-entry table')
   assert 'if (_t[_i].a == _at) { goto *_t[_i].p; }' in block[top:stop]
   block=(block[:top]+block[stop+len(tail):])
  block=block.replace(name,f'void __wrap_f_{pc:08X}(X86Guest *g)')
  body=block.index('{')+1
  block=block[:body]+"""
    uint8_t *const low86=g->mem;
    const unsigned end86=(low86 && !g->mem_base && g->mem_size>=4u)?g->mem_size-3u:0u;
"""+block[body:]
  if pc==0x415580:
   assert block.count('if (_at==0x00415580u) {')==1
   block=block.replace('if (_at==0x00415580u) {','{')
  if pc==0x4b8df0:
   # In every pass a track has eight event slots. Only -1 is empty.
   # Skip consecutive empty slots on the current frame. Keep the last
   # iteration, including its ECX/EDX/ESI and flag writes. An active event
   # may switch frames via 4B6D10, so never carry a mask across callbacks.
   a=block.index('L_004b8e65: ;')
   b=block.index('L_004b8f5f: ;',a)
   if sha256(block[a:b].encode()).hexdigest()!='5d9af0dcfbcef8fcb7a1b1a6701e010f8d636722558b038b2d58c9c717027dfd':
    raise ValueError('Review stage event slots in 004B8DF0 before optimizing')
   at=a+len('L_004b8e65: ;')
   block=block[:at]+"""
    if(g->r[6]<7u){
        unsigned frame91=RD8(g,g->r[0]+2u);
        const uint8_t *events91=X86PTR(g,g->r[7]+160u+132u*frame91,16u);
        if(events91){
            unsigned slot91=g->r[6];
            while(slot91<7u){
                uint16_t id91;
                __builtin_memcpy(&id91,events91+2u*slot91,2);
                if(id91!=0xffffu)break;
                ++slot91;
            }
            g->r[6]=slot91;
        }
    }
"""+block[at:]
  if pc==0x4b8530:
   from tools.entry58 import fall76
   block=fall76(block.encode()).decode()
  if pc==0x458e80:
   # Entering the primary path is known here. Keep its original fixup.
   assert block.count('if(_at==0x00458e80u){')==1
   block=block.replace('if(_at==0x00458e80u){','{')
  if pc in (0x414e20,0x4c0380):
   # Skip boot-only fprintf/fflush and request-chain sampling on the primary path.
   marker='    { /* EBXPROBE:' if pc==0x414e20 else '    /* Q380_PROBE'
   i=block.index(marker)
   j=block.index('    g_x86_cur = ',i)
   assert block[i:j].count('fprintf(')==1 and 'WR32(' not in block[i:j]
   block=block[:i]+block[j:]
  if pc in (0x4c02b0,0x4c0380):
   # Both submission and Release start on the last sprite in a layer.
   # Its successor can be anywhere. Check that first hop, then scan the
   # contiguous heads. The stock scalar tail verifies non-linear lists.
   before="""        uint32_t p42=g->r[6];
        if(!(p42&3u) && p42<0xffffbff0u){"""
   after="""        uint32_t p42=g->r[6],first75=RD32(g,p42);
        /* Do not probe a 16 KiB range or repeat the linked walk at a
           command, tail or self link. The original TEST and jump table
           handle the current node below with all side effects intact. */
        if(!first75 || first75==p42 || RD8(g,first75+4u) || !RD32(g,first75))
            goto ready86;
        p42=first75;
        if(!(p42&3u) && p42<0xffffbff0u){"""
   assert block.count(before)==1
   block=block.replace(before,after)
   assert block.count('        g->r[6]=p42;')==1
   block=block.replace('        g->r[6]=p42;','ready86: g->r[6]=p42;')
   # Inspect four contiguous, type-0 heads together. The fifth link
   # must be nonzero: never bypass the terminal TEST. On a command,
   # gap or short chain the scalar scan resumes at this group.
   anchor='for(unsigned off43=0;off43<16368u;off43+=16u){'
   assert block.count(anchor)==1
   block=block.replace(anchor,"""unsigned off43=0;
                /* R84. Fast run: prove each pointer and each type. Skip
                   only whole groups, and require the very last pointer
                   to be sequential too. The scalar tail handles split
                   layers, non-linear heads and null terminators. */
                uint32_t link84;
                __builtin_memcpy(&link84,row43,4);
                if(link84==p42+16u){
                    /* R86. A single layer list may contain over 2000
                       records. Verify a larger span in the same segment
                       before falling back to individual pointer probes. */
                    unsigned limit86=16384u;
                    if(p42<0xfffefff0u && X86PTR(g,p42,65536u)==row43)
                        limit86=65536u;
                    const uint8_t *r84=row43+16u;
                    for(;off43+264u<=limit86;off43+=256u,r84+=256u){
                        uint32_t bad84=0;
                        #pragma GCC unroll 16
                        for(unsigned z84=0;z84<16u;z84++){
                            uint32_t next84;
                            __builtin_memcpy(&next84,r84+z84*16,4);
                            bad84|=next84^(p42+32u+16u*z84);
                            bad84|=r84[z84*16+4u];
                        }
                        if(bad84)break;
                        p42+=256u;
                    }
                }
                for(;off43+68u<16384u;off43+=64u){
                    const uint8_t *r78=row43+off43;
                    uint32_t a78,b78,c78,d78,next78;
                    __builtin_memcpy(&a78,r78,4);
                    __builtin_memcpy(&b78,r78+16,4);
                    __builtin_memcpy(&c78,r78+32,4);
                    __builtin_memcpy(&d78,r78+48,4);
                    __builtin_memcpy(&next78,r78+64,4);
                    if(((a78^(p42+16u))|(b78^(p42+32u))|
                       (c78^(p42+48u))|(d78^(p42+64u))|
                       r78[20]|r78[36]|r78[52]|r78[68]) || !next78)break;
                    p42+=64u;
                }
                for(;off43<16368u;off43+=16u){""")
  # The PC scans 2,000 layer records in four callbacks and 4,000 FX
  # slots at 458E80. Presence is a byte, not the rest of the record.
  # Eight-way OR is exact for both predicates (>=1 and >=2). An active
  # group falls back to the stock walk, preserving the first visible
  # item and all its side effects. Never cache these mutable lists.
  if pc in (0x4b88b0,0x4b8cd0,0x4b8df0,0x4b8f80):
   threshold=1 if pc==0x4b88b0 else 2
   scan=f'do slot42+=44u;while(slot42<end42-44u && p42[slot42-first42]<{threshold}u);'
   assert block.count(scan)==1
   block=block.replace(scan,"""while(slot42<=end42-9u*44u){
                    const uint8_t *r85=p42+(slot42-first42);
                    unsigned live85=0;
                    #pragma GCC unroll 8
                    for(unsigned j85=0;j85<8;j85++)live85|=r85[j85*44];
                    if(live85>="""+str(threshold)+"""u)break;
                    slot42+=8u*44u;
                }
                while(slot42<end42-44u && p42[slot42-first42]<"""+str(threshold)+"""u)slot42+=44u;""")
  if pc==0x458e80:
   scan='if(buf43){while(i<3999u && !buf43[96u*i])++i;}'
   assert block.count(scan)==1
   block=block.replace(scan,"""if(buf43){
            while(i<=3999u-8u){
                const uint8_t *r85=buf43+i*96u;
                unsigned live85=0;
                #pragma GCC unroll 8
                for(unsigned j85=0;j85<8;j85++)live85|=r85[j85*96];
                if(live85)break;
                i+=8u;
            }
            while(i<3999u && !buf43[96u*i])++i;
        }""")
  if pc==0x414e20:
   # Keep the 11 bookkeeping bytes in each layer untouched.
   scan='for(unsigned i42=0;i42<n42-1;i42++,p42+=16u){'
   assert block.count(scan)==1
   block=block.replace(scan,"""unsigned i42=0;
                const uint8_t type85=(uint8_t)g->r[2];
                for(;i42+8u<n42;i42+=8u,p42+=128u,v42+=128u){
                    #pragma GCC unroll 8
                    for(unsigned j85=0;j85<8;j85++){
                        uint32_t next85=v42+(j85+1u)*16u;
                        __builtin_memcpy(p42+j85*16,&next85,4);
                        p42[j85*16+4]=type85;
                    }
                }
                for(;i42<n42-1;i42++,p42+=16u){""")
  if pc in (0x4b7d80,0x4b88b0,0x4b8cd0,0x4b8df0):
   from tools.stage100 import update100
   block=update100(block,pc)
  if pc in (0x4b88b0,0x4b8cd0,0x4b8df0,0x4b9540):
   from tools.stage100 import sweep108
   block=sweep108(block,pc)
  assert '_at' not in block
  if hud and pc==0x475F30:
   # 16-bit HUD counter: sign extend, multiply by 24 and divide
   # by eight (toward zero), then offset by the column. All these
   # arithmetic flags are overwritten by CMP before the next branch.
   a=block.index('L_00475f82: ;')+len('L_00475f82: ;')
   b=block.index('    WR16(g, -2 + g->r[1]',a)
   if sha256(block[a:b].encode()).hexdigest()!='d67d24da8ac4cc72702b2c06edaef7dbaff3fdc86fb3379ec6eecf9077fb2b5a':
    raise ValueError('HUD math changed in the lifted source')
   block=block[:a]+"""
    g->r[2]=24u*g->r[7];
    g->r[0]=0x188u + 3u*(uint32_t)(int32_t)(int16_t)RD16(g,g->r[1])-g->r[2];
"""+block[b:]
  if pc==0x415f50:
   blocks.append(block.replace('void __wrap_f_00415F50','static __attribute__((noinline)) void full90')+'\n}\n')
  if pc in LEAVES90: block=vertex90(block,pc)
  if not hud:block=sites100.bind106(fast101.bind(sites100.bind(block,pc),pc),pc)
  if not hud:
   if pc==0x406ae0:block=matrix111(block)
  block=flags112(block)
  block=dead110(block)
  if not hud:block=stack110(block)
  blocks.append(block+'\n}\n')
 out.parent.mkdir(exist_ok=True,parents=True)
 data='\n'.join(blocks).encode('utf8')
 if not out.exists() or out.read_bytes()!=data:out.write_bytes(data)
 return out

def compile_hot54(cc,d,run,hud=False):
 # Only primary dispatch is redirected by GNU ld. The original unit remains
 # available for all interior labels, so no generated C file is edited.
 d=Path(d)
 c=primary54('src/funcs_2.c' if hud else 'src/funcs_4.c',d,hud)
 o=d/('battle58.o' if hud else 'hot54.o')
 stamp=o.with_suffix('.stamp')
 flags=['-O3','-fno-strict-aliasing','-fno-tree-vectorize','-D__vita__','-DMB_VITA=1','-Isrc','-w','-c']
 args=[cc,*flags,c,'-o',o]
 def digest(p):return sha256(p.read_bytes()).hexdigest()
 deps=[c,Path(__file__),*sorted(Path('src').glob('*.h'))]
 key=sha256((str(args)+''.join(map(digest,deps))).encode('utf8')).hexdigest()
 if not (o.is_file() and stamp.is_file() and stamp.read_text()==key+digest(o)):
  print('Compiling isolated draw callbacks',flush=True)
  run(*args)
  stamp.write_text(key+digest(o))
 return o

