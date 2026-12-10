// Function: je_render_005f3c70
// Address:  0x005f3c70 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:22:17.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3c70
/*
 * Notes:
 * CAnimationTrack::EvalCombinedPosition evaluates a 3D animated vector output (`CFloatVec3`, returned via hidden sret pointer, `ret 0xc`) from an animation/motion track (`this` in `esi`, with a 3D base offset `m_vBaseOffset` stored at offset +0x18).
 * 
 * The function first calls `EvalVelocity(fTime)` (0x005f3860) into a 12-byte local `vVel`. It then checks whether all six components of `m_vBaseOffset` and `vVel` are exactly `0.0f` (`m_vBaseOffset.IsZero() && vVel.IsZero()`), using six consecutive x87 `fucompp` / `test ah, 0x44; jp` comparisons against the floating-point zero constant (0x006e1848). When both vectors are identically zero, it short-circuits and copies `m_vBaseOffset` directly into the caller's return buffer without computing the secondary displacement term.
 * 
 * Otherwise, it calls `EvalDisplacement(fTime, fScale, 0)` (0x005f3520) into a second 12-byte local `vDisp`, accumulates `vVel` into `vDisp` in place (`vDisp += vVel`), and returns `vDisp`. Under MSVC 7.1 `/O2`, the in-place `operator+=` followed by returning `vDisp` keeps the stack frame to exactly 0x18 bytes (two 12-byte `CFloatVec3` locals, zero extra temporaries), interleaves the three `fadd`/`fstp` stores to `vDisp` with `pop edi`, `pop esi`, and the 3-dword copy to the sret pointer, and reproduces all 87 instructions identically.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    bool IsZero() const {
        return x == 0.0f && y == 0.0f && z == 0.0f;
    }

    CFloatVec3& operator+=(const CFloatVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

class CAnimationTrack {
public:
    uint8_t m_pad00[0x18];
    CFloatVec3 m_vBaseOffset;

    CFloatVec3 EvalVelocity(float fTime);
    CFloatVec3 EvalDisplacement(float fTime, float fScale, int32_t bFlag);
    CFloatVec3 EvalCombinedPosition(float fTime, float fScale);
};

CFloatVec3 CAnimationTrack::EvalCombinedPosition(float fTime, float fScale) {
    CFloatVec3 vVel = EvalVelocity(fTime);
    if (m_vBaseOffset.IsZero() && vVel.IsZero()) {
        return m_vBaseOffset;
    }

    CFloatVec3 vDisp = EvalDisplacement(fTime, fScale, 0);
    vDisp += vVel;
    return vDisp;
}
