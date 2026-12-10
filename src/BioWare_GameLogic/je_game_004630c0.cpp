// Function: je_game_004630c0
// Address:  0x004630c0 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:45:09.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004630c0
/*
 * Notes:
 * Role & Subsystem:
 * `operator/(const CBoundingBox&, float)` (VA 0x004630c0, 254 bytes, BioWare_GameLogic.cpp) scales a 3D bounding box (or dual-vector pair `m_vMin`, `m_vMax`) by dividing both constituent `CVector3` members by a floating-point divisor, returning a zeroed `CBoundingBox` when the divisor is `0.0f`.
 * 
 * Parameters & Key Struct Layouts:
 * - Hidden sret pointer (`CBoundingBox*`, `[esp+0x28]` after `sub esp, 0x24`): destination 24-byte `CBoundingBox` returned in `eax`.
 * - `box` (`const CBoundingBox&`): 24-byte struct containing `CVector3 m_vMin` at `+0x00..+0x0b` and `CVector3 m_vMax` at `+0x0c..+0x17`.
 * - `fScalar` (`float`): divisor tested against `0.0f` (`0x006e1848`) via x87 `fucompp; fnstsw ax; test ah, 0x44; jnp`.
 * - `CVector3` (12 bytes: `float x, y, z`): default constructor zero-initializes all three components; `operator/(const CVector3&, float)` (`0x004185c0`) is a `__cdecl` 12-byte sret vector division helper.
 * - `CBoundingBox(CVector3 vMin, CVector3 vMax)`: takes both vectors by value and assigns `m_vMin = vMin; m_vMax = vMax;` inside the constructor body.
 * 
 * Algorithm & Side Effects:
 * Compares `fScalar != 0.0f`. When nonzero, evaluates `box.m_vMax / fScalar` and `box.m_vMin / fScalar` (right-to-left C++ argument evaluation) and returns `CBoundingBox(box.m_vMin / fScalar, box.m_vMax / fScalar)`. When `fScalar == 0.0f`, returns `CBoundingBox(CVector3(0.0f, 0.0f, 0.0f), CVector3(0.0f, 0.0f, 0.0f))` to avoid division by zero. Pure value computation with no global side effects.
 * 
 * Edge Cases & Codegen Details:
 * Passing `CVector3` by value to `CBoundingBox`'s constructor — combined with assigning `m_vMin`/`m_vMax` in the constructor body after `CVector3`'s default constructor zero-initializes them — reproduces every nuance of the original MSVC 7.1 codegen: the `0x24`-byte frame (two 12-byte sret temporaries plus spill), eager extraction of `vMax`'s components into `ebx`/`ebp`/`[esp+0x3c]` before the second `operator/` call, coalesced `add esp, 0x18`, and the double zero-initialization in both branches.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

extern CVector3 operator/(const CVector3& v, float fScalar);

struct CBoundingBox {
    CVector3 m_vMin;
    CVector3 m_vMax;

    CBoundingBox(CVector3 vMin, CVector3 vMax) {
        m_vMin = vMin;
        m_vMax = vMax;
    }
};

CBoundingBox operator/(const CBoundingBox& box, float fScalar) {
    if (fScalar != 0.0f) {
        return CBoundingBox(box.m_vMin / fScalar, box.m_vMax / fScalar);
    }
    return CBoundingBox(CVector3(0.0f, 0.0f, 0.0f), CVector3(0.0f, 0.0f, 0.0f));
}
