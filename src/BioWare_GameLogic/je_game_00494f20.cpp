// Function: je_game_00494f20
// Address:  0x00494f20 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:05:40.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494f20
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetCreatureAttribute (0x00494f20, 200 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine that sets a 16-bit attribute field (+0x4f4) on a target world object and refreshes its attached combat/stats controller (+0x620).
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused because operands come from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop oidTarget (StackPopObject, 0x00694ca0) and nValue (StackPopInteger, 0x006948f0, initialized to 0).
 * - Resolves oidTarget via g_pGameApp->m_pServer (+0xa0)->GetGameObject(const CObjectID&) (0x00461950), then downcasts via CGameObject::AsWorldObject() (vtable slot 6, +0x18).
 * - Writes uint16_t CWorldObject::m_nAttributeValue (+0x4f4) via inline SetAttributeValue(uint16_t) and accesses CCombatStatsManager* m_pStatsMgr (+0x620).
 * 
 * Algorithm & Side Effects:
 * 1. Sequentially pops oidTarget and nValue; returns -100 if either pop fails.
 * 2. Resolves pObj and checks that both pObj and pObj->AsWorldObject() are non-null.
 * 3. Updates m_nAttributeValue (+0x4f4) to (uint16_t)nValue, invokes m_pStatsMgr->UpdateOwnerStats(CObjectID(oidTarget), CObjectID(0), 0) (0x00436a60), and invokes m_pStatsMgr->RefreshStats() (0x00439880). Returns 0.
 * 
 * Codegen Notes:
 * Defining a user-declared copy constructor on CObjectID triggers MSVC 7.1's `push ecx; mov eax, esp; mov [eax], ...` in-place by-value argument construction, calling an inline `SetAttributeValue(uint16_t)` hoists the load of `nValue` into `edi` before `AsWorldObject()`, and splitting the two `StackPop*` checks into separate `if` statements keeps the merged `return -100` epilogue inline.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
    CObjectID(const CObjectID& rhs) : m_nID(rhs.m_nID) {}
};

struct CCombatStatsManager {
    void UpdateOwnerStats(CObjectID oidTarget, CObjectID oidSecondary, int nFlag);
    void RefreshStats();
};

struct CWorldObject {
    uint8_t m_pad00[0x4F4];
    uint16_t m_nAttributeValue;        // +0x4F4
    uint8_t m_pad4F6[0x12A];
    CCombatStatsManager* m_pStatsMgr;  // +0x620

    void SetAttributeValue(uint16_t nVal) { m_nAttributeValue = nVal; }
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CWorldObject* AsWorldObject(); // +0x18 (slot 6)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPopInteger(int* pOut);
};

struct CGameServer {
    CGameObject* GetGameObject(const CObjectID& oidObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CGameServer* m_pServer;             // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetCreatureAttribute(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCreatureAttribute(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    uint32_t oidTarget;
    int nValue = 0;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0 && pObj->AsWorldObject() != 0) {
        pObj->AsWorldObject()->SetAttributeValue((uint16_t)nValue);
        pObj->AsWorldObject()->m_pStatsMgr->UpdateOwnerStats(CObjectID(oidTarget), CObjectID(0), 0);
        pObj->AsWorldObject()->m_pStatsMgr->RefreshStats();
    }

    return 0;
}
