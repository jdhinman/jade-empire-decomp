// Function: je_game_00486f40
// Address:  0x00486f40 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:54:59.002Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486f40
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetObjectType implements the NWScript `GetObjectType` VM command handler, popping an object ID, looking up the game object, converting its 5-bit internal type tag into a bitmask (`1 << (nType - 1)`, or `-1` if 0/not found), and pushing the integer result.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` and `nNumParams`: standard NWScript command dispatch parameters (`ret 0x8`).
 * - `g_pGameApp`: global application singleton with `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`).
 * - `CGameObject`: stores `uint32_t m_nObjectID` at offset `+0x08`, with type tag extracted by `(m_nObjectID & g_nObjectTypeMask) >> g_nObjectTypeShift`.
 * - Local 12-byte stack frame (`sub esp, 0xc`): `uint32_t nObjectID` at `[esp+0x8]`, `const int&` conversion temp at `[esp+0xC]`, and `CGameObject* pObject` at `[esp+0x10]`.
 * 
 * Algorithm and Side Effects:
 * 1. Caches `pVM = g_pGameApp->m_pVirtualMachine` and initializes `nResult = -1`. Pops `nObjectID` via `StackPopObject(&nObjectID)`, returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. Calls `g_pGameApp->GetObjectManager()->GetGameObject(nObjectID, &pObject)`. If the status byte equals `g_nObjectLookupSuccess` and `pObject != 0`, computes `nType = pObject->GetObjectType()`.
 * 3. Sets `nResult = (nType == 0) ? -1 : (1 << (nType - 1))`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on overflow.
 * 
 * Compiler Notes:
 * Declaring `pObject` before `nObjectID` orders the 12-byte frame identically, inline `GetObjectManager()` sets the exact `eax`/`ecx`/`edx` phase, and the ternary push status lowers to branchless `neg/sbb/and/add`.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;
extern uint8_t g_nObjectLookupSuccess;

struct CVirtualMachine {
    int StackPopObject(uint32_t* pObjectID);
    int StackPushInteger(int nValue);
};

struct CGameObject {
    uint8_t m_pad00[0x08];
    uint32_t m_nObjectID;

    uint32_t GetObjectType() const {
        return (m_nObjectID & g_nObjectTypeMask) >> g_nObjectTypeShift;
    }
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
    int ExecuteCommandGetObjectType(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    CGameObject* pObject;
    uint32_t nObjectID;
    int nResult = -1;

    if (!pVM->StackPopObject(&nObjectID)) {
        return -100;
    }

    if (g_pGameApp->GetObjectManager()->GetGameObject(nObjectID, &pObject) == g_nObjectLookupSuccess &&
        pObject != 0) {
        uint32_t nType = pObject->GetObjectType();
        if (nType == 0) {
            nResult = -1;
        } else {
            nResult = 1 << (nType - 1);
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
