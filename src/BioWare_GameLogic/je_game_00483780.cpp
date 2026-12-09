// Function: je_game_00483780
// Address:  0x00483780 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:35.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483780
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetFaction implements the NWScript faction query VM command handler (covering both standard and general faction lookups via `nCommandID == 0x2C9`), popping an object ID, reading its faction ID, clamping out-of-range standard factions to `-1`, and pushing the result.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` (stack arg 1, `[esp+0x14]`): NWScript command opcode (`0x2C9` enforces `[0..8]` standard faction bounds).
 * - `nNumParams` (stack arg 2): parameter count (`ret 0x8`).
 * - `g_pGameApp`: global application singleton with `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`).
 * - `CGameObject`: exposes virtual `GetFaction()` at vtable `+0x7C` (slot 31) returning `CFactionInfo*` (`int m_nFactionID` at `+0x08`).
 * - Local 12-byte stack frame (`sub esp, 0xc`): `CGameObject* pObject` at `[esp+0x4]`, `uint32_t nObjectID` at `[esp+0x8]`, and `const int&` conversion temp at `[esp+0xC]`.
 * 
 * Algorithm and Side Effects:
 * 1. Pops `nObjectID` via `pVM->StackPopObject(&nObjectID)`, returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. Calls `g_pGameApp->GetObjectManager()->GetGameObject(nObjectID, &pObject)`. If the status equals `g_nObjectLookupSuccess` and `pObject->GetFaction() != 0`, sets `nFaction = pObject->GetFaction()->m_nFactionID`; otherwise sets `nFaction = 0`.
 * 3. If `nCommandID == 0x2C9` and `(nFaction < 0 || nFaction > 8)`, overwrites `nFaction = -1`.
 * 4. Pushes `nFaction` via `pVM->StackPushInteger(nFaction)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on overflow.
 * 
 * Compiler Notes:
 * Assigning `nFaction = 0` in the `else` branch (rather than pre-initializing before `GetGameObject`) keeps `nFaction` strictly in scratch register `eax`, saving only `esi` across all 53 instructions.
 */

#include "je_common.h"

extern uint8_t g_nObjectLookupSuccess;

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPushInteger(int nValue);
};

struct CFactionInfo {
    uint8_t m_pad00[0x08];
    int m_nFactionID;
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CFactionInfo* GetFaction(); // +0x7C (slot 31)
};

struct CObjectManager {
    uint8_t GetGameObject(const int& nObjectID, CGameObject** ppObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetFaction(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetFaction(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    uint32_t nObjectID;

    if (!pVM->StackPopObject(&nObjectID)) {
        return -100;
    }

    CGameObject* pObject;
    int nFaction;
    if (g_pGameApp->GetObjectManager()->GetGameObject(nObjectID, &pObject) == g_nObjectLookupSuccess &&
        pObject->GetFaction() != 0) {
        nFaction = pObject->GetFaction()->m_nFactionID;
    } else {
        nFaction = 0;
    }

    if (nCommandID == 0x2C9 && (nFaction < 0 || nFaction > 8)) {
        nFaction = -1;
    }

    return pVM->StackPushInteger(nFaction) ? 0 : -99;
}
