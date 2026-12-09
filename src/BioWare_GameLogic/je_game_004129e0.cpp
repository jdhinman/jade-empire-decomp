// Function: je_game_004129e0
// Address:  0x004129e0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:59:12.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004129e0
/*
 * Notes:
 * CCameraDirectionHelper::GetRelativeQuadrant (0x004129e0, 195 B) classifies the horizontal (XY-plane) direction from an origin position to a target position relative to a forward vector into four quadrants: front (0), back (1), left (2), or right (3).
 * 
 * Parameters & Layout:
 * - this (CCameraDirectionHelper*): unused implicit __thiscall receiver (callee-cleaned ret 0x10).
 * - pForward (Vec3*): forward direction vector, modified in-place by zeroing z and normalizing via Vec3::Normalize (0x005c0a70).
 * - pOrigin (const Vec3*): reference origin position.
 * - pTarget (const Vec3*): target world position.
 * - bSideOnly (int): when non-zero, suppresses the front/back classifications and forces a binary left/right (2/3) result.
 * 
 * Algorithm & Side Effects:
 * 1. Flattens *pForward onto the XY plane (pForward->z = 0.0f) and normalizes it in place.
 * 2. Computes the flattened direction vector vToTarget = (pTarget->x - pOrigin->x, pTarget->y - pOrigin->y, 0.0f) in a 12-byte stack local and normalizes it via 0x005c0a70.
 * 3. Computes the 3D dot product fDot = vToTarget . (*pForward).
 * 4. If fDot > 0.7 (double literal, ~cos 45 deg) and !bSideOnly, returns 0 (front). If fDot < -0.7 and !bSideOnly, returns 1 (back).
 * 5. Otherwise evaluates the 2D cross product Z component fCrossZ = vToTarget.y * pForward->x - vToTarget.x * pForward->y, returning 3 if fCrossZ < 0.0f else 2.
 * 
 * Codegen Notes:
 * - Passing vectors by pointer keeps pForward in esi throughout and puts vToTarget in a 0x0C-byte frame, avoiding any SymCmp ambiguity on the x87 dot/cross multiplies and matching all 61 instructions byte-for-byte.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;

    void Normalize();
};

class CCameraDirectionHelper {
public:
    int GetRelativeQuadrant(Vec3* pForward, const Vec3* pOrigin, const Vec3* pTarget, int bSideOnly);
};

int CCameraDirectionHelper::GetRelativeQuadrant(Vec3* pForward, const Vec3* pOrigin, const Vec3* pTarget, int bSideOnly) {
    pForward->z = 0.0f;
    pForward->Normalize();

    Vec3 vToTarget;
    vToTarget.x = pTarget->x - pOrigin->x;
    vToTarget.z = 0.0f;
    vToTarget.y = pTarget->y - pOrigin->y;
    vToTarget.Normalize();

    float fDot = vToTarget.x * pForward->x + vToTarget.y * pForward->y + vToTarget.z * pForward->z;
    if (fDot > 0.7 && !bSideOnly) {
        return 0;
    }
    if (fDot < -0.7 && !bSideOnly) {
        return 1;
    }

    float fCrossZ = vToTarget.y * pForward->x - vToTarget.x * pForward->y;
    if (fCrossZ < 0.0f) {
        return 3;
    }
    return 2;
}
