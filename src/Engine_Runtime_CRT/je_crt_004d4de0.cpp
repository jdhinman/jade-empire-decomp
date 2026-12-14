// Function: je_crt_004d4de0
// Address:  0x004d4de0 (499 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:17:28.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d4de0
/*
 * Notes:
 * CFollowSteering::ComputeSteeringForce (0x004d4de0, 499 B) computes the 2D planar steering velocity vector for an AI/flocking follower agent navigating toward an active waypoint while reacting to player proximity.
 * 
 * Struct layout & fields:
 * - `CFollowSteering` (`this` in `esi`): `m_vPos` (+0x00, `CVector`), `m_vTargetPos` (+0x0c, `CVector`), `m_vDesiredVel` (+0x18, `CVector`), `m_vDefaultForce` (+0x3c, `CVector`), `m_nState` (+0x49, `uint8`, 1 = active/seek, 3 = arrived/dwell), `m_fStateTimer` (+0x4c, `float`), and `m_pWaypoint` (+0x5c, `CWaypoint*`, with arrival radius `m_fRadius` at +0x10).
 * - Globals: `g_pWorld` (`0x76c924`, `m_fDeltaTime` at +0x24, `m_pPlayerMgr` at +0xa0), `g_fArrivalScale` (`0x75b45c`, default 0.06f), and `g_fPlayerDistThreshold` (`0x75b464`, default 2.0f).
 * 
 * Algorithm & side effects:
 * 1. Initializes `vResult = (0, 0, 0)`. If `m_pWaypoint == NULL`, immediately returns `m_vDefaultForce` by value.
 * 2. Computes `vToTarget = m_vTargetPos - m_vPos` and `fDist = VectorLength(&vToTarget)`.
 * 3. Updates the arrival dwell state machine: if `fDist < m_fRadius && m_nState != 3`, transitions `m_nState = 3` and resets `m_fStateTimer = 1.0f`; otherwise if `m_nState == 3 && m_fStateTimer <= 0.0f`, transitions back to `m_nState = 1` with `m_fStateTimer = 0.0f`.
 * 4. If `m_fStateTimer > 0.0f`, decrements it by `g_pWorld->m_fDeltaTime`.
 * 5. Queries `g_pWorld->m_pPlayerMgr->GetPlayer()->m_vPos`; if the Euclidean distance to `m_vPos` is below `g_fPlayerDistThreshold` (2.0f), forces `m_nState = 1`.
 * 6. If `fDist > m_fRadius`, normalizes `vToTarget` via `VectorNormalize` and scales it by `g_fArrivalScale * (fDist / m_fRadius)`; otherwise adds `m_vDesiredVel` into `vResult`. Finally zeroes `vResult.z` to constrain movement to the XY plane and returns `vResult`.
 * 
 * Codegen notes:
 * Assigning `vToTarget = m_vTargetPos - m_vPos` after default construction reproduces the temp-to-local copy at `[esp+0x1c]` -> `[esp+0x28]`, while passing `g_pWorld->m_pPlayerMgr->GetPlayer()->m_vPos - m_vPos` inline without a named `CActor*` local triggers MSVC 7.1's `z, y, x` FPU load scheduling and shares the single 12-byte temp slot across all three vector temporaries (`sub esp, 0x30`).
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CVector operator*(float fScale) const {
        return CVector(x * fScale, y * fScale, z * fScale);
    }

    void Add(const CVector* pOther);
};

extern "C" float VectorLength(const CVector* pVec);
extern "C" CVector VectorNormalize(const CVector* pIn);

struct CWaypoint {
    unsigned char m_pad00[0x10];
    float m_fRadius; // +0x10
};

struct CActor {
    unsigned char m_pad00[0x44];
    CVector m_vPos; // +0x44
};

struct CPlayerManager {
    CActor* GetPlayer();
};

struct CGameWorld {
    unsigned char m_pad00[0x24];
    float m_fDeltaTime;             // +0x24
    unsigned char m_pad28[0x78];
    CPlayerManager* m_pPlayerMgr;   // +0xa0
};

extern CGameWorld* g_pWorld;
extern float g_fArrivalScale;
extern float g_fPlayerDistThreshold;

struct CFollowSteering {
    CVector m_vPos;                 // +0x00
    CVector m_vTargetPos;           // +0x0c
    CVector m_vDesiredVel;          // +0x18
    unsigned char m_pad24[0x18];
    CVector m_vDefaultForce;        // +0x3c
    unsigned char m_pad48;          // +0x48
    unsigned char m_nState;         // +0x49
    unsigned char m_pad4a[2];
    float m_fStateTimer;            // +0x4c
    unsigned char m_pad50[0xc];
    CWaypoint* m_pWaypoint;         // +0x5c

    CVector ComputeSteeringForce();
};

CVector CFollowSteering::ComputeSteeringForce() {
    CVector vResult(0.0f, 0.0f, 0.0f);

    if (m_pWaypoint == 0) {
        return m_vDefaultForce;
    }

    CVector vToTarget;
    vToTarget = m_vTargetPos - m_vPos;
    float fDist = VectorLength(&vToTarget);

    if (fDist < m_pWaypoint->m_fRadius && m_nState != 3) {
        m_nState = 3;
        m_fStateTimer = 1.0f;
    } else if (m_nState == 3 && m_fStateTimer <= 0.0f) {
        m_nState = 1;
        m_fStateTimer = 0.0f;
    }

    if (m_fStateTimer > 0.0f) {
        m_fStateTimer -= g_pWorld->m_fDeltaTime;
    }

    if (VectorLength(&(g_pWorld->m_pPlayerMgr->GetPlayer()->m_vPos - m_vPos)) < g_fPlayerDistThreshold) {
        m_nState = 1;
    }

    if (fDist > m_pWaypoint->m_fRadius) {
        float fRadius = m_pWaypoint->m_fRadius;
        float fScale = g_fArrivalScale;
        vResult = (VectorNormalize(&vToTarget) * fScale) * (fDist / fRadius);
    } else {
        vResult.Add(&m_vDesiredVel);
    }

    vResult.z = 0.0f;
    return vResult;
}
