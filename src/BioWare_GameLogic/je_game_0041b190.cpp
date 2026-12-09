// Function: je_game_0041b190
// Address:  0x0041b190 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:18:17.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041b190
/*
 * Notes:
 * CCameraController::TransitionFOV initiates either an immediate or time-interpolated camera field-of-view transition in the Jade Empire camera subsystem. It accepts four stack arguments: fTargetFov (desired FOV in degrees, or <= -1.0f to fall back to the default FOV stored at this+0x1a4), fDuration (transition length in seconds), bResetFlag (non-zero to clear/reset active transition flag 0x800 via ResetStateFlag before restarting), and nEaseMode (interpolation profile selector stored at this+0x1b0).
 * 
 * If fTargetFov <= -1.0f, fTargetFov is replaced by m_fDefaultFov (+0x1a4). If fDuration <= 0.0f, the function applies the FOV immediately by calling virtual CCameraNode::SetFOV (vtable slot 21, offset +0x54 on m_pCameraNode at this+0x38), clears m_fFovTimer (+0x1a8) to 0.0f, and returns early.
 * 
 * For positive durations, it stores fDuration into both m_fFovTimer (+0x1a8) and m_fFovDuration (+0x1b4), queries the current FOV via virtual CCameraNode::GetFOV (vtable slot 22, +0x58), and computes the linear velocity -((GetFOV() - fTargetFov) / fDuration) into m_fFovVelocity (+0x1ac) as well as the quadratic ease-in/out acceleration -((GetFOV() - fTargetFov) / (fDuration * fDuration * 0.25f)) into m_fFovAccel (+0x1b8), resetting m_fFovElapsed (+0x1bc) to 0.0f. If bResetFlag is non-zero, it calls ResetStateFlag(0x800). Finally, it snapshots m_nFlags (+0xd0) into m_nPrevFlags (+0xcc) and sets bit 0x800 (FOV transition active). MSVC 7.1 preserves exact x87 fsub/fdiv/fchs and fdivp/fchs ordering and interleaves the integer stores and bResetFlag test with the FPU arithmetic.
 */

class CCameraNode {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20();
    virtual void SetFOV(float fFov);
    virtual float GetFOV();
};

class CCameraController {
public:
    unsigned char m_pad00[0x38];
    CCameraNode* m_pCameraNode;
    unsigned char m_pad3C[0x90];
    unsigned int m_nPrevFlags;
    unsigned int m_nFlags;
    unsigned char m_padD4[0xd0];
    float m_fDefaultFov;
    float m_fFovTimer;
    float m_fFovVelocity;
    int m_nFovEaseMode;
    float m_fFovDuration;
    float m_fFovAccel;
    float m_fFovElapsed;

    void ResetStateFlag(unsigned int nFlag);
    void TransitionFOV(float fTargetFov, float fDuration, int bResetFlag, int nEaseMode);
};

void CCameraController::TransitionFOV(float fTargetFov, float fDuration, int bResetFlag, int nEaseMode) {
    if (fTargetFov <= -1.0f) {
        fTargetFov = m_fDefaultFov;
    }
    if (fDuration <= 0.0f) {
        m_pCameraNode->SetFOV(fTargetFov);
        m_fFovTimer = 0.0f;
        return;
    }

    m_fFovTimer = fDuration;
    m_fFovVelocity = -((m_pCameraNode->GetFOV() - fTargetFov) / fDuration);
    m_nFovEaseMode = nEaseMode;
    m_fFovDuration = fDuration;
    m_fFovAccel = -((m_pCameraNode->GetFOV() - fTargetFov) / (fDuration * fDuration * 0.25f));
    m_fFovElapsed = 0.0f;

    if (bResetFlag) {
        ResetStateFlag(0x800);
    }

    m_nPrevFlags = m_nFlags;
    m_nFlags |= 0x800;
}
