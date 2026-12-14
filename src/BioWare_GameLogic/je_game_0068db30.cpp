// Function: je_game_0068db30
// Address:  0x0068db30 (830 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:27:32.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068db30
/*
 * Notes:
 * CSplineFlightPath::Update advances a flying mini-game actor along a spline flight path by fDeltaTime seconds and updates its 3D position and banking orientation.
 * 
 * Parameters and key fields:
 * - fDeltaTime: per-frame elapsed time in seconds.
 * - this+0x04 (m_nState): active flight path state; updates only when equal to 1, 2, or 4.
 * - this+0x08 (m_fSpeed): base linear cruise speed used after the final spline segment.
 * - this+0x10 (m_pActor): pointer to the virtual actor interface (vtable +0x9c SetPosition, +0xa0 SetOrientation, +0xac GetPosition).
 * - this+0x40 (m_vDirection): normalized forward velocity direction vector (CVector3).
 * - this+0xe4 (m_pConfig): flight configuration struct containing m_bEnableBankRoll at +0x14.
 * - this+0x150 (m_fElapsedTime), +0x158 (m_fScrollOffset), +0x15c (m_fPrevYaw), +0x160 (m_fCurrentRoll), +0x164 (m_fTargetRoll), +0x16c (m_nNumControlPoints).
 * - g_pMiniGame->m_fScrollSpeed (+0x434): global vertical scrolling speed of the flying mini-game.
 * 
 * Algorithm and side effects:
 * 1. Calls CBaseFlightPath::UpdateBase(fDeltaTime) and exits early if m_nState is not 1, 2, or 4.
 * 2. Accumulates m_fElapsedTime and m_fScrollOffset (scaled by g_pMiniGame->m_fScrollSpeed).
 * 3. If GetSegmentIndex(m_fElapsedTime) == m_nNumControlPoints - 2 (past the spline end), adds g_pMiniGame->m_fScrollSpeed / m_fSpeed to a copy of m_vDirection.y (clamping exact zero to -0.00001f to avoid zero-division), scales by m_fSpeed * fDeltaTime, and translates the actor linearly.
 * 4. Otherwise, snapshots the actor's previous position with scroll compensation, moves the actor to EvaluateSpline(m_fElapsedTime), computes and normalizes the new direction vector, derives yaw via atan(x/y) * 57.29578f with a 180-degree hemisphere flip when y < 0, and smoothly slews m_fCurrentRoll at 180 deg/s toward (fYaw - m_fPrevYaw) * -10.0f when banking is enabled (or zeroes roll otherwise), finally applying QuatFromEuler(fYaw, 0.0f, m_fCurrentRoll).
 * 
 * Compiler codegen notes:
 * Caching m_pActor in a local pointer before calling SetPosition(EvaluateSpline(...)) causes MSVC 7.1 to preserve ebx and keep m_pActor in edi across the spline evaluation, matching the exact 0x3c-byte stack layout and non-POD CQuaternion by-value passing.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector3 operator*(float f) const {
        return CVector3(x * f, y * f, z * f);
    }
};

struct CQuaternion {
    float w, x, y, z;
    CQuaternion() : w(1.0f), x(0.0f), y(0.0f), z(0.0f) {}
};

struct CFlightConfig {
    unsigned char m_pad00[0x14];
    int m_bEnableBankRoll;
};

struct CFlightActor {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7C();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8C();
    virtual void Pad90(); virtual void Pad94(); virtual void Pad98();
    virtual CVector3 SetPosition(CVector3 vPos);         // +0x9c
    virtual CQuaternion SetOrientation(CQuaternion qOri);// +0xa0
    virtual void PadA4(); virtual void PadA8();
    virtual CVector3 GetPosition();                      // +0xac
};

struct CMiniGameState {
    unsigned char m_pad00[0x434];
    float m_fScrollSpeed;
};

extern CMiniGameState* g_pMiniGame;

extern "C" {
    CQuaternion __cdecl QuatFromEuler(float fYaw, float fPitch, float fRoll);
    CVector3 __cdecl VectorNormalize(const CVector3& v);
}

struct CBaseFlightPath {
    void UpdateBase(float fDeltaTime);
};

struct CSplineFlightPath : public CBaseFlightPath {
    unsigned char m_pad00[0x4];
    int m_nState;                   // +0x04
    float m_fSpeed;                 // +0x08
    unsigned char m_pad0c[0x4];
    CFlightActor* m_pActor;         // +0x10
    unsigned char m_pad14[0x2c];
    CVector3 m_vDirection;          // +0x40
    unsigned char m_pad4c[0x98];
    CFlightConfig* m_pConfig;       // +0xe4
    unsigned char m_padE8[0x68];
    float m_fElapsedTime;           // +0x150
    unsigned char m_pad154[0x4];
    float m_fScrollOffset;          // +0x158
    float m_fPrevYaw;               // +0x15c
    float m_fCurrentRoll;           // +0x160
    float m_fTargetRoll;            // +0x164
    unsigned char m_pad168[0x4];
    int m_nNumControlPoints;        // +0x16c

    int GetSegmentIndex(float fTime);
    CVector3 EvaluateSpline(float fTime);
    void Update(float fDeltaTime);
};

void CSplineFlightPath::Update(float fDeltaTime) {
    UpdateBase(fDeltaTime);

    if (m_nState != 1 && m_nState != 2 && m_nState != 4) {
        return;
    }

    m_fElapsedTime += fDeltaTime;
    m_fScrollOffset += fDeltaTime * g_pMiniGame->m_fScrollSpeed;

    if (GetSegmentIndex(m_fElapsedTime) == m_nNumControlPoints - 2) {
        CVector3 vMove = m_vDirection;
        vMove.y += g_pMiniGame->m_fScrollSpeed / m_fSpeed;
        if (vMove.y == 0.0f) {
            vMove.y = -0.00001f;
        }
        m_pActor->SetPosition(vMove * m_fSpeed * fDeltaTime + m_pActor->GetPosition());
    } else {
        CVector3 vPrevPos = m_pActor->GetPosition();
        vPrevPos.y += fDeltaTime * g_pMiniGame->m_fScrollSpeed;

        CFlightActor* pActor = m_pActor;
        pActor->SetPosition(EvaluateSpline(m_fElapsedTime));

        CVector3 vNewPos = m_pActor->GetPosition();
        m_vDirection = vNewPos - vPrevPos;
        m_vDirection = VectorNormalize(m_vDirection);

        float fBaseYaw = (m_vDirection.y < 0.0f) ? 180.0f : 0.0f;
        float fYaw = fBaseYaw - (float)atan(m_vDirection.x / m_vDirection.y) * 57.29578f;

        if (m_pConfig->m_bEnableBankRoll != 0) {
            m_fTargetRoll = (fYaw - m_fPrevYaw) * -10.0f;
            if (m_fCurrentRoll < m_fTargetRoll - 2.0) {
                m_fCurrentRoll += fDeltaTime * 180.0f;
            } else if (m_fCurrentRoll > m_fTargetRoll + 2.0) {
                m_fCurrentRoll -= fDeltaTime * 180.0f;
            } else {
                m_fCurrentRoll = m_fTargetRoll;
            }
        } else {
            m_fCurrentRoll = 0.0f;
        }

        m_pActor->SetOrientation(QuatFromEuler(fYaw, 0.0f, m_fCurrentRoll));
        m_fPrevYaw = fYaw;
    }
}
