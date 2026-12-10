// Function: je_game_0041af10
// Address:  0x0041af10 (434 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:01:01.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041af10
/*
 * Notes:
 * CCameraMotionController::RotateYaw (VA 0x0041af10, 434 B, BioWare_GameLogic.cpp / camera & object motion subsystem) applies either an immediate quaternion yaw rotation to the controller's render node or configures an interpolated yaw rotation channel over a nonzero duration.
 * 
 * Parameters & Layout:
 * - this (ECX): CCameraMotionController* containing:
 *   - +0x038: m_pNode (CRenderNode*, virtual GetOrientation at +0x2c, SetOrientation at +0x24, both returning CQuaternion by value via hidden sret)
 *   - +0x0cc: m_nPrevMotionFlags (uint32 snapshot before setting active bit)
 *   - +0x0d0: m_nMotionFlags (uint32 active channel bitmask; bit 0x20 = yaw rotation channel)
 *   - +0x18c..+0x1a0: yaw channel state (m_fYawDuration, m_fYawRate, m_nYawEaseMode, m_fYawRemaining, m_fYawAccel, m_fYawElapsed)
 * - fAngle (float, [esp+0x4]): target yaw delta in radians.
 * - fDuration (float, [esp+0x8]): duration in seconds (<= 0.0f triggers immediate snap).
 * - bResetChannel (int, [esp+0xc]): if nonzero on timed path, invokes ClearMotionChannel(0x20) (VA 0x00419990).
 * - nEaseMode (int, [esp+0x10]): interpolation/easing mode stored at +0x194.
 * 
 * Algorithm & Side Effects:
 * 1. Queries current orientation quaternion qCur = m_pNode->GetOrientation() into a 16-byte stack copy.
 * 2. If fDuration <= 0.0f, builds a local-space yaw delta quaternion via BuildYawRotationQuaternion(qCur, 0.0f, 0.0f, fAngle) (VA 0x005c4e80), multiplies qCur * qDelta using Hamilton quaternion multiplication (w, x, y, z), and passes the resulting quaternion by value to m_pNode->SetOrientation.
 * 3. Otherwise initializes linear rate fAngle / fDuration, quadratic ease acceleration fAngle / (0.25f * fDuration^2), remaining time fDuration, and elapsed time 0.0f; optionally clears channel 0x20; snapshots m_nMotionFlags into m_nPrevMotionFlags; and sets flag bit 0x20.
 * 
 * Modding & Codegen Notes:
 * Modders adjusting scripted camera turns can modify the 0.25f ease acceleration factor or channel mask 0x20. Passing CQuaternion by value to SetOrientation and BuildYawRotationQuaternion naturally produces the 0x40-byte stack frame and the add esp, 0x10 stack-slot reuse between consecutive by-value calls.
 */

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    __forceinline CQuaternion operator*(const CQuaternion& r) const {
        return CQuaternion(
            r.w * w - r.x * x - r.y * y - r.z * z,
            r.x * w + r.z * y + r.w * x - r.y * z,
            r.y * w - r.z * x + r.x * z + r.w * y,
            r.z * w + r.y * x - r.x * y + r.w * z);
    }
};

extern "C" CQuaternion* __cdecl BuildYawRotationQuaternion(CQuaternion* pOut, CQuaternion qCur, float fPitch, float fRoll, float fYaw);

class CRenderNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20();
    virtual CQuaternion* SetOrientation(CQuaternion* pOut, CQuaternion qOrient); // +0x24
    virtual void V28();
    virtual CQuaternion GetOrientation();                                         // +0x2c
};

class CCameraMotionController {
public:
    unsigned char m_pad00[0x38];
    CRenderNode* m_pNode;             // +0x38
    unsigned char m_pad3c[0x90];
    unsigned int m_nPrevMotionFlags;  // +0xcc
    unsigned int m_nMotionFlags;      // +0xd0
    unsigned char m_padD4[0xb8];
    float m_fYawDuration;             // +0x18c
    float m_fYawRate;                 // +0x190
    int m_nYawEaseMode;               // +0x194
    float m_fYawRemaining;            // +0x198
    float m_fYawAccel;                // +0x19c
    float m_fYawElapsed;              // +0x1a0

    void ClearMotionChannel(int nChannelMask);
    void RotateYaw(float fAngle, float fDuration, int bResetChannel, int nEaseMode);
};

void CCameraMotionController::RotateYaw(float fAngle, float fDuration, int bResetChannel, int nEaseMode) {
    CQuaternion qCur;
    qCur = m_pNode->GetOrientation();
    if (fDuration <= 0.0f) {
        CQuaternion qTmp;
        CQuaternion qOut;
        m_pNode->SetOrientation(&qOut, (*BuildYawRotationQuaternion(&qTmp, qCur, 0.0f, 0.0f, fAngle)) * qCur);
    } else {
        m_fYawDuration = fDuration;
        m_fYawRate = fAngle / fDuration;
        m_nYawEaseMode = nEaseMode;
        m_fYawRemaining = fDuration;
        m_fYawElapsed = 0.0f;
        m_fYawAccel = fAngle / (fDuration * fDuration * 0.25f);
        if (bResetChannel) {
            ClearMotionChannel(0x20);
        }
        m_nPrevMotionFlags = m_nMotionFlags;
        m_nMotionFlags |= 0x20;
    }
}
