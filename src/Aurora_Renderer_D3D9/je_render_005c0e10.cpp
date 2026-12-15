// Function: je_render_005c0e10
// Address:  0x005c0e10 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:50:02.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0e10
/*
 * Notes:
 * ComputePlaneZ (55 bytes, __cdecl, 3 stack parameters, plain ret, returns float in x87 ST(0)) solves the plane equation `Ax + By + Cz + D = 0` for the Z coordinate at a given `(x, y)` point in the Aurora D3D9 renderer / walkmesh math subsystem.
 * 
 * Parameters and struct layout:
 * - `pNormal` ([esp+0x4]): `const Vector3*` holding plane normal `(A, B, C)` at offsets `+0x00`, `+0x04`, `+0x08`.
 * - `fPlaneD` ([esp+0x8]): 32-bit `float` plane distance constant `D`.
 * - `pPoint` ([esp+0xC]): `const Vector3*` (or `Vector2*`) providing query `(x, y)` at offsets `+0x00` and `+0x04`.
 * 
 * Algorithm and side effects:
 * 1. Guards against vertical planes (`pNormal->z == 0.0f`), returning `0.0f` to avoid division by zero.
 * 2. Otherwise evaluates `-((pNormal->x * pPoint->x + pNormal->y * pPoint->y + fPlaneD) / pNormal->z)` and returns the resulting Z height on the x87 stack.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only leaf math helper with no side effects, no local frame, and no callee-saved spills.
 * - Assumes `pNormal` (and `pPoint` when `pNormal->z != 0.0f`) are non-null.
 * - Under MSVC 7.1 `/O2 /G7`, `0.0f` is loaded from read-only data (`fld DWORD PTR ds:<addr>`), equality uses `fucompp; fnstsw ax; test ah, 0x44; jp`, and the outer negation emits a trailing `fchs` right after `fdiv DWORD PTR [ecx+0x8]`.
 */

#include "je_common.h"

float ComputePlaneZ(const Vector3* pNormal, float fPlaneD, const Vector3* pPoint) {
    if (pNormal->z == 0.0f) {
        return 0.0f;
    }
    return -((pNormal->x * pPoint->x + pNormal->y * pPoint->y + fPlaneD) / pNormal->z);
}
