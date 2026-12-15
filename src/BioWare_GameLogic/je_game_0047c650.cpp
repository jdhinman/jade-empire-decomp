// Function: je_game_0047c650
// Address:  0x0047c650 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:44:41.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c650
/*
 * Notes:
 * Subsystem & Role:
 * BioWare_GameLogic.cpp — NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandSetAudioPaused`) that pops a boolean integer flag from the VM stack and either pauses or resumes playback through the global sound manager.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, unused): `CNWVirtualMachineCommands` instance (`__thiscall`, cleans 8 bytes via `ret 0x8`).
 * - `nCommandId` (`[esp+0x8]`): Dispatched NWScript command opcode (unused).
 * - `nParameters` (`[esp+0xc]`): Parameter count (unused).
 * - `g_pAppManager` (`CAppManager*`, `0x76c924`): Global application manager containing `CVirtualMachine* m_pVirtualMachine` at `+0x9c`.
 * - `g_pSoundManager` (`CSoundManager*`, `0x76c92c`): Global audio manager providing `PauseAudio(int)` and `ResumeAudio()`.
 * 
 * Algorithm & Side Effects:
 * 1. Pops an integer flag `bPause` from `g_pAppManager->m_pVirtualMachine->StackPopInteger(&bPause)`.
 * 2. If the pop fails, returns `-100` (`0xffffff9c`, NWScript VM stack underflow error code).
 * 3. If `bPause != 0`, calls `g_pSoundManager->PauseAudio(1)`; otherwise calls `g_pSoundManager->ResumeAudio()`.
 * 4. Returns `0` (VM success).
 * 
 * Compiler Codegen Notes:
 * Binding `CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;` into a local shifts MSVC 7.1's scratch register phase so `g_pAppManager` loads into EAX and `&bPause` loads into EDX instead of ECX/EAX. MSVC also tail-duplicates the `xor eax, eax / pop ecx / ret 0x8` epilogue across both `if`/`else` branches.
 */

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

struct CSoundManager {
    void PauseAudio(int bPause);
    void ResumeAudio();
};

extern CAppManager* g_pAppManager;
extern CSoundManager* g_pSoundManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetAudioPaused(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetAudioPaused(int nCommandId, int nParameters)
{
    int bPause;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&bPause)) {
        return -100;
    }
    if (bPause) {
        g_pSoundManager->PauseAudio(1);
    } else {
        g_pSoundManager->ResumeAudio();
    }
    return 0;
}
