// Function: je_render_005f3c10
// Address:  0x005f3c10 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:52:17.619Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3c10
/*
 * Notes:
 * Aurora_Renderer_D3D9 growable array push (sub_005f3c10, 89B, frameless __thiscall, 1 stack arg ret 0x4, no EBP, no CRT, callee je_render_005f3330 as Grow). Layout: data at +0, size at +4, capacity at +8. If size != capacity skip growth; else newcap = capacity ? capacity*2 : 8 (add eax,eax doubling, 8 for empty), Grow(newcap) reallocates. Then room = data + size*24 via lea size*3 then lea base+room*8 (24 = 3*8), copy 24 bytes (six dwords at +0/+4/+8/+0xC/+0x10/+0x14) from const-ref argument at [esp+8], then size++. Element is 24 bytes - six int32s, likely a renderer vertex/chunk descriptor, material slot, or matrix row triple. Called by je_render_005f3d90. Growth policy 8 then doubling is classic BioWare Aurora container. Reimplementation as Vec24::Push with Item24 {int x6} and Grow(int) reproduces MSVC2003 /O2 /Oy codegen bit-exact, including shared push and add-mem increment.
 */

#include "je_common.h"
struct Elem24 { int a,b,c,d,e,f; };
struct Vec24 {
  Elem24* m_base;
  int m_count;
  int m_cap;
  void Grow(int newCap);
  void PushBack(const Elem24* src);
};
void Vec24::PushBack(const Elem24* src) {
  int cap = m_cap;
  if (m_count == cap) {
    int nc = cap ? cap * 2 : 8;
    Grow(nc);
  }
  Elem24* dst = m_base + m_count;
  *dst = *src;
  m_count++;
}
