// Function: je_ui_0051f6c0
// Address:  0x0051f6c0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:27:28.763Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051f6c0
/*
 * Notes:
 * UI menu widget initializer in UI_GUI_Menus.cpp (94B, __thiscall, 3 stack args). Purpose: installs a 16-byte descriptor (likely rect/style record: 4x int32) from caller buffer into this+4, then propagates it to two child panels at +0xA4 and +0x168 together with two integer params (layout index / visibility mode), then notifies the derived class through virtual slot V1(&desc), and finally marks state at +0x38 as (flags & ~0x38) | 0x4 (clears bits 3-5, sets bit 2 = initialized/visible). Inputs: ECX=this (vtable at [0]), src valid 16B readable, a2/a3 small ints. Output: none (ret 0xC). Invariants: this+4 16B writable, sub-objects at +0xA4/+0x168 constructed, vtable slot +4 valid. Edge cases: NULL src faults on first dword load; overlapping src/dst not expected (plain dword copy, no memmove). Modding: to skin/re-layout menus, patch the 16B descriptor layout or the two int params; the flag at +0x38 bit2 gates drawing, bits 3-5 select mode — forcing them changes panel visibility without touching children.
 */

struct D16 { int a; int b; int c; int d; };
struct SA { void M(D16* p, int v); };
struct SB { void M(D16* p, int v); };
class W1 {
public:
virtual void V0();
virtual void V1(D16* p);
D16 m_d;
char _p1[36];
int m_f;
char _p2[104];
char _rest[256];
void Foo(D16* src, int a2, int a3);
};
void W1::Foo(D16* src, int a2, int a3) {
m_d = *src;
((SA*)((char*)this + 0xA4))->M(&m_d, a2);
((SB*)((char*)this + 0x168))->M(&m_d, a3);
V1(&m_d);
m_f = (m_f & ~0x38) | 4;
}
