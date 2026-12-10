// Function: je_crt_00413ea0
// Address:  0x00413ea0 (562 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:36:13.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00413ea0
/*
 * Notes:
 * CCombatCamera::ComputeZoomAngle(int bUsePlayerTarget) computes a distance-mapped angular value (clamped to [1.0, 90.0] degrees) used by the Jade Empire combat/dialog camera controller.
 * 
 * Parameters and key structures:
 * - `this` (CCombatCamera): holds two tracked game object pointers m_pSubjectA (+0x40) and m_pSubjectB (+0x44), and a CCameraTransform* m_pTransform (+0xc4) containing m_vEyePos (+0x20) and m_vTargetPos (+0x2c) plus GetObjectPos(CGameObject*, int).
 * - `bUsePlayerTarget`: selects whether distance is computed from the active player and their combat target (non-zero) or from the camera's tracked subject pair / eye-to-target baseline (zero).
 * - `g_pClientApp->GetServerApp()` (+0xa0) resolves the CServerExoApp for GetPlayer() and GetObjectById(const CObjectId&); player combat target state lives at CPlayerObject +0x58c and compares against g_oidInvalid (0xffffffff).
 * 
 * Algorithm and edge cases:
 * 1. Initializes fallback distance fDist = 12.0f (which maps to 90.0 - 12 * (89/12) = 1.0 degree).
 * 2. When bUsePlayerTarget == 0: if both m_pSubjectA and m_pSubjectB are non-null and either casts via virtual AsCreature() (+0x18) to a creature with state flag 7 set, computes VectorLength(GetObjectPos(m_pSubjectA, 0) - GetObjectPos(m_pSubjectB, 0)); otherwise falls back to VectorLength(GetEyePos() - GetTargetPos()).
 * 3. When bUsePlayerTarget != 0: queries the active player and fetches their combat target ID via GetTargetId(&oidTarget). If valid (!= g_oidInvalid), re-queries GetTargetId(&oidTarget), resolves the target object, and if non-null computes VectorLength(GetObjectPos(pPlayer, 0) - GetObjectPos(pTarget, 0)). If player, ID, or object is missing, fDist remains 12.0f.
 * 4. Maps distance linearly via fAngle = 90.0f - fDist * (89.0f / 12.0f), clamping !(fAngle < 90.0f) to 90.0f and !(fAngle > 1.0f) to 1.0f.
 * 
 * Codegen notes:
 * - Non-SEH leaf-style frame (sub esp, 0x28) with shrink-wrapped ebx only in the player-target branch.
 * - Reusing a single CObjectId oidTarget allows MSVC 7.1 to pack it into the dead incoming parameter slot [esp+0x38], and the inline GetServerApp() getter aligns the scratch register allocation for the global load.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" float __cdecl VectorLength(const CVector& v);

class CObjectId {
public:
    unsigned int m_nId;

    CObjectId() {}
    bool operator!=(const CObjectId& other) const {
        return m_nId != other.m_nId;
    }
};

extern CObjectId g_oidInvalid;

class CGameCreature {
public:
    int HasState(int nState);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameCreature* AsCreature(); // +0x18
};

class CCombatTargetInfo {
public:
    void GetTargetId(CObjectId* pOut);
};

class CPlayerObject : public CGameObject {
public:
    int m_nObjectPad[354];
    CCombatTargetInfo m_combatTarget; // +0x58c
};

class CServerExoApp {
public:
    CPlayerObject* GetPlayer();
    CGameObject* GetObjectById(const CObjectId& oid);
};

struct CClientExoAppInternal {
    int m_nReserved[40];
    CServerExoApp* m_pServerApp; // +0xa0
    CServerExoApp* GetServerApp() { return m_pServerApp; }
};

extern CClientExoAppInternal* g_pClientApp;

class CCameraTransform {
public:
    int m_nReserved[8];
    CVector m_vEyePos;    // +0x20
    CVector m_vTargetPos; // +0x2c

    CVector GetEyePos() const { return m_vEyePos; }
    CVector GetTargetPos() const { return m_vTargetPos; }
    CVector GetObjectPos(CGameObject* pObj, int bFlag);
};

class CCombatCamera {
public:
    int m_nReserved[16];
    CGameObject* m_pSubjectA;      // +0x40
    CGameObject* m_pSubjectB;      // +0x44
    int m_nCameraPad[31];
    CCameraTransform* m_pTransform; // +0xc4

    float ComputeZoomAngle(int bUsePlayerTarget);
};

float CCombatCamera::ComputeZoomAngle(int bUsePlayerTarget) {
    float fDist = 12.0f;

    if (!bUsePlayerTarget) {
        if (m_pSubjectA && m_pSubjectB &&
            ((m_pSubjectA->AsCreature() && m_pSubjectA->AsCreature()->HasState(7)) ||
             (m_pSubjectB->AsCreature() && m_pSubjectB->AsCreature()->HasState(7)))) {
            fDist = VectorLength(m_pTransform->GetObjectPos(m_pSubjectA, 0) -
                                 m_pTransform->GetObjectPos(m_pSubjectB, 0));
        } else {
            fDist = VectorLength(m_pTransform->GetEyePos() - m_pTransform->GetTargetPos());
        }
    } else {
        CPlayerObject* pPlayer = g_pClientApp->GetServerApp()->GetPlayer();
        if (pPlayer) {
            CObjectId oidTarget;
            pPlayer->m_combatTarget.GetTargetId(&oidTarget);
            if (oidTarget != g_oidInvalid) {
                pPlayer->m_combatTarget.GetTargetId(&oidTarget);
                CGameObject* pTarget = g_pClientApp->GetServerApp()->GetObjectById(oidTarget);
                if (pTarget) {
                    fDist = VectorLength(m_pTransform->GetObjectPos(pPlayer, 0) -
                                         m_pTransform->GetObjectPos(pTarget, 0));
                }
            }
        }
    }

    float fAngle = 90.0f - (fDist * (89.0f / 12.0f));
    if (!(fAngle < 90.0f)) return 90.0f;
    if (!(fAngle > 1.0f)) return 1.0f;
    return fAngle;
}
