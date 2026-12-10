// Function: je_game_004832d0
// Address:  0x004832d0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:13:25.789Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004832d0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetEffectType (VA 0x004832d0, 109 bytes, BioWare_GameLogic.cpp) implements an Aurora NWScript virtual machine command that extracts the integer type field from an engine effect structure on the script stack.
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): `CVirtualMachineCmdImplementer` command dispatch object.
 * - `nCommandId`, `nParameters` (stack +0x04/+0x08, `ret 0x8`): Standard NWScript command handler arguments.
 * - `g_pAppManager->m_pVirtualMachine` (+0x9C): Active `CVirtualMachine` singleton cached in ESI.
 * - `CGameEffect::m_nType` (+0x1C): 32-bit integer effect type identifier.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local `CGameEffect* pEffect = 0` on the stack (`[esp+0x4]`) and calls `CVirtualMachine::StackPopEngineStructure(0, &pEffect)` (0x694bd0). Returns `-100` (`0xFFFFFF9C`, VM stack underflow/type error) on failure.
 * 2. Reads `pEffect->m_nType` (+0x1C) and pushes it via `CVirtualMachine::StackPushInteger` (0x694940). Returns `-99` (`0xFFFFFF9D`, VM stack overflow) on failure.
 * 3. Frees the popped heap-allocated `CGameEffect` via non-virtual `delete pEffect` (invoking `CGameEffect::~CGameEffect` at 0x50f7d0 followed by `operator delete` at 0x6b2306) and returns `0` (success).
 * 
 * Modding & Codegen Notes:
 * Plain `delete pEffect;` without a redundant outer `if (pEffect)` produces the exact MSVC 7.1 null-check sequence (`test ecx, ecx; mov esi, ecx; je`). Hooking this command allows script mods to inspect or remap effect type IDs exposed to NWScript.
 */

#include "je_common.h"

class CGameEffect {
public:
    unsigned char m_pad00[0x1C];
    int m_nType;

    ~CGameEffect();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int nStructType, void** ppStructure);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandGetEffectType(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetEffectType(int nCommandId, int nParameters) {
    CGameEffect* pEffect = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }
    if (!pVM->StackPushInteger(pEffect->m_nType)) {
        return -99;
    }
    delete pEffect;
    return 0;
}
