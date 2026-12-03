// Function: je_render_005e2d00
// Address:  0x005e2d00 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:14:57.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2d00
/*
 * Notes:
 * Aurora D3D9 renderer helper: scales a 3x3 basis (rows at +0x3C/+0x54/+0x60 in the matrix object at this+0x04) by a uniform factor from the optional scale object at this+0x38 (+0x238) or 1.0f when null. Builds three Vector3 temporaries on a 0x24 stack frame reusing ST(0) for the factor (fld then 9x fmul/fstp), passes them as (row2,row1,row0) pointers to Helper at this+0x6C::SetThree, then calls this::Refresh with no args. __thiscall with zero stack args; no EBP frame (/Oy); x87 float ABI; calls are rel-wildcards. Useful for modders touching renderer scaling: null scale means identity, non-null scales all nine components uniformly.
 */

#include "je_common.h"
struct ScaleObj { uint8_t pad[0x238]; float scale; };
struct MatObj { uint8_t pad0[0x3c]; float c0,c1,c2; uint8_t gap[12]; float b0,b1,b2; float a0,a1,a2; };
struct Helper { void SetThree(const Vector3* p1, const Vector3* p2, const Vector3* p3); };
struct MyObj { uint8_t p0[4]; MatObj* mat; uint8_t p1[0x30]; ScaleObj* sc; uint8_t p2[0x30]; Helper helper; void Refresh(); void Func(); };
void MyObj::Func() {
 MatObj* m = mat;
 float s = sc ? sc->scale : 1.0f;
 Vector3 v0, v1, v2;
 v0.x = s * m->a0; v0.y = s * m->a1; v0.z = s * m->a2;
 v1.x = s * m->b0; v1.y = s * m->b1; v1.z = s * m->b2;
 v2.x = s * m->c0; v2.y = s * m->c1; v2.z = s * m->c2;
 helper.SetThree(&v2, &v1, &v0);
 Refresh();
}
