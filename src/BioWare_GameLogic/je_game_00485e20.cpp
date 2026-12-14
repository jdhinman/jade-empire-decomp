// Function: je_game_00485e20
// Address:  0x00485e20 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:00:34.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485e20
/*
 * Notes:
 * NWScript VM command handler in `BioWare_GameLogic.cpp` (`CNWVirtualMachineCommands::ExecuteCommandGetSoundTrackId`) that pushes an unsigned 16-bit audio state/track identifier from the global sound manager onto the script VM stack.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`), `nCommandId` (`[esp+0x4]`), `nParameters` (`[esp+0x8]`): standard NWScript command dispatch signature (unused; `ret 0x8`).
 * - `g_pAppManager` (`CAppManager*` at `0x76c924`): holds `m_pVirtualMachine` (`CVirtualMachine*` at `+0x9c`).
 * - `g_pSoundManager` (`CSoundManager*` at `0x76c92c`): global audio/sound manager singleton holding `m_nActiveTrackId` (`uint16_t` at `+0x2f0`).
 * 
 * Algorithm & Side Effects:
 * - Loads `g_pAppManager->m_pVirtualMachine` (`+0x9c`) and zero-extends `g_pSoundManager->m_nActiveTrackId` (`+0x2f0`) to 32-bit `int`.
 * - Pushes the value onto the NWScript VM stack via `CVirtualMachine::StackPushInteger(int)` (`0x694940`, tag `0x3`).
 * - Returns `0` on success (non-zero push result) or `-99` (`0xffffff9d`, VM stack error) on failure.
 * 
 * Edge Cases & Invariants:
 * - Assumes `g_pAppManager`, `m_pVirtualMachine`, and `g_pSoundManager` are initialized and non-null during script execution.
 * 
 * Codegen Notes:
 * - Caching `pVM` before reading `m_nActiveTrackId` makes MSVC 7.1 `/O2` load `g_pAppManager` into `eax` and `g_pSoundManager` into `edx`, extract `ecx = [eax+0x9c]` and `movzx eax, WORD PTR [edx+0x2f0]`, and emit the branchless `neg/sbb/and 0x63/add -99` return mapping.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

class CSoundManager {
public:
    unsigned char m_pad00[0x2f0];
    uint16_t m_nActiveTrackId;
};

extern CAppManager* g_pAppManager;
extern CSoundManager* g_pSoundManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetSoundTrackId(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetSoundTrackId(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nTrackId = g_pSoundManager->m_nActiveTrackId;
    if (!pVM->StackPushInteger(nTrackId))
    {
        return -99;
    }
    return 0;
}
