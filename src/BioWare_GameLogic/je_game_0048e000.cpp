// Function: je_game_0048e000
// Address:  0x0048e000 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:28:07.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e000
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_0048e000). It implements a script command accepting 2 mandatory integer parameters and an optional 3rd integer parameter (defaulting to 0 when nParameters != 3). It pops the arguments from the VM stack via je_crt_006948f0 (StackPopInteger), retrieves a target object via je_game_00424700, and invokes a 3-argument member method on that object passing (nFirst, nThird, nSecond). Struct offsets: The global application manager pointer (g_pAppManager) holds the virtual machine pointer at offset +0x9c (cached in esi across the stack pop calls) and the secondary subsystem/object manager pointer at offset +0xa0 (reloaded after the VM calls since external calls may alias global state). ABI & Codegen: Non-static __thiscall member function taking (int32_t nCommandId, int32_t nParameters) with callee stack cleanup (ret 0x8) and a 12-byte local frame (sub esp, 0xc) for the three 32-bit stack locals (nFirst at [esp+0xc], nSecond at [esp+0x8], nThird at [esp+0x4] after push esi). Caching pVM before initializing nThird = 0 matches MSVC 2003's scheduling of mov DWORD PTR [esp+0x8], 0x0 between push ecx and the first call. Using nested if (nParameters == 3) { if (!pop3) return -100; } places the shared error return (-100 / 0xffffff9c, standard BioWare VM stack underflow error) directly after the third pop so earlier failure branches tail-merge into it rather than sinking it to the function epilogue. Edge cases: Any VM stack pop failure immediately aborts and returns -100 without touching the target subsystem; if nParameters != 3 (e.g. 2-argument call), the third pop is skipped and nThird remains 0; if je_game_00424700 returns NULL, the dispatch call is skipped cleanly and the handler still returns 0 (success).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutValue);
};

class CTargetObject {
public:
    void ApplyValues(int32_t nFirst, int32_t nThird, int32_t nSecond);
};

class CObjectManager {
public:
    CTargetObject* GetTargetObject();
};

struct CGameAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
};

extern CGameAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t sub_0048e000(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::sub_0048e000(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nFirst;
    int32_t nSecond;
    int32_t nThird = 0;
    if (!pVM->StackPopInteger(&nFirst)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nSecond)) {
        return -100;
    }
    if (nParameters == 3) {
        if (!pVM->StackPopInteger(&nThird)) {
            return -100;
        }
    }
    CTargetObject* pTarget = g_pAppManager->m_pObjectManager->GetTargetObject();
    if (pTarget != 0) {
        pTarget->ApplyValues(nFirst, nThird, nSecond);
    }
    return 0;
}
