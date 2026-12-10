// Function: je_crt_00414b90
// Address:  0x00414b90 (421 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:45:51.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00414b90
/*
 * Notes:
 * Subsystem: Third-Person Camera Collision / Obstruction Probe (`CCameraController::CheckObstruction`, Engine_Runtime_CRT.cpp).
 * Role: Evaluates whether a candidate camera position (`vCamPos`) has an unobstructed line-of-sight from the camera controller's primary target, secondary target, and fallback focus origin using sphere-sweep collision queries against the active world area, writing hit details into `pResult`.
 * 
 * Parameters & Key Struct Offsets (`CCameraController*` in `ecx`):
 * - `+0x40`: `CCameraTarget* m_pPrimaryTarget` (primary focus actor; vtable `+0x3c` = `IsHidden`, `+0x28` = `IsValidObstacle`).
 * - `+0x44`: `CCameraTarget* m_pSecondaryTarget` (secondary focus actor).
 * - `+0x6c`: `CVector3 m_vFallbackOrigin` (fallback probe start point used when primary/secondary line-of-sight is blocked).
 * - `+0x80`: `float m_fProbeRadius` (set to `0.35f` / `0x3eb33333` before sweeping).
 * - `+0xc4`: `CTargetHelper* m_pTargetHelper` (`GetTargetPosition` at `0x412f00` returns a `CVector3` by value).
 * - `vCamPos` (`CVector3`, `[esp+0x4..0xc]`): 12-byte candidate camera world position passed by value.
 * - `pResult` (`CCollisionResult*`, `[esp+0x10]`): output collision record (`+0x60` initialized to `2`).
 * 
 * Algorithm & Edge Cases:
 * Fetches the active `CWorldArea*` (`g_pGameEngine->m_pWorld->GetActiveArea()` at `0x4246d0`), returning `0` if none is loaded. Calls `UpdateCameraBounds()` (`0x413020`), sets `m_fProbeRadius = 0.35f` and `pResult->m_nHitType = 2`, and sweeps from the primary target (if present and visible) via `CWorldArea::SphereSweep` (`0x40fac0`, passing `g_nInvalidObjectId` at `0x75b394` by value with its self-check copy constructor). If clear (`0`) and `m_pPrimaryTarget->IsValidObstacle()` is true, marks `nResult = 2`; otherwise tries the secondary target similarly (notably checking `m_pPrimaryTarget->IsValidObstacle()`). Finally, if `!HasOverrideFocus()` (`0x4130b0`) and `nResult == 2`, runs a confirmation sweep from `m_vFallbackOrigin` and returns `2` if unobstructed or `0` if blocked. Modders tuning camera collision tightness can adjust `0.35f` (`m_fProbeRadius`).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CObjectId {
    unsigned int m_nId;
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

extern CObjectId g_nInvalidObjectId;

struct CCollisionResult {
    unsigned char m_pad00[0x60];
    int m_nHitType;                   // +0x60
};

class CWorldArea {
public:
    int SphereSweep(const CVector3* pStart, const CVector3* pEnd, float fRadius, CCollisionResult* pResult, int bFlag, CObjectId nIgnoreId);
};

class CWorldManager {
public:
    CWorldArea* GetActiveArea();
};

class CGameEngine {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;          // +0xa0
};

extern CGameEngine* g_pGameEngine;

class CCameraTarget {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24();
    virtual int IsValidObstacle();    // +0x28
    virtual void V2c(); virtual void V30(); virtual void V34(); virtual void V38();
    virtual int IsHidden();           // +0x3c
};

class CTargetHelper {
public:
    CVector3 GetTargetPosition(CCameraTarget* pTarget, int nMode);
};

class CCameraController {
public:
    unsigned char m_pad00[0x40];
    CCameraTarget* m_pPrimaryTarget;   // +0x40
    CCameraTarget* m_pSecondaryTarget; // +0x44
    unsigned char m_pad48[0x24];
    CVector3 m_vFallbackOrigin;        // +0x6c
    unsigned char m_pad78[0x8];
    float m_fProbeRadius;              // +0x80
    unsigned char m_pad84[0x40];
    CTargetHelper* m_pTargetHelper;    // +0xc4

    void UpdateCameraBounds();
    int HasOverrideFocus();
    int CheckObstruction(CVector3 vCamPos, CCollisionResult* pResult);
};

int CCameraController::CheckObstruction(CVector3 vCamPos, CCollisionResult* pResult) {
    int nResult = 0;
    CWorldArea* pArea = g_pGameEngine->m_pWorld->GetActiveArea();
    if (pArea != 0) {
        UpdateCameraBounds();
        m_fProbeRadius = 0.35f;
        pResult->m_nHitType = 2;

        CVector3 vTargetPos;
        vTargetPos.x = 0.0f;
        vTargetPos.y = 0.0f;
        vTargetPos.z = 0.0f;

        if (m_pPrimaryTarget != 0 && !m_pPrimaryTarget->IsHidden()) {
            vTargetPos = m_pTargetHelper->GetTargetPosition(m_pPrimaryTarget, 0);
            if (!pArea->SphereSweep(&vTargetPos, &vCamPos, m_fProbeRadius, pResult, 1, g_nInvalidObjectId) &&
                m_pPrimaryTarget->IsValidObstacle()) {
                nResult = 2;
            }
        }
        if (nResult == 0 && m_pSecondaryTarget != 0 && !m_pSecondaryTarget->IsHidden()) {
            vTargetPos = m_pTargetHelper->GetTargetPosition(m_pSecondaryTarget, 0);
            if (!pArea->SphereSweep(&vTargetPos, &vCamPos, m_fProbeRadius, pResult, 1, g_nInvalidObjectId) &&
                m_pPrimaryTarget->IsValidObstacle()) {
                nResult = 2;
            }
        }

        if (!HasOverrideFocus() && nResult == 2) {
            nResult = pArea->SphereSweep(&m_vFallbackOrigin, &vCamPos, m_fProbeRadius, pResult, 1, g_nInvalidObjectId) ? 0 : 2;
        } else {
            nResult = 0;
        }
    }
    return nResult;
}
