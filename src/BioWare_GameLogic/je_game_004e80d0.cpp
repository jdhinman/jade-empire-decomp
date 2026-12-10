// Function: je_game_004e80d0
// Address:  0x004e80d0 (327 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:26:01.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e80d0
/*
 * Notes:
 * CGameCreature::ComputeCameraFollowWeight (BioWare_GameLogic.cpp, 0x004E80D0) computes a [0.0, 1.0] blending weight controlling camera follow influence for this creature based on condition state, global camera blend timing, and proximity to the player's current combat target.
 * 
 * Parameters (__thiscall, 0 stack args):
 * - this (ECX): CGameCreature storing m_vPosition (CVector3) at offset +0x44 and m_targetTracker (CTargetTracker) at +0x58C.
 * - Returns: float weight in [0.0f, 1.0f] on x87 ST(0).
 * 
 * Algorithm:
 * 1. Initializes fWeight = 1.0f and returns 0.0f immediately if HasCondition(0x48) (0x004B81F0) is true, g_fCameraBlendTimer (0x0075B390) > 0.0f, or g_nCameraOverrideState (0x0075B38C) != 0.
 * 2. When g_fCameraBlendTimer lies in (-0.25f, 0.0f], linearly ramps fWeight = -(g_fCameraBlendTimer * 4.0f).
 * 3. Queries the player creature (g_pAppManager->m_pWorld->GetPlayerCreature(), 0x00424700), fetches its locked target ID via m_targetTracker.GetTarget() (0x0046F240), resolves the object via GetObjectById (0x00461950), and casts via virtual AsCreature (vtable +0x18).
 * 4. If a target creature exists, computes fDist = VectorMagnitude(vTargetPos - m_vPosition) (0x00402CE0, 0x005C0960). Returns 0.0f when fDist < 2.0f; when fDist is in [2.0f, 2.5f), clamps fWeight = min(fWeight, (fDist - 2.0f) * 2.0f).
 * 
 * Codegen notes:
 * Combining the three initial guards with `||` produces the shared tail return 0.0f; CAppManager::GetWorld() snaps the EDX/EAX scratch register allocation at GetObjectById; and inline ClampToMin(float&, float) plus sret CTargetTracker::GetTarget() reproduces the exact 0x20 frame layout and 100% instruction match.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CObjectId {
    uint32_t m_nId;
};

extern void __cdecl VectorSubtract(CVector3* pOut, const CVector3* pA, const CVector3* pB);
extern float __cdecl VectorMagnitude(const CVector3* pVec);

extern float g_fCameraBlendTimer;
extern int g_nCameraOverrideState;

static inline void ClampToMin(float& a, float b)
{
    if (a > b) {
        a = b;
    }
}

class CTargetTracker {
public:
    CObjectId GetTarget();
};

class CGameCreature {
public:
    uint32_t m_pad00[0x44 / 4];
    CVector3 m_vPosition;           // 0x44
    uint32_t m_pad50[(0x58C - 0x50) / 4];
    CTargetTracker m_targetTracker; // 0x58C

    int HasCondition(int nConditionId);
    float ComputeCameraFollowWeight();
};

class CGameObject {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual CGameCreature* AsCreature(); // +0x18
};

class CWorldManager {
public:
    CGameCreature* GetPlayerCreature();
    CGameObject* GetObjectById(const CObjectId* pId);
};

class CAppManager {
public:
    uint32_t m_pad00[0xA0 / 4];
    CWorldManager* m_pWorld; // 0xA0

    CWorldManager* GetWorld() { return m_pWorld; }
};

extern CAppManager* g_pAppManager;

float CGameCreature::ComputeCameraFollowWeight()
{
    float fWeight = 1.0f;
    if (HasCondition(0x48) || g_fCameraBlendTimer > 0.0f || g_nCameraOverrideState != 0) {
        return 0.0f;
    }
    if (g_fCameraBlendTimer > -0.25f) {
        fWeight = -(g_fCameraBlendTimer * 4.0f);
    }

    CGameCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    CObjectId oidTarget = pPlayer->m_targetTracker.GetTarget();
    CGameObject* pObj = g_pAppManager->GetWorld()->GetObjectById(&oidTarget);
    if (pObj != 0) {
        CGameCreature* pTarget = pObj->AsCreature();
        if (pTarget != 0) {
            CVector3 vTargetPos = pTarget->m_vPosition;
            CVector3 vDelta;
            VectorSubtract(&vDelta, &vTargetPos, &m_vPosition);
            float fDist = VectorMagnitude(&vDelta);
            if (fDist < 2.0f) {
                return 0.0f;
            }
            if (fDist < 2.5f) {
                float fDistWeight = (fDist - 2.0f) * 2.0f;
                ClampToMin(fWeight, fDistWeight);
            }
        }
    }

    return fWeight;
}
