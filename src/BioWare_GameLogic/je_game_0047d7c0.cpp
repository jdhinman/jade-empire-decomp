// Function: je_game_0047d7c0
// Address:  0x0047d7c0 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:44:33.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d7c0
/*
 * Notes:
 * NWScript virtual machine command handler implementing ApplyEffectToObject (BioWare_GameLogic.cpp / CNWVirtualMachineCommands), configuring an effect's duration type and duration before applying it to the target object or destroying it if the target is invalid.
 * 
 * Parameters and Globals (CNWVirtualMachineCommands::ExecuteCommandApplyEffectToObject, __thiscall, ret 0x8):
 * - nCommandId (int, unused), nNumParams (int, unused).
 * - Pops four arguments from CVirtualMachine (g_pApp->m_pVirtualMachine at +0x9c): oidTarget (StackPopObject 0x00694ca0), nDurationType (StackPopInteger 0x006948f0), pEffectRaw (StackPopEngineStructure(0) 0x00694bd0), and fDuration (StackPopFloat 0x00694970).
 * - CGameEffect: +0x8 uint16_t m_nType, +0xa uint16_t m_nSubType (low 3 bits encode duration type), +0xc float m_fDuration, destructor ~CGameEffect() at 0x0050f7d0.
 * 
 * Algorithm and Side Effects:
 * - Returns -100 (0xffffff9c) if any of the four VM stack pops fails.
 * - Unless pEffect->m_nType is 0x15 or 0x4, updates the low 3 bits of m_nSubType with nDurationType via (m_nSubType & 0xfff8) | nDurationType.
 * - Sets pEffect->m_fDuration = fDuration and resolves pTarget via g_pApp->GetGameSession()->GetObjectByID (0x004611b0).
 * - If pTarget is non-null, calls pTarget->ApplyEffect(pEffect, 0, 0) (0x004c4eb0); otherwise deletes pEffect (~CGameEffect + operator delete 0x006b2306). Returns 0.
 * 
 * Compiler Codegen Notes:
 * - Popping into void* pEffectRaw and casting to a non-address-taken CGameEffect* pEffect lets MSVC 7.1 (/O2) keep pEffect in ESI and omit the redundant null check before delete, while g_pApp->GetGameSession() aligns the EDX/EAX scratch phase on GetObjectByID.
 */

struct CObjectID {
    uint32_t m_nID;
};

struct CGameEffect {
    unsigned char m_pad00[0x8];
    uint16_t m_nType;     // +0x8
    uint16_t m_nSubType;  // +0xa
    float m_fDuration;    // +0xc

    ~CGameEffect();
};

struct CNWSObject {
    void ApplyEffect(CGameEffect* pEffect, int bLoading, int bImmediate);
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutObjectID);
    int StackPopInteger(int* pOutInt);
    int StackPopEngineStructure(int nStructType, void** ppOutStruct);
    int StackPopFloat(float* pOutFloat);
};

struct CGameSession {
    CNWSObject* GetObjectByID(const CObjectID& rID);
};

struct CGameApplication {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CGameSession* m_pGameSession;       // +0xa0

    CGameSession* GetGameSession() { return m_pGameSession; }
};

extern CGameApplication* g_pApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandApplyEffectToObject(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandApplyEffectToObject(int nCommandId, int nNumParams)
{
    CVirtualMachine* pVM = g_pApp->m_pVirtualMachine;
    uint32_t oidTarget;
    int nDurationType;
    void* pEffectRaw;
    float fDuration;

    if (!pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopInteger(&nDurationType) ||
        !pVM->StackPopEngineStructure(0, &pEffectRaw) ||
        !pVM->StackPopFloat(&fDuration)) {
        return -100;
    }

    CGameEffect* pEffect = (CGameEffect*)pEffectRaw;
    if (pEffect->m_nType != 0x15 && pEffect->m_nType != 0x4) {
        pEffect->m_nSubType = (uint16_t)((pEffect->m_nSubType & 0xfff8) | nDurationType);
    }
    pEffect->m_fDuration = fDuration;

    CObjectID cTargetId;
    cTargetId.m_nID = oidTarget;
    CNWSObject* pTarget = g_pApp->GetGameSession()->GetObjectByID(cTargetId);
    if (pTarget != 0) {
        pTarget->ApplyEffect(pEffect, 0, 0);
    } else {
        delete pEffect;
    }

    return 0;
}
