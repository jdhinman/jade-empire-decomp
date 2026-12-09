// Function: je_game_0048de40
// Address:  0x0048de40 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:49:16.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048de40
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandDispatch`) that pops three required parameters and an optional fourth integer from the VM stack and forwards them to the world action dispatcher.
 * 
 * Subsystem & Key Offsets:
 * - Part of the BioWare Aurora NWScript VM command table (`BioWare_GameLogic.cpp`), `__thiscall` with two stack parameters (`int nCommandId`, `int nParameters`; `ret 0x8`).
 * - `g_pGameApp` (`0x0076c924`) holds `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CGameWorldContext* m_pWorldContext` at `+0xa0`.
 * - Calls `CVirtualMachine::StackPopInteger` (`0x006948f0`), `CVirtualMachine::StackPopObject` (`0x00694ca0`, checking stack type tag `0x6`), `CGameWorldContext::GetActionTarget` (`0x00424700`), and `CScriptActionTarget::DispatchAction` (`0x004eef00`).
 * 
 * Algorithm & Error Handling:
 * 1. Zero-initializes `nParam4` and two 12-byte `CScriptVector` temporaries (`vPos1`, `vPos2`).
 * 2. Pops `nParam1` (int), `objId` (4-byte `CObjectId`), and `nParam3` (int); if `nParameters == 4`, also pops `nParam4` (int). Any stack underflow or type mismatch returns `-100` (`0xffffff9c`).
 * 3. Resolves the action target via `g_pGameApp->GetWorld()->GetActionTarget()` and invokes `DispatchAction(nParam1, nParam4, &vPos1, &vPos2, nParam3, objId, 1, 1)`, returning `0`.
 * 
 * Compiler Codegen Notes:
 * - Passing `CObjectId` by value with a user-defined copy constructor produces `push ecx; mov eax, esp; mov DWORD PTR [eax], edx`.
 * - Accessing `m_pWorldContext` through inline getter `CGameAppContext::GetWorld()` schedules `mov eax, ds:g_pGameApp; mov ecx, [eax+0xa0]` right after `CObjectId` argument construction, matching all 66 instructions exactly.
 */

#include "je_common.h"

struct CScriptVector {
    float x;
    float y;
    float z;
    CScriptVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) : m_nId(other.m_nId) {}
};

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPopObject(CObjectId* pObjectId);
};

struct CScriptActionTarget {
    void DispatchAction(
        int nParam1,
        int nParam4,
        CScriptVector* pVec1,
        CScriptVector* pVec2,
        int nParam3,
        CObjectId objId,
        int nFlag1,
        int nFlag2
    );
};

struct CGameWorldContext {
    CScriptActionTarget* GetActionTarget();
};

struct CGameAppContext {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorldContext* m_pWorldContext;
    CGameWorldContext* GetWorld() { return m_pWorldContext; }
};

extern CGameAppContext* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandDispatch(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandDispatch(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nParam1;
    CObjectId objId;
    int nParam3;
    int nParam4 = 0;
    CScriptVector vPos1;
    CScriptVector vPos2;

    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopObject(&objId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam3)) {
        return -100;
    }
    if (nParameters == 4) {
        if (!pVM->StackPopInteger(&nParam4)) {
            return -100;
        }
    }

    g_pGameApp->GetWorld()->GetActionTarget()->DispatchAction(
        nParam1,
        nParam4,
        &vPos1,
        &vPos2,
        nParam3,
        objId,
        1,
        1
    );
    return 0;
}
