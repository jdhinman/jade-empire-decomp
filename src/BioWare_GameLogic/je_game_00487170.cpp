// Function: je_game_00487170
// Address:  0x00487170 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:53:49.115Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487170
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Object & Faction Queries (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandGetFactionLeader(int nCommandId, int nNumParams) implements an NWScript command that resolves the calling script's owner object, retrieves its faction/owner subobject via virtual +0x7c, extracts the leader/target object ID at +0x58, and pushes the result onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CVirtualMachineCommands*; offset +0x08 stores unsigned long m_nCallerObjectId (OBJECT_SELF).
 * - g_pAppManager (0x76c924): +0x9c holds CVirtualMachine* (StackPushObject at 0x694cf0); +0xa0 holds CGameEngine* (GetGameObject at 0x461950).
 * - g_nObjectInvalid (0x6e832c): global OBJECT_INVALID constant (0xffffffff).
 * - CGameObject: vtable +0x7c (index 31) returns CFactionEntry*; offset +0x74 holds CFactionOwnerData* m_pOwnerData; offset +0x58 holds unsigned long m_nLeaderObjectId.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResultId to g_nObjectInvalid (0xffffffff).
 * 2. If m_nCallerObjectId != 0xffffffff, resolves pObj = GetGameObject(&nLookupId); if pObj and pObj->AsFactionHolder() are non-NULL, checks m_pOwnerData (+0x74) and sets nResultId to m_pOwnerData->m_nLeaderObjectId (+0x58) or 0xffffffff if m_pOwnerData is NULL.
 * 3. Pushes nResultId onto the NWScript VM stack via pVM->StackPushObject(nResultId).
 * 4. Returns 0 on success or -99 (0xffffff9d) on stack push failure.
 * 
 * Edge Cases & Modding Notes:
 * - Safely returns OBJECT_INVALID when invoked from an invalid/module caller or an object lacking an active faction owner subobject.
 * - Compiler codegen: using inline CAppManager getters and explicit null-branch `nResultId = 0xffffffffu` matches all 44 instructions verbatim, including branchless -99/0 return conversion.
 */

struct CFactionOwnerData {
    unsigned char m_pad00[0x58];
    unsigned long m_nLeaderObjectId;
};

struct CFactionEntry {
    unsigned char m_pad00[0x74];
    CFactionOwnerData* m_pOwnerData;
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0;
    virtual CFactionEntry* AsFactionHolder() = 0;
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned long nObjectId);
};

class CGameEngine {
public:
    CGameObject* GetGameObject(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameEngine* m_pGameEngine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;
extern unsigned long g_nObjectInvalid;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    unsigned long m_nCallerObjectId;

    int ExecuteCommandGetFactionLeader(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandGetFactionLeader(int nCommandId, int nNumParams) {
    unsigned long nResultId = g_nObjectInvalid;
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();

    if (m_nCallerObjectId != 0xffffffffu) {
        unsigned long nLookupId = m_nCallerObjectId;
        CGameObject* pObj = g_pAppManager->GetGameEngine()->GetGameObject(&nLookupId);
        if (pObj != 0 && pObj->AsFactionHolder() != 0) {
            CFactionOwnerData* pOwner = pObj->AsFactionHolder()->m_pOwnerData;
            if (pOwner != 0) {
                nResultId = pOwner->m_nLeaderObjectId;
            } else {
                nResultId = 0xffffffffu;
            }
        }
    }

    if (!pVM->StackPushObject(nResultId)) {
        return -99;
    }
    return 0;
}
