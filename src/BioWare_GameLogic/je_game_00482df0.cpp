// Function: je_game_00482df0
// Address:  0x00482df0 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:53:22.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482df0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetLocalFlag implements an NWScript virtual machine command handler that pops a slot index `[0..3]`, resolves the currently executing script object, validates that it is of object type 2 or 9, retrieves its local flag for that slot, and pushes the resulting integer back onto the VM stack.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*`, storing the active script owner object ID `uint32_t m_nCurrentObjectID` at offset `+0x08`.
 * - `nCommandID` and `nNumParams`: standard NWScript command dispatch parameters (`ret 0x8`).
 * - `g_pGameApp`: global application singleton exposing `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`).
 * - `CGameObject`: stores `uint32_t m_nObjectID` at `+0x08`, whose top 5 bits (`(m_nObjectID & g_nObjectTypeMask) >> g_nObjectTypeShift`, mask `0xF8000000`, shift `27`) encode the object type.
 * 
 * Algorithm and Side Effects:
 * 1. Caches `pVM = g_pGameApp->m_pVirtualMachine` and pops `int nSlot` via `StackPopInteger(&nSlot)`, returning `-100` (`0xFFFFFF9C`) on stack underflow.
 * 2. Resolves `pObject = g_pGameApp->GetObjectManager()->GetObjectByID(m_nCurrentObjectID)`.
 * 3. If `pObject != 0`, `0 <= nSlot < 4`, and `pObject->GetObjectType()` is `2` or `9`, reads `nResult = pObject->GetLocalFlag(nSlot)`; otherwise `nResult` remains `0`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xFFFFFF9D`, stack overflow) on failure.
 * 
 * Compiler Notes:
 * Accessing `m_pObjectManager` through inline `GetObjectManager()` aligns MSVC 7.1 `/O2` scratch register allocation to `mov eax, ds:g_pGameApp; mov ecx, [eax+0xa0]; lea edx, [esp+0xc]`, and the ternary `StackPushInteger(nResult) ? 0 : -99` compiles branchlessly to `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CGameObject {
    uint8_t m_pad00[0x08];
    uint32_t m_nObjectID;

    uint32_t GetObjectType() const {
        return (m_nObjectID & g_nObjectTypeMask) >> g_nObjectTypeShift;
    }
    int GetLocalFlag(int nSlot);
};

struct CObjectManager {
    CGameObject* GetObjectByID(const int& nObjectID);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    uint8_t m_pad00[0x08];
    uint32_t m_nCurrentObjectID;

    int ExecuteCommandGetLocalFlag(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLocalFlag(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nSlot;
    int nResult = 0;

    if (!pVM->StackPopInteger(&nSlot)) {
        return -100;
    }

    CGameObject* pObject = g_pGameApp->GetObjectManager()->GetObjectByID(m_nCurrentObjectID);
    if (pObject != 0 && nSlot >= 0 && nSlot < 4) {
        uint32_t nType = pObject->GetObjectType();
        if (nType == 2 || nType == 9) {
            nResult = pObject->GetLocalFlag(nSlot);
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
