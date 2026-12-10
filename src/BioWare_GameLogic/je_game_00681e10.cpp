// Function: je_game_00681e10
// Address:  0x00681e10 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:02:03.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681e10
/*
 * Notes:
 * Subsystem: Camera frustum visibility culling (BioWare_GameLogic / CFrustumCuller).
 * Role: CFrustumCuller::IsSphereIntersectingFrustum(const Vector3& vCenter, float fRadius) tests a bounding sphere against the four lateral frustum planes (indices 2..5), returning false if the sphere lies strictly outside any plane and true if it intersects or lies inside all four.
 * Parameters and struct layout:
 * - this (ecx): CFrustumCuller with m_pFrustum (+0x3FC) pointing to CCameraFrustum (virtual GetPlane(CFrustumPlane*, int) at vtable +0x98).
 * - vCenter ([esp+0x04]): const reference to the 3D sphere center.
 * - fRadius ([esp+0x08]): bounding sphere radius.
 * - CFrustumPlane: 16-byte plane equation (a, b, c, d).
 * Algorithm and edge cases:
 * Loops plane index i from 2 to 5 (skipping near/far planes 0 and 1). For each plane, retrieves the plane coefficients into a 16-byte stack struct and evaluates `plane.a * vCenter.x + plane.b * vCenter.y + plane.c * vCenter.z + plane.d - fRadius > 0.0f`. If strictly positive (sphere lies completely outside the outward-facing plane), returns false immediately; otherwise returns true after all four planes pass.
 * Modding hooks and codegen details:
 * Draw-distance and FOV culling mods can hook this sphere-intersection test (twin of IsSphereFullyInsideFrustum, which adds +fRadius instead of subtracting -fRadius). MSVC 7.1 preserves `bInside = true` in bl, `this` in ebp, index in esi, and vCenter in edi.
 */

#include "je_common.h"

struct CFrustumPlane {
    float a;
    float b;
    float c;
    float d;

    inline float DistanceTo(const Vector3& v) const {
        return (a * v.x + b * v.y) + c * v.z + d;
    }
};

class CCameraFrustum {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94();
    virtual void GetPlane(CFrustumPlane* pOutPlane, int nPlaneIndex);
};

class CFrustumCuller {
public:
    unsigned char m_pad00[0x3fc];
    CCameraFrustum* m_pFrustum;

    bool IsSphereIntersectingFrustum(const Vector3& vCenter, float fRadius);
};

bool CFrustumCuller::IsSphereIntersectingFrustum(const Vector3& vCenter, float fRadius) {
    bool bInside = true;
    for (int i = 2; i < 6; ++i) {
        CFrustumPlane plane;
        m_pFrustum->GetPlane(&plane, i);
        if (plane.DistanceTo(vCenter) - fRadius > 0.0f) {
            bInside = false;
            break;
        }
    }
    return bInside;
}
