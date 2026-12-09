// Function: je_game_00419480
// Address:  0x00419480 (827 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:00:54.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419480
/*
 * Notes:
 * CCameraSpline::Evaluate (0x00419480, 827 bytes) evaluates a cubic Catmull-Rom spline camera path across up to 8 waypoint game objects and advances the spline's elapsed time.
 * 
 * Parameters and struct layout:
 * - `this` (CCameraSpline*, ecx/esi): fixed array of 8 waypoint object IDs `m_aWaypointIds[8]` at +0x00..+0x1C (initialized to OBJECT_INVALID / 0xFFFFFFFF by constructor 0x00419430), active waypoint count `m_nNumWaypoints` (int) at +0x20, elapsed playback time `m_fElapsedTime` (float) at +0x24, and total spline duration `m_fTotalDuration` (float) at +0x28.
 * - `fDeltaTime` (float): frame delta time added to `m_fElapsedTime` after computing the interpolated position; returns the interpolated world position `CVec3` via hidden sret pointer.
 * 
 * Algorithm and side effects:
 * 1. Computes normalized progress `fNormTime = (m_fTotalDuration >= 0.0f) ? (m_fElapsedTime / m_fTotalDuration) : 0.0f` and determines segment index `nIdx = (int)((float)m_nNumWaypoints * fNormTime)` and `nNextIdx = nIdx + 1`.
 * 2. Computes local segment parameter `t = (m_fElapsedTime - fStartTime) / (fEndTime - fStartTime)` where segment duration is `m_fTotalDuration / (float)m_nNumWaypoints`, along with `t2 = t * t` and `t3 = t2 * t`.
 * 3. Resolves four control-point positions `vP0, vP1, vP2, vP3` (each zero-initialized to `(0, 0, 0)`) by looking up waypoint IDs through `g_pApp->m_pObjectManager->GetGameObject(...)` (0x00461950) and calling virtual `AsAreaObject()` (vtable +0x44), copying `m_vPosition` (+0x4C) when non-null:
 *    - `vP0`: `m_aWaypointIds[0]` if `nIdx == 0`, else `m_aWaypointIds[nIdx - 1]`
 *    - `vP1`: `m_aWaypointIds[nIdx]`
 *    - `vP2`: `m_aWaypointIds[nIdx + 1]` if `nIdx + 1 < m_nNumWaypoints`, else `m_aWaypointIds[nIdx]`
 *    - `vP3`: `m_aWaypointIds[nIdx + 2]` if `nIdx + 2 < m_nNumWaypoints`, else `m_aWaypointIds[nIdx]`
 * 4. Evaluates the standard Catmull-Rom cubic polynomial:
 *    `vResult = vP0*(-0.5*t3 + t2 - 0.5*t) + vP1*(1.5*t3 - 2.5*t2 + 1.0) + vP2*(-1.5*t3 + 2.0*t2 + 0.5*t) + vP3*(0.5*t3 - 0.5*t2)`.
 * 5. Increments `m_fElapsedTime += fDeltaTime` and returns `vResult`.
 * 
 * Compiler codegen notes:
 * - Writing the `if (pArea) vPi = pArea->m_vPosition;` assignment inside both branches of the `p0`/`p2`/`p3` `if/else` blocks enables MSVC 7.1 tail-merging, matching both callee-saved register shrink-wrapping (`push edi` at entry / `pop edi` at epilogue, `ebx`/`ebp` shrink-wrapped around lookups) and the exact `-0x24`/`-0x18` stack slot ordering of `vP0` and `vP1`.
 * - Right-to-left evaluation of inline `CVec3::operator+` evaluates `vP3*c3`, `vP2*c2`, `vP1*c1`, `vP0*c0` in reverse order and accumulates left-to-right.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    inline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, z * s);
    }

    inline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct CAreaObject {
    uint8_t m_pad00[0x4C];
    CVec3 m_vPosition;
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual CAreaObject* AsAreaObject();
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t& id);
};

struct CClientExoApp {
    uint8_t m_pad00[0xA0];
    CGameObjectArray* m_pObjectManager;
};

extern CClientExoApp* g_pApp;

struct CCameraSpline {
    uint32_t m_aWaypointIds[8]; // +0x00
    int m_nNumWaypoints;        // +0x20
    float m_fElapsedTime;       // +0x24
    float m_fTotalDuration;     // +0x28

    CVec3 Evaluate(float fDeltaTime);
};

CVec3 CCameraSpline::Evaluate(float fDeltaTime) {
    float fNormTime = 0.0f;
    if (m_fTotalDuration >= 0.0f) {
        fNormTime = m_fElapsedTime / m_fTotalDuration;
    }

    float fCount = (float)m_nNumWaypoints;
    int nIdx = (int)(fCount * fNormTime);
    int nNextIdx = nIdx + 1;

    float fSegDuration = m_fTotalDuration / fCount;
    float fStartTime = (float)nIdx * fSegDuration;
    float fEndTime = (float)nNextIdx * fSegDuration;
    float t = (m_fElapsedTime - fStartTime) / (fEndTime - fStartTime);
    float t2 = t * t;
    float t3 = t2 * t;

    CVec3 vP0(0.0f, 0.0f, 0.0f);
    CVec3 vP1(0.0f, 0.0f, 0.0f);
    CVec3 vP2(0.0f, 0.0f, 0.0f);
    CVec3 vP3(0.0f, 0.0f, 0.0f);

    if (nIdx == 0) {
        CAreaObject* pArea = g_pApp->m_pObjectManager->GetGameObject(m_aWaypointIds[0])->AsAreaObject();
        if (pArea) vP0 = pArea->m_vPosition;
    } else {
        CGameObjectArray* pMgr = g_pApp->m_pObjectManager;
        CAreaObject* pArea = pMgr->GetGameObject(m_aWaypointIds[nIdx - 1])->AsAreaObject();
        if (pArea) vP0 = pArea->m_vPosition;
    }
    {
        CAreaObject* pArea = g_pApp->m_pObjectManager->GetGameObject(m_aWaypointIds[nIdx])->AsAreaObject();
        if (pArea) vP1 = pArea->m_vPosition;
    }
    {
        CGameObjectArray* pMgr = g_pApp->m_pObjectManager;
        if (nIdx + 1 < m_nNumWaypoints) {
            CAreaObject* pArea = pMgr->GetGameObject(m_aWaypointIds[nIdx + 1])->AsAreaObject();
            if (pArea) vP2 = pArea->m_vPosition;
        } else {
            CAreaObject* pArea = pMgr->GetGameObject(m_aWaypointIds[nIdx])->AsAreaObject();
            if (pArea) vP2 = pArea->m_vPosition;
        }
    }
    {
        CGameObjectArray* pMgr = g_pApp->m_pObjectManager;
        if (nIdx + 2 < m_nNumWaypoints) {
            CAreaObject* pArea = pMgr->GetGameObject(m_aWaypointIds[nIdx + 2])->AsAreaObject();
            if (pArea) vP3 = pArea->m_vPosition;
        } else {
            CAreaObject* pArea = pMgr->GetGameObject(m_aWaypointIds[nIdx])->AsAreaObject();
            if (pArea) vP3 = pArea->m_vPosition;
        }
    }

    CVec3 vResult =
        vP0 * (-0.5f * t3 + t2 - 0.5f * t) +
        vP1 * (1.5f * t3 - 2.5f * t2 + 1.0f) +
        vP2 * (-1.5f * t3 + 2.0f * t2 + 0.5f * t) +
        vP3 * (0.5f * t3 - 0.5f * t2);

    m_fElapsedTime += fDeltaTime;
    return vResult;
}
