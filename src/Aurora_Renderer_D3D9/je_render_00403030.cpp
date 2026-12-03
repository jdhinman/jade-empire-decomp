// Function: je_render_00403030
// Address:  0x00403030 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T14:55:47.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403030
/*
 * Notes:
 * Aurora renderer indexed-element getter (BioWare_GameLogic/Aurora_Renderer_D3D9, VA 0x00403030, 90B, __thiscall, 1 stack arg, ret 0x4). Role: fetch element m_array[m_index] after range validation and invoke its 4th virtual method with a 12-byte out struct (3 floats, Vector3-like), returning that method's int result via tail jmp [edx+0xC]. Layout: +0 Elem* array, +4 count, +8 signed index; Elem is 196 bytes (0xC4) with vtable at +0. Behavior: if index<0 or index>=count, zero the out struct via a stack tmp (three float 0.0f stores then struct copy) and return 0; else tail-call array[index].f3(out). Invariants: index is signed, count is upper bound, element stride exactly 196, vtable offset 0xC. Edge cases: negative index and index==count both take the zero path; empty array (count 0) always zeroes. Callers: single caller je_crt_0040fac0. Compiler quirk (MSVC 2003 /O2 /Oy): float-zero tmp defeats immediate forwarding that int temporaries suffered, reproducing the sub esp,0xC frame with imm stores and reloads; success path uses no stack slots and frees the frame before the tail call.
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
