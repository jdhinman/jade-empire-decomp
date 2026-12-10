// Function: je_render_005e0540
// Address:  0x005e0540 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:28:04.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0540
/*
 * Notes:
 * CAurCameraFrustum::ClipSegmentToFrustum (VA 0x005e0540, 393 bytes, Aurora_Renderer_D3D9.cpp) intersects a 3D line segment against the four side planes of the camera's 6-plane view frustum to find the nearest in-frustum hit point along the view depth axis.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CAurCameraFrustum` (`m_vCameraPos` at +0x7C, `m_fMaxClipDist` at +0x2B0, `m_pPlanes` pointer to six 16-byte `CFrustumPlane` structs `{normal, d}` at +0x2C8).
 * - `pStart`, `pEnd` (stack +0x04/+0x08): Segment endpoints passed to `IntersectSegmentPlane` (0x5c0d00).
 * - `pOutHitPos` (stack +0x0C): Optional output pointer receiving camera-relative hit offset (`vHitPos - m_vCameraPos`).
 * - `pbHit` (stack +0x10): Optional output flag initialized to `0` and set to `1` on a valid closer hit.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `fBestDist = m_fMaxClipDist`, zero-initializes `vHitPos`/`vZero`, and clears `*pbHit = 0` if non-null.
 * 2. For side planes `i = 2..5`, intersects the segment with plane `i` via `IntersectSegmentPlane` (0x5c0d00) and skips zero-vector results via `Vec3Equal` (0x5c2930).
 * 3. Verifies `vHitPos` lies inside all other frustum planes `j != i` (`vHitPos.Dot(m_pPlanes[j].m_vNormal) + m_pPlanes[j].m_fDist <= 0.0f`).
 * 4. Subtracts `m_vCameraPos` (0x5c0c60), projects depth `fDist = vHitPos.Dot(m_pPlanes[1].m_vNormal)`, and updates `fBestDist`, `*pOutHitPos`, and `*pbHit` when `0 < fDist < fBestDist`.
 * 5. Returns `fBestDist` on ST(0).
 * 
 * Modding & Codegen Notes:
 * Using `bool bInside = true` with `break` and an inline `Dot` method reproduces MSVC 7.1's exact `add eax, 0x10` addressing and eliminates an extra `cmp edx, 6` branch. Useful for widescreen/FOV frustum culling and camera collision mods.
 */

#include "je_common.h"

struct CFrustumVec3 {
    float x, y, z;

    CFrustumVec3() : x(0.0f), y(0.0f), z(0.0f) {}

    void operator-=(const CFrustumVec3& rhs);
    float Dot(const CFrustumVec3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct CFrustumPlane {
    CFrustumVec3 m_vNormal;
    float m_fDist;
};

extern CFrustumVec3 IntersectSegmentPlane(const CFrustumVec3* pNormal, float fDist, const CFrustumVec3* pStart, const CFrustumVec3* pEnd);
extern int Vec3Equal(const CFrustumVec3* pA, const CFrustumVec3* pB);

class CAurCameraFrustum {
public:
    unsigned char m_pad00[0x7C];
    CFrustumVec3 m_vCameraPos;
    unsigned char m_pad88[0x228];
    float m_fMaxClipDist;
    unsigned char m_pad2B4[0x14];
    CFrustumPlane* m_pPlanes;

    float ClipSegmentToFrustum(const CFrustumVec3* pStart, const CFrustumVec3* pEnd, CFrustumVec3* pOutHitPos, int* pbHit);
};

float CAurCameraFrustum::ClipSegmentToFrustum(const CFrustumVec3* pStart, const CFrustumVec3* pEnd, CFrustumVec3* pOutHitPos, int* pbHit) {
    float fBestDist = m_fMaxClipDist;
    CFrustumVec3 vHitPos;
    CFrustumVec3 vZero;

    if (pbHit) {
        *pbHit = 0;
    }

    for (int i = 2; i < 6; i++) {
        vHitPos = IntersectSegmentPlane(&m_pPlanes[i].m_vNormal, m_pPlanes[i].m_fDist, pStart, pEnd);
        if (!Vec3Equal(&vHitPos, &vZero)) {
            bool bInside = true;
            for (int j = 0; j < 6; j++) {
                if (j != i) {
                    if (vHitPos.Dot(m_pPlanes[j].m_vNormal) + m_pPlanes[j].m_fDist > 0.0f) {
                        bInside = false;
                        break;
                    }
                }
            }
            if (bInside) {
                vHitPos -= m_vCameraPos;
                float fDist = vHitPos.Dot(m_pPlanes[1].m_vNormal);
                if (fDist < fBestDist && fDist > 0.0f) {
                    fBestDist = fDist;
                    if (pOutHitPos) {
                        *pOutHitPos = vHitPos;
                    }
                    if (pbHit) {
                        *pbHit = 1;
                    }
                }
            }
        }
    }

    return fBestDist;
}
