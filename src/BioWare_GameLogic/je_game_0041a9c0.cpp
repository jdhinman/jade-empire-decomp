// Function: je_game_0041a9c0
// Address:  0x0041a9c0 (840 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:06:04.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a9c0
/*
 * Notes:
 * CCameraMotionController::StartYawRotation rotates the controlled camera around either its local up axis or the world Z axis immediately when fDuration <= 0, or schedules a timed yaw rotation when fDuration > 0.
 * 
 * Parameters & layout:
 * - this (CCameraMotionController*): holds CAurCamera* m_pCamera at +0x38, uint32_t m_nPrevFlags at +0xCC, uint32_t m_nFlags at +0xD0, float m_fYawDuration at +0x158, float m_fYawVelocity at +0x15C, int m_bYawUseCameraUp at +0x160, int m_nYawEaseMode at +0x164, float m_fYawRemaining at +0x168, float m_fYawAccel at +0x16C, and float m_fYawElapsed at +0x170.
 * - fAngleDeg, fDuration (float): target yaw delta in degrees and transition duration in seconds.
 * - bCancelExisting, bUseCameraUp, nEaseMode (int): cancel flag (clears motion flag bit 8 via StopMotionFlags), axis selection (camera up vector vs world +Z g_vUnitZ), and easing mode.
 * 
 * Algorithm & side effects:
 * - Evaluates QuatGetRoll, QuatGetPitch, and QuatGetYaw on m_pCamera->GetOrientation() (discarding results).
 * - If fDuration <= 0.0f, builds rotation quaternion qRot around either m_pCamera->GetUpVector() (when bUseCameraUp != 0) or g_vUnitZ by fAngleDeg * 0.017453292f radians, left-multiplies qCur via CQuat::operator*, applies m_pCamera->SetOrientation(qRot * qCur), and returns.
 * - Otherwise populates yaw motion state fields with m_fYawVelocity = -(fAngleDeg / fDuration), m_fYawAccel = -(fAngleDeg / (fDuration * fDuration * 0.25f)), m_fYawElapsed = 0.0f, cancels bit 8 if bCancelExisting != 0, saves m_nPrevFlags = m_nFlags, and sets bit 8 in m_nFlags.
 * 
 * Codegen: standard textbook CQuat::operator* (w,x,y,z) matches all 248 instructions and 0x30 frame with stack_delta=0.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

extern CVec3 g_vUnitZ;

struct CQuat {
    float w, x, y, z;

    CQuat() {}
    CQuat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
    CQuat(CVec3 vAxis, float fAngleRad);

    __forceinline CQuat operator*(const CQuat& rhs) const {
        return CQuat(
            w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z,
            w * rhs.x + x * rhs.w + y * rhs.z - z * rhs.y,
            w * rhs.y - x * rhs.z + y * rhs.w + z * rhs.x,
            w * rhs.z + x * rhs.y - y * rhs.x + z * rhs.w
        );
    }
};

extern "C" {
float QuatGetRoll(const CQuat& q);
float QuatGetPitch(const CQuat& q);
float QuatGetYaw(CQuat q);
}

struct CAurCamera {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual CQuat SetOrientation(CQuat qOrient); // +0x24
    virtual void V28();
    virtual CQuat GetOrientation();              // +0x2C
    virtual void V30();
    virtual void V34();
    virtual CVec3 GetUpVector();                 // +0x38
};

struct CCameraMotionController {
    uint8_t m_pad00[0x38];
    CAurCamera* m_pCamera;    // +0x38
    uint8_t m_pad3C[0x90];
    uint32_t m_nPrevFlags;    // +0xCC
    uint32_t m_nFlags;        // +0xD0
    uint8_t m_padD4[0x84];
    float m_fYawDuration;     // +0x158
    float m_fYawVelocity;     // +0x15C
    int m_bYawUseCameraUp;    // +0x160
    int m_nYawEaseMode;       // +0x164
    float m_fYawRemaining;    // +0x168
    float m_fYawAccel;        // +0x16C
    float m_fYawElapsed;      // +0x170

    void StopMotionFlags(int nFlags);
    void StartYawRotation(float fAngleDeg, float fDuration, int bCancelExisting, int bUseCameraUp, int nEaseMode);
};

void CCameraMotionController::StartYawRotation(float fAngleDeg, float fDuration, int bCancelExisting, int bUseCameraUp, int nEaseMode) {
    QuatGetRoll(m_pCamera->GetOrientation());
    QuatGetPitch(m_pCamera->GetOrientation());
    QuatGetYaw(m_pCamera->GetOrientation());

    if (fDuration <= 0.0f) {
        if (bUseCameraUp != 0) {
            CQuat qCur = m_pCamera->GetOrientation();
            CQuat qRot(m_pCamera->GetUpVector(), fAngleDeg * 0.017453292f);
            m_pCamera->SetOrientation(qRot * qCur);
        } else {
            CQuat qCur = m_pCamera->GetOrientation();
            CQuat qRot(g_vUnitZ, fAngleDeg * 0.017453292f);
            m_pCamera->SetOrientation(qRot * qCur);
        }
        return;
    }

    m_bYawUseCameraUp = bUseCameraUp;
    m_fYawDuration = fDuration;
    m_nYawEaseMode = nEaseMode;
    m_fYawRemaining = fDuration;
    m_fYawElapsed = 0.0f;
    m_fYawVelocity = -(fAngleDeg / fDuration);
    m_fYawAccel = -(fAngleDeg / (fDuration * fDuration * 0.25f));

    if (bCancelExisting != 0) {
        StopMotionFlags(8);
    }

    m_nPrevFlags = m_nFlags;
    m_nFlags |= 8;
}
