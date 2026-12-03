// Function: je_game_0048df70
// Address:  0x0048df70 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:24.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048df70
/*
 * Notes:
 * Purpose: BioWare NWScript virtual machine command handler (sub_0048df70, 140 bytes) in BioWare_GameLogic.cpp. It pops one required 32-bit integer argument from the script VM stack and, when numParams == 2, pops an optional second 32-bit integer argument (otherwise defaulting secondArg to 0). It then fetches the active game target object through the game manager, invokes a two-argument boolean query method (je_game_004e6ad0), and pushes the zero-extended boolean result (0 or 1) back onto the VM stack.
 * 
 * Struct Offsets & Callees: The global application pointer g_pAppGlobals stores CVirtualMachine* at offset 0x9c and CGameManager* at offset 0xa0. CVirtualMachine exposes __thiscall helpers StackPopInteger(int32_t*) (je_crt_006948f0) and StackPushInteger(int32_t) (je_crt_00694940), both returning 32-bit BOOL status values. CGameManager::GetActiveTarget() (je_game_00424700) returns a CGameTarget* whose __thiscall query Evaluate(int32_t, int32_t) (je_game_004e6ad0) returns a 1-byte bool in al, zero-extended into edi via movzx edi, al.
 * 
 * ABI & Codegen Rationale: Uses __stdcall with two 4-byte stack arguments (unused commandId at [esp+0x14], numParams at [esp+0x18]) and ret 0x8 cleanup, with an 8-byte local stack frame holding secondArg at -0x8 and firstArg at -0x4. Caching vm = g_pAppGlobals->vm and declaring int32_t result = 0 at the top causes MSVC 7.1 (/O2 /Oy) to allocate esi to vm and edi to result/zero, reusing edi to zero-initialize secondArg and to test target != 0 (cmp eax, edi). Writing the push check as `if (!vm->StackPushInteger(result)) return -99; return 0;` emits the branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` sequence while keeping the merged return -100 block right after the first pop.
 * 
 * Edge Cases: Returns -100 (0xffffff9c, VM stack underflow/pop error) if either required pop fails, and -99 (0xffffff9d, VM stack overflow/push error) if pushing the result fails. If numParams != 2 (e.g. 1), secondArg defaults to 0 without popping a second value. If GetActiveTarget() returns null, Evaluate is skipped and 0 is pushed as the script return value.
 */

#include "je_common.h"

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* outValue);
    int32_t StackPushInteger(int32_t value);
};

struct CGameTarget {
    bool Evaluate(int32_t firstArg, int32_t secondArg);
};

struct CGameManager {
    CGameTarget* GetActiveTarget();
};

struct CAppGlobals {
    uint8_t pad00[0x9c];
    CVirtualMachine* vm;
    CGameManager* gameManager;
};

extern CAppGlobals* g_pAppGlobals;

int32_t __stdcall sub_0048df70(int32_t commandId, int32_t numParams) {
    (void)commandId;
    CVirtualMachine* vm = g_pAppGlobals->vm;
    int32_t result = 0;
    int32_t firstArg;
    int32_t secondArg = 0;
    if (!vm->StackPopInteger(&firstArg)) {
        return -100;
    }
    if (numParams == 2 && !vm->StackPopInteger(&secondArg)) {
        return -100;
    }
    CGameTarget* target = g_pAppGlobals->gameManager->GetActiveTarget();
    if (target != 0) {
        result = target->Evaluate(firstArg, secondArg);
    }
    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
