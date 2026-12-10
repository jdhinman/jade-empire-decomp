// Function: je_crt_004d6e40
// Address:  0x004d6e40 (2070 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:48:26.007Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6e40
/*
 * Notes:
 * CFlockBoid::UpdateSteering (0x004d6e40, 2,070 bytes) is the per-frame steering, velocity integration, and walkmesh containment update for ambient flocking/crowd boid agents in Jade Empire's client ambient creature subsystem.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`CFlockBoid`): `m_vPos` (+0x00, 12B), `m_vVel` (+0x18, 12B), `m_vAccel` (+0x24, 12B), `m_nState` (+0x49, uint8 behavior state: 2=flocking, 3=cruising/wander, 6=stopping), `m_bUseFixedSpeed` (+0x50, int32), and `m_pParams` (+0x70, `CFlockParams*` holding `m_fMaxSpeed` at +0x44 and `m_fFixedSpeed` at +0x4c).
 * - Arguments (`ret 0x40`): `vAnchorPos` (herd center), `fRadius` (containment radius), `vFlockCenter`, `nParamA`/`nParamB` (separation query params), `bActive` (update steering flag), `fDeltaTime`, `pOwner` (`CFlockOwner*`, reads `m_nOwnerFlags` at +0x1f58), and `vFlockVel` (average flock velocity). Returns the updated `m_vAccel` vector by value.
 * 
 * Algorithm & Side Effects:
 * 1. Switches on `m_nState`:
 *    - State 6: when `bActive`, resets `m_vAccel = CalcStopForce(0)`.
 *    - State 3: when `bActive`, sets `m_vAccel = CalcWanderForce() * 0.6f + CalcFlockForce(vFlockCenter, vFlockVel) * 0.2f`.
 *    - State 2: when `bActive`, with 0.25% probability (`rand() % 10000 < 25`) resets to `CalcStopForce(0)`, otherwise accumulates weighted wander (0.3), separation (0.3), flocking (0.2), obstacle avoidance (0.1), and 0.75*fRadius boundary force (0.1). When `!bActive`, applies avoidance force if non-zero, else 0.2x boundary force if non-zero.
 * 2. Clamps `|m_vAccel|` to `g_fBoidMaxAccel` (10.0f) and integrates `m_vVel += m_vAccel / g_fBoidStepDiv` (10.0f).
 * 3. Clamps `|m_vVel|` to `m_pParams->m_fMaxSpeed * g_pAppManager->m_fFrameTime` (when `!m_bUseFixedSpeed`) or fixes speed to `m_pParams->m_fFixedSpeed * m_fFrameTime` (when `m_bUseFixedSpeed != 0`).
 * 4. Queries the active area walkmesh (`CClientArea::m_walkMesh` at +0x1dc, `m_pFaceTypes` at +0x1f0) at `(m_vPos.x + m_vVel.x, m_vPos.y + m_vVel.y)`. If the face exists and its material type is neither 0xFE nor 0xFF (non-walkable/void), advances `m_vPos += m_vVel`; otherwise resets `m_vVel = CalcStopForce(0)`.
 * 5. If `|m_vVel| > g_fBoidMinSpeed` (0.005f), updates facing via `SetOrientation(m_vVel)`, then updates animation via `UpdateAnimation(fDeltaTime, pOwner->m_nOwnerFlags)`.
 * 
 * Modding Hooks & Codegen Notes:
 * - Tuning `g_fBoidMaxAccel`, `g_fBoidStepDiv`, `g_fBoidMinSpeed`, or `CFlockParams::m_fMaxSpeed`/`m_fFixedSpeed` directly changes ambient bird/fish/crowd agility and cruising speed.
 * - Exact 0x14c stack frame uses an inline `ExceedsSpeed` comparison helper (hoisting `m_fMaxSpeed` and `m_fFrameTime` prior to `VectorMagnitude`), `CClientArea::GetWalkMesh()` for `lea ecx, [eax+0x1dc]`, and `Vector vNext = m_vVel + m_vPos` to pack the 2D walkmesh query coordinates into `[esp+0x24..0x28]`.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    __forceinline Vector& operator+=(const Vector& b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
};

__forceinline Vector operator*(const Vector& v, float f) {
    return Vector(v.x * f, v.y * f, v.z * f);
}

__forceinline Vector operator*(float f, const Vector& v) {
    return Vector(f * v.x, f * v.y, f * v.z);
}

__forceinline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

__forceinline void AddInPlace(Vector& dst, const Vector& src) {
    dst.x = dst.x + src.x;
    dst.y = src.y + dst.y;
    dst.z = src.z + dst.z;
}

extern "C" {
    int rand();
    int VectorEquals(const Vector& a, const Vector& b);        // 0x5c2930
    Vector VectorScale(const Vector& v, float f);              // 0x402d10
    float VectorMagnitude(const Vector& v);                    // 0x5c09a0
    Vector VectorNormalize(const Vector& v);                   // 0x5c0b50
    Vector VectorDivide(const Vector& v, float f);             // 0x4185c0
}

inline bool ExceedsSpeed(const Vector& v, float fDt, float fMax) {
    return VectorMagnitude(v) > fDt * fMax;
}

extern float g_fBoidMaxAccel; // 0x75b458 (10.0f)
extern float g_fBoidStepDiv;  // 0x75b454 (10.0f)
extern float g_fBoidMinSpeed; // 0x75b468 (0.005f)

struct CWalkMesh {
    int m_pad00[5];               // 0x00..0x13
    unsigned char* m_pFaceTypes;  // 0x14 (at area +0x1f0)

    int FindFaceAtPoint(float fX, float fY, int nFlags); // 0x476b60
};

struct CClientArea {
    int m_pad00[0x77];            // 0x00..0x1db
    CWalkMesh m_walkMesh;         // 0x1dc
    CWalkMesh* GetWalkMesh() { return &m_walkMesh; }
};

struct CClientExoApp {
    CClientArea* GetArea();       // 0x4246d0
};

struct CAppManager {
    int m_pad00[9];               // 0x00..0x23
    float m_fFrameTime;           // 0x24
    int m_pad28[0x1e];            // 0x28..0x9f
    CClientExoApp* m_pClientApp;  // 0xa0
};

extern CAppManager* g_pAppManager; // 0x76c924

struct CSweepHitInfo {
    int m_nData[27];              // 0x6c bytes
    CSweepHitInfo();              // 0x40f6e0
};

struct CFlockParams {
    int m_pad00[0x11];            // 0x00..0x43
    float m_fMaxSpeed;            // 0x44
    float m_fPad48;               // 0x48
    float m_fFixedSpeed;          // 0x4c
};

struct CFlockOwner {
    int m_pad00[0x7d6];           // 0x00..0x1f57
    int m_nOwnerFlags;            // 0x1f58
};

class CFlockBoid {
public:
    Vector m_vPos;                // 0x00..0x0b
    int m_pad0C[3];               // 0x0c..0x17
    Vector m_vVel;                // 0x18..0x23
    Vector m_vAccel;              // 0x24..0x2f
    int m_pad30[6];               // 0x30..0x47
    unsigned char m_bPad48;       // 0x48
    unsigned char m_nState;       // 0x49
    unsigned short m_wPad4A;      // 0x4a
    int m_nPad4C;                 // 0x4c
    int m_bUseFixedSpeed;         // 0x50
    int m_pad54[7];               // 0x54..0x6f
    CFlockParams* m_pParams;      // 0x70

    Vector CalcStopForce(int nFlag);                                                             // 0x4d4d20
    Vector CalcWanderForce();                                                                    // 0x4d4de0
    Vector CalcFlockForce(Vector vFlockCenter, Vector vFlockVel);                                // 0x4d48d0
    Vector CalcSeparationForce(int nParamA, int nParamB);                                        // 0x4d4b20
    Vector CalcAvoidForce(int nFlag);                                                            // 0x4d6470
    Vector CalcBoundsForce(Vector vAnchorPos, float fRadius, CFlockOwner* pOwner, int nFlag);    // 0x4d6340
    void SetOrientation(Vector vDir);                                                            // 0x4d42e0
    void UpdateAnimation(float fDeltaTime, int nOwnerFlags);                                     // 0x4d4650

    Vector UpdateSteering(Vector vAnchorPos, float fRadius, Vector vFlockCenter, int nParamA, int nParamB, bool bActive, float fDeltaTime, CFlockOwner* pOwner, Vector vFlockVel);
};

Vector CFlockBoid::UpdateSteering(Vector vAnchorPos, float fRadius, Vector vFlockCenter, int nParamA, int nParamB, bool bActive, float fDeltaTime, CFlockOwner* pOwner, Vector vFlockVel) {
    Vector vAvoid(0.0f, 0.0f, 0.0f);
    Vector vBounds(0.0f, 0.0f, 0.0f);

    switch (m_nState) {
    case 6:
        if (bActive) {
            m_vAccel = CalcStopForce(0);
        }
        break;
    case 3:
        if (bActive) {
            m_vAccel = CalcWanderForce() * 0.6f;
            m_vAccel += CalcFlockForce(vFlockCenter, vFlockVel) * 0.2f;
        }
        break;
    case 2:
        if (bActive) {
            if (rand() % 10000 < 25 && m_nState != 6) {
                m_vAccel = CalcStopForce(0);
            } else {
                m_vAccel += CalcWanderForce() * 0.3f;
                m_vAccel += CalcSeparationForce(nParamA, nParamB) * 0.3f;
                m_vAccel += CalcFlockForce(vFlockCenter, vFlockVel) * 0.2f;
                m_vAccel += CalcAvoidForce(0) * 0.1f;
                m_vAccel += CalcBoundsForce(vAnchorPos, fRadius * 0.75f, pOwner, 0) * 0.1f;
            }
        } else {
            vAvoid = CalcAvoidForce(0);
            vBounds = CalcBoundsForce(vAnchorPos, fRadius, pOwner, 0);
            if (!VectorEquals(vAvoid, Vector(0.0f, 0.0f, 0.0f))) {
                m_vAccel += vAvoid;
            } else if (!VectorEquals(vBounds, Vector(0.0f, 0.0f, 0.0f))) {
                AddInPlace(m_vAccel, VectorScale(CalcBoundsForce(vAnchorPos, fRadius, pOwner, 0), 0.2f));
            }
        }
        break;
    }

    if (VectorMagnitude(m_vAccel) > g_fBoidMaxAccel) {
        float fMax = g_fBoidMaxAccel;
        m_vAccel = fMax * VectorNormalize(m_vAccel);
    }

    {
        Vector vDelta = VectorDivide(Vector(m_vAccel), g_fBoidStepDiv);
        m_vVel += vDelta;
    }

    if (m_pParams != 0 && ExceedsSpeed(m_vVel, g_pAppManager->m_fFrameTime, m_pParams->m_fMaxSpeed) && m_bUseFixedSpeed == 0) {
        float fDt = g_pAppManager->m_fFrameTime;
        float fMaxSpd = m_pParams->m_fMaxSpeed;
        m_vVel = (fMaxSpd * VectorNormalize(m_vVel)) * fDt;
    } else if (m_pParams != 0 && m_bUseFixedSpeed != 0) {
        float fDt = g_pAppManager->m_fFrameTime;
        float fFixedSpd = m_pParams->m_fFixedSpeed;
        m_vVel = (fFixedSpd * VectorNormalize(m_vVel)) * fDt;
    }

    CSweepHitInfo sweepInfo;
    if (g_pAppManager->m_pClientApp->GetArea()->GetWalkMesh() != 0) {
        Vector vNext = m_vVel + m_vPos;
        int nFace = g_pAppManager->m_pClientApp->GetArea()->GetWalkMesh()->FindFaceAtPoint(vNext.x, vNext.y, 0);
        if (nFace != -1) {
            int nType = g_pAppManager->m_pClientApp->GetArea()->m_walkMesh.m_pFaceTypes[nFace];
            if (nType != 0xfe && nType != 0xff) {
                m_vPos += m_vVel;
                goto done_move;
            }
        }
    }
    m_vVel = CalcStopForce(0);

done_move:
    if (VectorMagnitude(m_vVel) > g_fBoidMinSpeed) {
        SetOrientation(m_vVel);
    }

    UpdateAnimation(fDeltaTime, pOwner->m_nOwnerFlags);
    return m_vAccel;
}
