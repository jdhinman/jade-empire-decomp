// Function: je_game_00480410
// Address:  0x00480410 (277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:08:44.974Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480410
/*
 * Notes:
 * ### Overview
 * `sub_00480410` (`CNWVirtualMachineCommands::ExecuteCommandEvent`) is an NWScript VM event-constructor command taking 2 required arguments (`object`, `int`) and 1 optional integer argument (defaulting to `1` when `nNumParams <= 2`). It builds a `0x34`-byte `CScriptEvent` of type `3` (`EVENT_SPELL_CAST_AT` / script event type `3`) and pushes it onto the VM stack as engine structure `1`.
 * 
 * ### Execution Flow
 * 1. Initializes `nArg3 = 1` and pops `oArg1` (`StackPopObject`, `sub_00694ca0`) and `nArg2` (`StackPopInteger`, `sub_006948f0`) from `g_pApp->m_p9C`, returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. If `nNumParams > 2`, pops `nArg3` via `StackPopInteger`, returning `-100` on underflow.
 * 3. Constructs a `0x34`-byte `CScriptEvent` (`sub_00478f90`, EH `trylevel 0`), sets `m_wType = 3`, calls `SetInteger(0, nArg2)` and `SetInteger(1, nArg3)` (`sub_00479100`), and calls `SetObject(0, oArg1)` (`sub_00479160`).
 * 4. Pushes `&event` as engine structure `1` via `StackPushEngineStructure(1, &event)` (`sub_00694c40`), returning `-99` (`0xFFFFFF9D`) on failure or `0` on success after destroying `event` (`sub_00478fe0`).
 * 
 * ### Modding Notes
 * - Passing only 2 arguments from NWScript automatically supplies `1` for integer slot `1` of the constructed event.
 */

#include "je_common.h"

struct CScriptEvent {
    uint16_t m_wType;
    uint16_t m_wPad;
    int32_t m_data[12];

    CScriptEvent();
    ~CScriptEvent();
    void SetInteger(int32_t nIdx, int32_t nVal);
    void SetObject(int32_t nIdx, uint32_t oId);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_p9C;
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandEvent(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandEvent(int32_t nCmdId, int32_t nNumParams) {
    uint32_t oArg1;
    int32_t nArg2;
    int32_t nArg3 = 1;
    CVirtualMachine* pVM = g_pApp->m_p9C;
    if (!pVM->StackPopObject(&oArg1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nArg2)) {
        return -100;
    }
    if (nNumParams > 2) {
        if (!pVM->StackPopInteger(&nArg3)) {
            return -100;
        }
    }
    CScriptEvent event;
    event.m_wType = 3;
    event.SetInteger(0, nArg2);
    event.SetInteger(1, nArg3);
    event.SetObject(0, oArg1);
    if (!pVM->StackPushEngineStructure(1, &event)) {
        return -99;
    }
    return 0;
}
