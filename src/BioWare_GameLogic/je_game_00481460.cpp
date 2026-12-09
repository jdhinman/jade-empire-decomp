// Function: je_game_00481460
// Address:  0x00481460 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:17:32.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481460
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCreatureStat (0x00481460, 204 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine that queries one of three integer stat values (indexed 0, 1, or 2) from a target object's stats interface and pushes the result onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused because operands come from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop oidTarget (StackPopObject, 0x00694ca0) and nStatIndex (StackPopInteger, 0x006948f0), pushing the integer result via StackPushInteger (0x00694940).
 * - Resolves oidTarget via g_pGameApp->m_pServer (+0xa0)->GetGameObject(const CObjectID&) (0x00461950), then casts via CGameObject::AsCreatureStats() (vtable slot 10, +0x28).
 * - Dispatches index 0 -> 0x00423de0, index 1 -> 0x00423e00, index 2 -> 0x00423e20.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and sequentially pops oidTarget and nStatIndex; returns -100 if either pop fails.
 * 2. Resolves pObj; if pObj and pObj->AsCreatureStats() are non-null, invokes the getter corresponding to nStatIndex (0, 1, or 2) and stores the returned integer in nResult (leaving 0 for out-of-range indices).
 * 3. Pushes nResult onto the VM stack, returning 0 on success or -99 on push failure.
 * 
 * Codegen Notes:
 * Declaring `nStatIndex` before `oidTarget` matches the 0x0c-byte stack layout (`[esp+0x8] = oidTarget`, `[esp+0xc] = CObjectID temp`, `[esp+0x10] = nStatIndex`), and splitting the two `StackPop*` checks keeps the merged `return -100` block inline right after `StackPopObject`.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CCreatureStats {
    int GetPrimaryStat();
    int GetSecondaryStat();
    int GetTertiaryStat();
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual CCreatureStats* AsCreatureStats(); // +0x28 (slot 10)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPopInteger(int* pOut);
    int StackPushInteger(int nValue);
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
    int ExecuteCommandGetCreatureStat(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCreatureStat(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    int nResult = 0;
    int nStatIndex;
    uint32_t oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStatIndex)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0 && pObj->AsCreatureStats() != 0) {
        if (nStatIndex == 0) {
            nResult = pObj->AsCreatureStats()->GetPrimaryStat();
        } else if (nStatIndex == 1) {
            nResult = pObj->AsCreatureStats()->GetSecondaryStat();
        } else if (nStatIndex == 2) {
            nResult = pObj->AsCreatureStats()->GetTertiaryStat();
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
