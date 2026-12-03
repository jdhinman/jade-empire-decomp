// Function: je_game_0045c190
// Address:  0x0045c190 (521 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:45:16.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045c190
/*
 * Notes:
 * Purpose: Quantizes the relative planar angle between two 3D vectors into 8 cardinal/diagonal octant directions (45-degree sectors) and returns both the snapped angle in degrees (*pOutAngle) and an 8-way direction index (*pOutDir), typically used for directional combat/animation selection.
 * 
 * Struct Offsets & Callees:
 * - BioVec3 inherits Vector3 (12 bytes: x, y, z) and invokes je_render_005c0a70 (__thiscall Normalize) on both by-value vector parameters at [esp+0x8] and [esp+0x14].
 * - je_render_005c3a90 (__cdecl) computes the unsigned angle in radians between &v1 and &v2; multiplying by 57.29578f converts to degrees.
 * - je_render_005c0c40 (__cdecl) evaluates the orientation sign between &v1 and &v2; when > 0.0f, the angle is reflected via 360.0f - angle into [0, 360).
 * - Global engine pointer g_pEngineGlobals stores the assertion/logging subsystem pointer at offset +0x8 (m_pAssert), calling je_res_006531f0(__thiscall) with line number 0x21d (541) and two string pointers in the unreachable/NaN fallback branch.
 * 
 * Octant Mapping:
 * - 0 (0 deg): [337.5, 360) or [0, 22.5)
 * - 2 (270 deg): [247.5, 292.5)
 * - 1 (180 deg): [157.5, 202.5)
 * - 3 (90 deg): [67.5, 112.5)
 * - 5 (45 deg): [22.5, 67.5)
 * - 4 (315 deg): [292.5, 337.5)
 * - 7 (135 deg): [112.5, 157.5)
 * - 6 (225 deg): [202.5, 247.5)
 * 
 * ABI & Codegen Rationale:
 * - Non-static __thiscall member function with ret 0x20 (two 12-byte vectors + float* pOutAngle at [esp+0x20] + int* pOutDir at [esp+0x24]); this in ECX is unused, while push ecx / pop ecx allocates the 4-byte local angle slot at [esp].
 * - Adjacent __cdecl helper calls have their stack cleanups merged into a single add esp, 0x10.
 * - Both the first octant branch and the assertion fallback assign dir = 0 and snapped = 0.0f, causing MSVC 2003 to tail-merge them at the fld/xor block.
 * - The snapped float stays on x87 ST(0) across the null pointer checks: non-null pOutAngle stores and pops via fstp [eax], while null pOutAngle discards ST(0) via fstp st(0).
 * 
 * Edge Cases:
 * - Either pOutAngle or pOutDir (or both) may be NULL; both writes are independently null-checked.
 * - NaN or out-of-range angles fail all ordered x87 range comparisons (test ah, 0x1 / test ah, 0x5), trigger the assertion at line 541, and safely default to dir = 0 and angle = 0.0f.
 */

#include "je_common.h"

struct BioVec3 : public Vector3 {
    void Normalize();
};

extern "C" float __cdecl CalcAngleRad(const BioVec3* a, const BioVec3* b);
extern "C" float __cdecl CalcCrossZ(const BioVec3* a, const BioVec3* b);

struct BioAssertHandler {
    void Report(int line, const char* file, const char* expr);
};

struct BioEngineGlobals {
    uint32_t m_pad0;
    uint32_t m_pad4;
    BioAssertHandler* m_pAssert;
};

extern BioEngineGlobals* g_pEngineGlobals;

class BioCombatHelper {
public:
    void sub_0045c190(BioVec3 v1, BioVec3 v2, float* pOutAngle, int* pOutDir);
};

void BioCombatHelper::sub_0045c190(BioVec3 v1, BioVec3 v2, float* pOutAngle, int* pOutDir) {
    v1.Normalize();
    v2.Normalize();
    float angle = CalcAngleRad(&v1, &v2) * 57.29578f;
    if (CalcCrossZ(&v1, &v2) > 0.0f) {
        angle = 360.0f - angle;
    }
    int dir;
    float snapped;
    if (angle >= 337.5f || angle < 22.5f) {
        dir = 0;
        snapped = 0.0f;
    } else if (angle >= 247.5f && angle < 292.5f) {
        dir = 2;
        snapped = 270.0f;
    } else if (angle >= 157.5f && angle < 202.5f) {
        dir = 1;
        snapped = 180.0f;
    } else if (angle >= 67.5f && angle < 112.5f) {
        dir = 3;
        snapped = 90.0f;
    } else if (angle >= 22.5f && angle < 67.5f) {
        dir = 5;
        snapped = 45.0f;
    } else if (angle >= 292.5f && angle < 337.5f) {
        dir = 4;
        snapped = 315.0f;
    } else if (angle >= 112.5f && angle < 157.5f) {
        dir = 7;
        snapped = 135.0f;
    } else if (angle >= 202.5f && angle < 247.5f) {
        dir = 6;
        snapped = 225.0f;
    } else {
        g_pEngineGlobals->m_pAssert->Report(0x21d, "BioWare_GameLogic.cpp", "Invalid angle");
        dir = 0;
        snapped = 0.0f;
    }
    if (pOutDir) {
        *pOutDir = dir;
    }
    if (pOutAngle) {
        *pOutAngle = snapped;
    }
}
