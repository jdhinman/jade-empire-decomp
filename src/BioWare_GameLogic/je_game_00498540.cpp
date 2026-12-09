// Function: je_game_00498540
// Address:  0x00498540 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:55:19.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498540
/*
 * Notes:
 * Role / Subsystem:
 * `CNWVirtualMachineCommands::ExecuteCommandSetCameraTargetFocus` is an NWScript virtual machine command handler that pops 4 or 5 arguments (an object ID, two floats, and one or two integer boolean flags) from the VM stack and forwards them to the active server's camera manager (`CCameraManager::SetTargetFocus` at `0x0041A070`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CNWVirtualMachineCommands`.
 * - `nCommandId` (`[esp+0x4]`), `nParameters` (`[esp+0x8]`): standard VM command arguments (`ret 0x8`); when `nParameters == 5`, pops the optional fifth integer argument `nFlag2`.
 * - Global `g_pAppManager` (`0x0076C924`): `CVirtualMachine* m_pVirtualMachine` at `+0x9C`, `CServerExoApp* m_pServerExoApp` at `+0xA0`.
 * - `CServerExoApp`: `uint32_t m_nActiveSessionCount` at `+0x1EC`, `GetCameraManager()` at `0x004248E0`.
 * - `CObjectId`: 4-byte wrapper struct with copy constructor, passed by value to `SetTargetFocus`.
 * - VM helpers: `StackPopObject` (`0x00694CA0`), `StackPopFloat` (`0x00694970`), `StackPopInteger` (`0x006948F0`).
 * 
 * Algorithm & Compiler Codegen:
 * Zero-initializes `nFlag1` and `nFlag2` before popping `objId`, `fDuration`, `fWeight`, `nFlag1`, and optionally `nFlag2` in a single short-circuit guard returning `-100` (`0xFFFFFF9C`) at the function tail on underflow. If `pServer->m_nActiveSessionCount > 0`, calls `GetCameraManager()->SetTargetFocus(objId, fDuration, fWeight, nFlag1 != 0, nFlag2 != 0)` and returns `0`. Defining a copy constructor on `CObjectId` emits `push ecx; mov eax, esp; mov [eax], edx`, and caching `pServer` aligns the scratch register round-robin phase (`eax/ecx/edx`) for a 71/71 exact match.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& rhs) : m_nId(rhs.m_nId) {}
};

struct CVirtualMachine {
    int32_t StackPopObject(CObjectId* pObjId);
    int32_t StackPopFloat(float* pfVal);
    int32_t StackPopInteger(int32_t* pnVal);
};

struct CCameraManager {
    void SetTargetFocus(CObjectId objId, float fDuration, float fWeight, int32_t bFlag1, int32_t bFlag2);
};

struct CServerExoApp {
    uint8_t m_pad00[0x1EC];
    uint32_t m_nActiveSessionCount;

    CCameraManager* GetCameraManager();
};

struct CAppManager {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandSetCameraTargetFocus(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetCameraTargetFocus(int32_t nCommandId, int32_t nParameters) {
    CObjectId objId;
    float fDuration;
    float fWeight;
    int32_t nFlag1 = 0;
    int32_t nFlag2 = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopObject(&objId) ||
        !pVM->StackPopFloat(&fDuration) ||
        !pVM->StackPopFloat(&fWeight) ||
        !pVM->StackPopInteger(&nFlag1) ||
        (nParameters == 5 && !pVM->StackPopInteger(&nFlag2))) {
        return -100;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->m_nActiveSessionCount > 0) {
        g_pAppManager->m_pServerExoApp->GetCameraManager()->SetTargetFocus(
            objId,
            fDuration,
            fWeight,
            nFlag1 != 0,
            nFlag2 != 0);
    }

    return 0;
}
