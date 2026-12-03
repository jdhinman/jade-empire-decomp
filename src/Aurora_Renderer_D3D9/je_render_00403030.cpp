// Function: je_render_00403030
// Address:  0x00403030 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:55:47.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403030
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp bounds-checked dispatcher: Holder {Elem* items @0, int count @4, int index @8} holds an array of 196B polymorphic render elements (vtable @0 + 192B payload). Holder::Get(Vector3* out) is __thiscall (this in ECX, out on stack, callee cleans 4) and validates index: on 0<=i<count it tail-calls Elem::v3(out), the 4th virtual at +0xC, with this=Elem* (&items[i] = base+i*196 via lea edx,[eax+eax*2]/shl 4/add/*4) forwarding the same out stack slot (add esp,0xC then jmp, no new frame, callee returns result). Otherwise it builds a local Vector3 zero={0,0,0} at [esp,esp+4,esp+8] and struct-copies it through stack-temp loads into *out, then returns 0 in EAX (xor eax,eax). Edge cases: negative index caught by test/jl, i>=count by signed cmp/jge; success path returns virtual result, fail path guarantees *out={0,0,0}. Modding use: index selects D3D9 render chunk/material entry; zero fallback keeps stale or culled slots safe. MSVC2003 /O2 codegen notes: dual signed branches (unsigned jae fails), shared 12B frame for both paths, out allocated to ECX on fail because original this is dead after the bounds check, temps in EDX/EAX.
 */

#include "je_common.h"
struct Out3 { float x; float y; float z; Out3(float a, float b, float c) { x = a; y = b; z = c; } };
struct Elem {
  virtual int f0();
  virtual int f1();
  virtual int f2();
  virtual int f3(Out3* out);
  char pad[192];
};
struct Container {
  Elem* m_array;
  int m_count;
  int m_index;
  int Get(Out3* out);
};
int Container::Get(Out3* out) {
  int idx = m_index;
  if (idx < 0 || idx >= m_count) {
    Out3 tmp(0.0f, 0.0f, 0.0f);
    *out = tmp;
    return 0;
  }
  return m_array[idx].f3(out);
}
