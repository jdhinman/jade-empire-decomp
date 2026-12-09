// Function: je_game_00491950
// Address:  0x00491950 (1507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:33:14.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491950
/*
 * Notes:
 * CNWScriptCommands::ExecuteCommandCombatEvade (0x00491950, 1,507 B) is an NWScript virtual machine command handler in the combat movement/evasion scripting subsystem (__thiscall, 2 integer stack args nCommandId and nParameters, ret 0x8).
 * 
 * Parameters & Key Offsets:
 * - Pops 4 mandatory arguments from g_pAppManager->m_pVirtualMachine (+0x9c): oidCreature (object), oidTarget (object), nDirection (int), and fDistance (float). If nParameters > 4, pops optional nEvadeParam (int, default -1); if nParameters > 5, pops optional vTargetPos (CVector, default (0,0,0)).
 * - Resolves pCreature via g_pAppManager->GetObjectArray()->GetGameObject(CGameObjectId(oidCreature)) (+0xa0).
 * - Key CGameCreature fields: m_vPosition (+0x44), m_vOrientation (+0x50), m_pEffectManager (+0x358), m_pCombatData (+0x588), m_pCombatAI (+0x620), m_nEvadeActive (+0x668), and virtual slot +0x28 (IsAlive).
 * - Key CCombatAI fields: m_pActionQueue (+0x80), m_nEvadeFlag (+0xd8), m_nEvadeParam (+0xf4).
 * 
 * Algorithm & Side Effects:
 * - Returns -100 on any VM StackPop failure.
 * - When pCreature is valid, has non-null m_pCombatData, and is in combat (0x46f0e0) or alive (vtable+0x28):
 *   1. Calls SetCombatTarget(CGameObjectId(oidCreature), CGameObjectId(oidTarget), 0), cancels active combat action type 1 if present, and clears active style effects if present.
 *   2. If vTargetPos != (0,0,0): copies creature position, computes nDirection via ComputeEvadeDirection(vTargetPos, m_vOrientation, 0) when nDirection < 0, builds normalized 2D vector vToTarget, selects vEvadeDir via a 4-entry switch jump table (0 = vTargetPos - vCreaturePos, 1 = vCreaturePos - vTargetPos, 2 = CrossProduct(g_vUpAxis, vToTarget) * -1.0f, 3 = CrossProduct(g_vUpAxis, vToTarget)), zeroes vEvadeDir.z and normalizes, sets facing (speed 360.0f) and updates orientation, sets m_nEvadeFlag = 1, zeroes Z on both positions, and recomputes fDistance = VectorLength(vCreaturePos - vTargetPos).
 *   3. Otherwise clamps invalid nDirection (<0 or >3) to 0 and faces pTarget if resolved.
 *   4. Clears the combat action queue, dispatches EvadeForward (0), EvadeBackward (1), EvadeSide(fDistance, 1) (2), or EvadeSide(fDistance, 0) (default), sets m_nEvadeActive = 1 and m_nEvadeParam = nEvadeParam, and returns 0.
 * 
 * Compiler Codegen Notes:
 * - Passing CGameObjectId (4-byte struct with explicit copy/converting constructors) by value reproduces MSVC 7.1's `push ecx; mov eax, esp; mov [eax], reg` in-place construction idiom for SetCombatTarget.
 * - Inline GetObjectArray() and GetCombatAI() getters cause MSVC 7.1 to load receiver pointers into ecx before evaluating arguments, preserving `push ebx` and all 0x6c-frame stack slot offsets.
 * - Loading pVM before initializing nEvadeParam, vTargetPos, and vEvadeDir matches the exact prologue instruction schedule.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
};

inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" int VectorNotEqual(const CVector& a, const CVector& b);
extern "C" CVector CrossProduct(const CVector& a, const CVector& b);
extern "C" CVector ScaleVector(const CVector& v, float fScale);
extern "C" float VectorLength(const CVector& v);

extern const CVector g_vUpAxis;

struct CGameObjectId {
    unsigned long m_nId;
    CGameObjectId() {}
    CGameObjectId(unsigned long nId) : m_nId(nId) {}
    CGameObjectId(const CGameObjectId& other) : m_nId(other.m_nId) {}
};

struct CCombatActionQueue {
    void ClearQueue();
};

struct CCombatAI {
    unsigned char m_pad00[0x80];
    CCombatActionQueue* m_pActionQueue; // +0x80
    unsigned char m_pad84[0x54];
    int m_nEvadeFlag;                   // +0xd8
    unsigned char m_padDc[0x18];
    int m_nEvadeParam;                  // +0xf4

    void SetCombatTarget(CGameObjectId oidSelf, CGameObjectId oidTarget, int nFlag);
    int HasActiveAction(int nType);
    void CancelAction();
    int ComputeEvadeDirection(CVector vTargetPos, CVector vOrient, int nFlag);
    void EvadeForward(float fDist);
    void EvadeBackward(float fDist);
    void EvadeSide(float fDist, int nSide);
};

struct CStyleEffectManager {
    int HasActiveEffects();
    void ClearStyleEffects(int nParam1, int nParam2);
};

struct CGameCreature {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsAlive(); // +0x28 (slot 10)

    unsigned char m_pad004[0x40];
    CVector m_vPosition;                  // +0x44
    CVector m_vOrientation;               // +0x50
    unsigned char m_pad05c[0x2fc];
    CStyleEffectManager* m_pEffectManager;// +0x358
    unsigned char m_pad35c[0x22c];
    void* m_pCombatData;                  // +0x588
    unsigned char m_pad58c[0x94];
    CCombatAI* m_pCombatAI;               // +0x620
    unsigned char m_pad624[0x44];
    int m_nEvadeActive;                   // +0x668

    CCombatAI* GetCombatAI() { return m_pCombatAI; }
    int IsInCombat();
    void SetFacingDirection(CVector vDir, int bImmediate, int nFlag, float fSpeed);
    void UpdateOrientation(const CVector* pDir);
    void FaceObject(CGameCreature* pTarget, int bImmediate, int nFlag);
};

struct CVirtualMachine {
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pValue);
    int StackPopFloat(float* pValue);
    int StackPopVector(CVector* pValue);
};

struct CGameObjectArray {
    CGameCreature* GetGameObject(const CGameObjectId& rId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;  // +0x9c
    CGameObjectArray* m_pObjectArray;    // +0xa0

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

struct CNWScriptCommands {
    int ExecuteCommandCombatEvade(int nCommandId, int nParameters);
};

int CNWScriptCommands::ExecuteCommandCombatEvade(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    unsigned long oidTarget;
    int nDirection;
    float fDistance;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nEvadeParam = -1;
    CVector vTargetPos(0.0f, 0.0f, 0.0f);
    CVector vEvadeDir(0.0f, 0.0f, 0.0f);
    if (!pVM->StackPopObject(&oidCreature) ||
        !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nDirection) ||
        !pVM->StackPopFloat(&fDistance))
    {
        return -100;
    }

    if (nParameters > 4) {
        if (!pVM->StackPopInteger(&nEvadeParam)) {
            return -100;
        }
        if (nParameters > 5) {
            if (!pVM->StackPopVector(&vTargetPos)) {
                return -100;
            }
        }
    }

    CGameCreature* pCreature = g_pAppManager->GetObjectArray()->GetGameObject(CGameObjectId(oidCreature));
    if (pCreature != 0 && pCreature->m_pCombatData != 0 && (pCreature->IsInCombat() || pCreature->IsAlive())) {
        pCreature->GetCombatAI()->SetCombatTarget(CGameObjectId(oidCreature), CGameObjectId(oidTarget), 0);
        if (pCreature->GetCombatAI()->HasActiveAction(1)) {
            pCreature->GetCombatAI()->CancelAction();
        }
        if (pCreature->m_pEffectManager->HasActiveEffects()) {
            pCreature->m_pEffectManager->ClearStyleEffects(0, 0);
        }

        if (VectorNotEqual(vTargetPos, CVector(0.0f, 0.0f, 0.0f))) {
            CVector vCreaturePos = pCreature->m_vPosition;
            if (nDirection < 0) {
                nDirection = pCreature->GetCombatAI()->ComputeEvadeDirection(vTargetPos, pCreature->m_vOrientation, 0);
            }

            CVector vToTarget;
            vToTarget.x = vTargetPos.x - vCreaturePos.x;
            vToTarget.y = vTargetPos.y - vCreaturePos.y;
            vToTarget.z = 0.0f;
            vToTarget.Normalize();

            switch (nDirection) {
            case 0:
                vEvadeDir = vTargetPos - vCreaturePos;
                break;
            case 1:
                vEvadeDir = vCreaturePos - vTargetPos;
                break;
            case 2:
                vEvadeDir = ScaleVector(CrossProduct(g_vUpAxis, vToTarget), -1.0f);
                break;
            case 3:
                vEvadeDir = CrossProduct(g_vUpAxis, vToTarget);
                break;
            }

            vEvadeDir.z = 0.0f;
            vEvadeDir.Normalize();

            pCreature->SetFacingDirection(vEvadeDir, 1, 0, 360.0f);
            pCreature->UpdateOrientation(&vEvadeDir);
            pCreature->GetCombatAI()->m_nEvadeFlag = 1;

            vCreaturePos.z = 0.0f;
            vTargetPos.z = 0.0f;
            fDistance = VectorLength(vCreaturePos - vTargetPos);
        } else {
            if (nDirection < 0 || nDirection > 3) {
                nDirection = 0;
            }
            CGameCreature* pTarget = g_pAppManager->GetObjectArray()->GetGameObject(CGameObjectId(oidTarget));
            if (pTarget != 0) {
                pCreature->FaceObject(pTarget, 1, 0);
            }
        }

        pCreature->GetCombatAI()->m_pActionQueue->ClearQueue();

        switch (nDirection) {
        case 0:
            pCreature->GetCombatAI()->EvadeForward(fDistance);
            break;
        case 1:
            pCreature->GetCombatAI()->EvadeBackward(fDistance);
            break;
        case 2:
            pCreature->GetCombatAI()->EvadeSide(fDistance, 1);
            break;
        default:
            pCreature->GetCombatAI()->EvadeSide(fDistance, 0);
            break;
        }

        pCreature->m_nEvadeActive = 1;
        pCreature->GetCombatAI()->m_nEvadeParam = nEvadeParam;
    }

    return 0;
}
