// Function: je_render_005e2120
// Address:  0x005e2120 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:44:28.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2120
/*
 * Notes:
 * CCapsuleSegment::ComputeExpandedBounds computes an axis-aligned bounding box (`vMinOut`, `vMaxOut`) enclosing a 3D line segment or swept capsule defined by start point `m_vStart` (offset `+0x44`) and end point `m_vEnd` (offset `+0x6c`), expanded symmetrically along all three axes by `fPadding` (`ret 0xc`).
 * 
 * For each coordinate axis (`x`, `y`, `z`), the function tests `m_vStart.axis <= m_vEnd.axis` (`fcomp; fnstsw ax; test ah, 0x41; jp`):
 * - When `m_vStart.axis <= m_vEnd.axis`, it stores `vMinOut.axis = m_vStart.axis - fPadding` and `vMaxOut.axis = fPadding + m_vEnd.axis`.
 * - Otherwise, it stores `vMinOut.axis = m_vEnd.axis - fPadding` and `vMaxOut.axis = fPadding + m_vStart.axis`.
 * 
 * This routine has no heap allocations, no external calls, and no side effects beyond writing the six output floats to `vMinOut` and `vMaxOut`. Under MSVC 7.1 `/O2`, writing `fPadding + m_vEnd.axis` puts `fPadding` into the `fld` operand and `m_vEnd.axis` into the `fadd` memory operand, shares the `fstp` store for `x` and `y` across the `if`/`else` merge, and tail-duplicates the `z` store with `pop esi; ret 0xc`, matching all 58 instructions byte-for-byte.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

class CCapsuleSegment {
public:
    uint8_t m_pad00[0x44];
    CFloatVec3 m_vStart;
    uint8_t m_pad50[0x1C];
    CFloatVec3 m_vEnd;

    void ComputeExpandedBounds(CFloatVec3& vMinOut, CFloatVec3& vMaxOut, float fPadding);
};

void CCapsuleSegment::ComputeExpandedBounds(CFloatVec3& vMinOut, CFloatVec3& vMaxOut, float fPadding) {
    if (m_vStart.x <= m_vEnd.x) {
        vMinOut.x = m_vStart.x - fPadding;
        vMaxOut.x = fPadding + m_vEnd.x;
    } else {
        vMinOut.x = m_vEnd.x - fPadding;
        vMaxOut.x = fPadding + m_vStart.x;
    }

    if (m_vStart.y <= m_vEnd.y) {
        vMinOut.y = m_vStart.y - fPadding;
        vMaxOut.y = fPadding + m_vEnd.y;
    } else {
        vMinOut.y = m_vEnd.y - fPadding;
        vMaxOut.y = fPadding + m_vStart.y;
    }

    if (m_vStart.z <= m_vEnd.z) {
        vMinOut.z = m_vStart.z - fPadding;
        vMaxOut.z = fPadding + m_vEnd.z;
    } else {
        vMinOut.z = m_vEnd.z - fPadding;
        vMaxOut.z = fPadding + m_vStart.z;
    }
}
