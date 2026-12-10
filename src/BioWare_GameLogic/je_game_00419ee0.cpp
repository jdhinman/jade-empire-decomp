// Function: je_game_00419ee0
// Address:  0x00419ee0 (395 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:53:15.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419ee0
/*
 * Notes:
 * CCameraMover::MoveToPosition (VA 0x00419ee0, 395 bytes, BioWare_GameLogic.cpp) configures an interpolated camera movement from the current transform position to a target 3D point over a specified duration, supporting both constant-velocity and smooth symmetric-acceleration profiles.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CCameraMover` (`m_pTransform` at +0x38, `m_bSmoothAccel` at +0xA0, `m_fDuration` at +0xA4, `m_fTimeRemaining` at +0xA8, `m_fAccel` at +0xAC, `m_fSpeed` at +0xB0, `m_vTargetPos` at +0xB4, `m_vStartPos` at +0xC0, `m_nPrevFlags` at +0xCC, `m_nFlags` at +0xD0).
 * - `vTarget` (stack +0x04..+0x0C, by value): Destination `Vector3`.
 * - `fStopDist` (stack +0x10): Distance offset subtracted from total travel length.
 * - `fDuration` (stack +0x14): Transition duration in seconds (`<= 0.0f` snaps immediately).
 * - `bClearExisting` (stack +0x18): If non-zero, calls `ClearMoveMode(0x200)` (0x419990) before enabling mode `0x200`.
 * - `bSmoothAccel` (stack +0x1C, `ret 0x1C`): Selects acceleration-based ease-in/out (`1`) vs linear speed (`0`).
 * 
 * Algorithm & Side Effects:
 * 1. If `fDuration <= 0.0f`, snaps immediately via `m_pTransform->SetPosition(vTarget)` (vtable +0x20) and returns.
 * 2. Computes `fDist = VectorLength(m_pTransform->GetPosition() - vTarget)` (vtable +0x28, `0x5c09a0`), stores `m_bSmoothAccel`, `m_vTargetPos`, `m_vStartPos`, `m_fDuration`, and `m_fTimeRemaining`.
 * 3. When `!m_bSmoothAccel`, sets `m_fAccel = 0` and `m_fSpeed = (fDist - fStopDist) / fDuration`. Otherwise sets `m_fSpeed = 0` and `m_fAccel = (VectorLength(m_vTargetPos - m_pTransform->GetPosition()) - fStopDist) / (fDuration * fDuration * 0.25f)`.
 * 4. Optionally clears mode `0x200`, backs up `m_nFlags` into `m_nPrevFlags`, and sets bit `0x200` on `m_nFlags`.
 * 
 * Modding & Codegen Notes:
 * Useful for cutscene/dialogue camera mods adjusting transition durations or easing curves. MSVC 7.1 reuses the dead `vTarget` parameter stack slot as the hidden sret temporary for both `SetPosition` and `GetPosition`.
 */

#include "je_common.h"

struct CCamVec3 {
    float x, y, z;

    CCamVec3() {}
    CCamVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CCamVec3 operator-(const CCamVec3& rhs) const {
        return CCamVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern float VectorLength(const CCamVec3* pVec);

class CCameraTransform {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual CCamVec3 SetPosition(CCamVec3 vPos);
    virtual void V24();
    virtual CCamVec3 GetPosition();
};

class CCameraMover {
public:
    unsigned char m_pad00[0x38];
    CCameraTransform* m_pTransform;
    unsigned char m_pad3C[0x64];
    int m_bSmoothAccel;
    float m_fDuration;
    float m_fTimeRemaining;
    float m_fAccel;
    float m_fSpeed;
    CCamVec3 m_vTargetPos;
    CCamVec3 m_vStartPos;
    uint32_t m_nPrevFlags;
    uint32_t m_nFlags;

    void ClearMoveMode(int nFlag);
    void MoveToPosition(CCamVec3 vTarget, float fStopDist, float fDuration, int bClearExisting, int bSmoothAccel);
};

void CCameraMover::MoveToPosition(CCamVec3 vTarget, float fStopDist, float fDuration, int bClearExisting, int bSmoothAccel) {
    if (fDuration <= 0.0f) {
        m_pTransform->SetPosition(vTarget);
        return;
    }

    CCamVec3 vDiff = m_pTransform->GetPosition() - vTarget;
    float fDist = VectorLength(&vDiff);

    m_bSmoothAccel = bSmoothAccel;
    m_vTargetPos = vTarget;
    m_vStartPos = m_pTransform->GetPosition();
    m_fDuration = fDuration;
    m_fTimeRemaining = fDuration;

    if (!m_bSmoothAccel) {
        m_fAccel = 0.0f;
        m_fSpeed = (fDist - fStopDist) / fDuration;
    } else {
        m_fSpeed = 0.0f;
        CCamVec3 vDelta = m_vTargetPos - m_pTransform->GetPosition();
        m_fAccel = (VectorLength(&vDelta) - fStopDist) / (fDuration * fDuration * 0.25f);
    }

    if (bClearExisting) {
        ClearMoveMode(0x200);
    }
    m_nPrevFlags = m_nFlags;
    m_nFlags |= 0x200;
}
