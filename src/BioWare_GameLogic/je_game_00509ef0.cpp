// Function: je_game_00509ef0
// Address:  0x00509ef0 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:29:45.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509ef0
/*
 * Notes:
 * Effect list handler for distance-based creature teleportation (CGameEffectListHandler::OnEffectApplied_Teleport). Checks whether a creature target is in state 0x2f (clearing it if so) or, when outside restricted combat mode, teleports the creature to the effect's target object if the squared distance exceeds the 2DA "TeleportDistance" threshold.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): CGameEffectListHandler*.
 * - `pTarget` ([esp+0x2c]): CGameObject* target; AsCreature() at vtable +0x18 returns CCreature* (m_vPosition at +0x44, SetPosition at vtable +0x58).
 * - `pEffect` ([esp+0x34]): CGameEffect* effect (2DA row at +0xd8, target object ID via GetObjectID(0)).
 * - Returns: int from global g_nEffectResultOK (1), callee-cleaned via `ret 0x8`.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pTarget, pTarget->AsCreature(), and pEffect are non-null.
 * 2. If pCreature->HasState(0x2f) is true, calls ClearState(0x2f, 0, -1, 2.0f).
 * 3. Otherwise checks g_pGameEngine->m_pModule->m_nCombatMode (offset 0x1ec) == 0 (unsigned `<= 0`), resolves pDestObj via GetObjectByID(pEffect->GetObjectID(0)), and queries 2DA table 0x40 column "TeleportDistance" at pEffect->GetRow() into fMaxDist.
 * 4. Computes vDelta = pDestObj->GetTransform()->m_vPosition - pCreature->m_vPosition (GetTransform at vtable +0x74, position at +0x4). If vDelta.x^2 + vDelta.y^2 + vDelta.z^2 > fMaxDist^2, calls pCreature->SetPosition(pDestObj->GetTransform()->m_vPosition, 1).
 * 
 * Compiler Codegen:
 * Uses lazy pushes for EBX/EDI, single-state SEH around the scoped CExoString12("TeleportDistance"), inline Get2DAManager()/GetRow() getters for exact EAX/ECX/EDX register coloring, and x87 `fcompp; fnstsw ax; test ah, 0x5; jp` for the `>` distance comparison.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
};

struct CExoString12 {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
    CExoString12(const char* szText);
    ~CExoString12();
};

extern "C" void VectorSub(CVector* pOut, const CVector& a, const CVector& b);

struct CTransform {
    uint32_t m_nAreaId;
    CVector m_vPosition; // 0x4
};

class CCreature {
public:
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void SetPosition(const CVector& vPos, int bFlag); // 0x58

    unsigned char m_pad4[0x40];
    CVector m_vPosition; // 0x44

    int HasState(int nState);
    void ClearState(int nState, int nArg1, int nArg2, float fArg3);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CCreature* AsCreature(); // 0x18
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual CTransform* GetTransform(); // 0x74
};

class CGameEffect {
public:
    unsigned char m_pad0[0xd8];
    int m_nRow; // 0xd8

    int GetRow() const { return m_nRow; }
    uint32_t GetObjectID(int nIndex);
};

class CGameModule {
public:
    unsigned char m_pad0[0x1ec];
    uint32_t m_nCombatMode; // 0x1ec

    CGameObject* GetObjectByID(uint32_t oid);
};

class CGameEngine {
public:
    unsigned char m_pad0[0xa0];
    CGameModule* m_pModule; // 0xa0
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, const CExoString12& sCol, float* pfOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
    C2DAManager* Get2DAManager() { return m_p2DAManager; }
};

extern CGameEngine* g_pGameEngine;
extern CRules* g_pRules;
extern int g_nEffectResultOK;

class CGameEffectListHandler {
public:
    int OnEffectApplied_Teleport(CGameObject* pTarget, CGameEffect* pEffect);
};

int CGameEffectListHandler::OnEffectApplied_Teleport(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreature = pTarget->AsCreature();
        if (pCreature->HasState(0x2f)) {
            pCreature->ClearState(0x2f, 0, -1, 2.0f);
        } else {
            CGameModule* pModule = g_pGameEngine->m_pModule;
            if (pModule->m_nCombatMode <= 0) {
                CGameObject* pDestObj = pModule->GetObjectByID(pEffect->GetObjectID(0));
                if (pDestObj != 0) {
                    CVector vDelta;
                    float fMaxDist = 0.0f;
                    {
                        CExoString12 sCol("TeleportDistance");
                        g_pRules->Get2DAManager()->Get2DA(0x40)->GetFLOATEntry(pEffect->GetRow(), sCol, &fMaxDist);
                    }
                    CTransform* pXform = pDestObj->GetTransform();
                    VectorSub(&vDelta, pXform->m_vPosition, pCreature->m_vPosition);
                    if (vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z > fMaxDist * fMaxDist) {
                        CTransform* pDestXform = pDestObj->GetTransform();
                        pCreature->SetPosition(pDestXform->m_vPosition, 1);
                    }
                }
            }
        }
    }

    return g_nEffectResultOK;
}
