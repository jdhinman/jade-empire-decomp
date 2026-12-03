// Function: je_render_005c0420
// Address:  0x005c0420 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:55:23.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0420
/*
 * Notes:
 * Aurora D3D9 renderer Vector3 component-wise maximum: pOut->x=max(pA->x,pB->x), same for y and z, computed with x87 fld/fcomp/fnstsw ax/test ah,0x41/jne per component (taken means a<=b so b wins, fall-through means a>b so a wins). C++ ordering matters: z then y then x into locals keeps z deepest on the FPU stack (ST2) and x on top (ST0) so the final mov eax,[esp+4] plus fstp [eax]/[eax+4]/[eax+8] stores x,y,z in one go; the x-component alone needs two tails (equal-path fld a.x vs differ-path fld b.x). Signature is a plain caller-cleans free function void VecMax(Vec3* pOut, const Vec3* pA, const Vec3* pB) which is why ECX/EDX are reloaded from [esp+8]/[esp+0xc] and the function ends with bare ret. Six callers in game logic and renderer (bounding-box union, extents expand, min/max corners). Safe for modders: inputs may alias each other but pOut must not alias pA/pB mid-computation since stores are deferred; NaN/unordered takes the b-branch per x87 C-flag behavior.
 */

#include "je_common.h"
void sub_005c0420(Vector3* out, Vector3* a, Vector3* b) {
    float rz = a->z > b->z ? a->z : b->z;
    float ry = a->y > b->y ? a->y : b->y;
    float rx = a->x > b->x ? a->x : b->x;
    out->x = rx;
    out->y = ry;
    out->z = rz;
}
