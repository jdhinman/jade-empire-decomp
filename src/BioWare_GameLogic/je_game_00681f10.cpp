// Function: je_game_00681f10
// Address:  0x00681f10 (489 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:59:00.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681f10
/*
 * Notes:
 * Clamps a 3D entity position against the four lateral camera frustum planes (left, right, top, bottom) accounting for a bounding sphere radius (CMinigameStage::ClampPositionToFrustum, Game_Logic_Core.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX, `Vector3* pPos` at [esp+0x4], and `float fRadius` at [esp+0x8] (`ret 0x8`).
 * 
 * Key Struct Offsets:
 * - +0x3fc: CAuroraCamera* m_pCamera (vtable slot +0x98: `Vector4 GetFrustumPlane(int nPlaneIndex)` returning plane equation `ax + by + cz + d = 0` by hidden return pointer).
 * 
 * Algorithm & Edge Cases:
 * 1. Queries frustum planes 2 (left) and 3 (right). For each plane, evaluates signed distance `plane.x * pPos->x + plane.y * pPos->y + plane.z * pPos->z + plane.w + fRadius`. If > 0.0f (outside the frustum margin), solves for `pPos->x = -((plane.w + fRadius + plane.y * pPos->y + plane.z * pPos->z) / plane.x)` so the sphere touches the plane.
 * 2. Queries frustum planes 4 (top) and 5 (bottom). For each plane, evaluates the same signed distance and solves for `pPos->y = -((plane.w + fRadius + plane.x * pPos->x + plane.z * pPos->z) / plane.y)` when > 0.0f.
 * 3. Assumes non-zero `plane.x` for horizontal planes 2/3 and non-zero `plane.y` for vertical planes 4/5.
 * 
 * Codegen Notes:
 * - Explicit parenthesization `(((plane.w + fRadius) + plane.y * pPos->y) + plane.z * pPos->z)` keeps the two products `st(1)` and `st(2)` separate on the x87 stack across the conditional jump rather than CSE-combining their sum, matching all 157/157 instructions.
 */

#include "je_common.h"

class CAuroraCamera {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94();
    virtual Vector4 GetFrustumPlane(int nPlaneIndex);
};

class CMinigameStage {
public:
    unsigned char m_pad00[0x3FC];
    CAuroraCamera* m_pCamera;

    void ClampPositionToFrustum(Vector3* pPos, float fRadius);
};

void CMinigameStage::ClampPositionToFrustum(Vector3* pPos, float fRadius) {
    Vector4 plane;

    plane = m_pCamera->GetFrustumPlane(2);
    if (plane.x * pPos->x + plane.y * pPos->y + plane.z * pPos->z + plane.w + fRadius > 0.0f) {
        pPos->x = -((((plane.w + fRadius) + plane.y * pPos->y) + plane.z * pPos->z) / plane.x);
    }

    plane = m_pCamera->GetFrustumPlane(3);
    if (plane.x * pPos->x + plane.y * pPos->y + plane.z * pPos->z + plane.w + fRadius > 0.0f) {
        pPos->x = -((((plane.w + fRadius) + plane.y * pPos->y) + plane.z * pPos->z) / plane.x);
    }

    plane = m_pCamera->GetFrustumPlane(4);
    if (plane.y * pPos->y + plane.x * pPos->x + plane.z * pPos->z + plane.w + fRadius > 0.0f) {
        pPos->y = -(((plane.w + fRadius) + plane.x * pPos->x + plane.z * pPos->z) / plane.y);
    }

    plane = m_pCamera->GetFrustumPlane(5);
    if (plane.y * pPos->y + plane.x * pPos->x + plane.z * pPos->z + plane.w + fRadius > 0.0f) {
        pPos->y = -(((plane.w + fRadius) + plane.x * pPos->x + plane.z * pPos->z) / plane.y);
    }
}
