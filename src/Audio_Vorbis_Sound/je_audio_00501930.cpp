// Function: je_audio_00501930
// Address:  0x00501930 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:24:38.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00501930
/*
 * Notes:
 * PopTopSoundEnvironment (Audio_Vorbis_Sound.cpp, VA 0x00501930, 31 bytes) pops the most recently pushed CResRef entry from the global audio/sound environment stack, or resets the environment state when the stack is already empty.
 * 
 * Role & Subsystem:
 * Part of the audio environment / sound preset stack management in Audio_Vorbis_Sound.cpp. Active audio presets are tracked in a fixed-size array of 16-byte CResRef entries (`g_aSoundEnvStack` at 0x0076c9f8) with a parallel 32-bit metadata array at 0x0076c9d0 and a current depth counter (`g_nSoundEnvCount` at 0x0076c9f0).
 * 
 * Parameters & Key Globals:
 * - No parameters (cdecl void function returning void).
 * - `g_nSoundEnvCount` (0x0076c9f0): current number of active CResRef entries on the stack.
 * - `g_aSoundEnvStack` (0x0076c9f8): contiguous array of 16-byte `CResRef` structs (`sizeof(CResRef) == 0x10`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `g_nSoundEnvCount` into EAX and tests whether it is zero.
 * 2. If `g_nSoundEnvCount == 0`, tail-calls `ResetSoundEnvironments` (0x005017b0), which resets the stack count to 0 and reinitializes the default 256-byte lookup/filter table.
 * 3. Otherwise, computes `&g_aSoundEnvStack[g_nSoundEnvCount - 1]` and passes that `const CResRef*` pointer to `RemoveSoundEnvironment` (0x00501850), which validates the CResRef, locates and removes it from the stack, decrements `g_nSoundEnvCount`, and refreshes active audio parameters.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. The empty-stack branch uses sibling tail-call optimization (`jmp 0x005017b0`). For the non-empty branch, MSVC folds the `- 1` index offset into the base displacement (`shl eax, 4; lea eax, [eax + 0x76c9e8]`, where `0x76c9e8 == 0x76c9f8 - 0x10`), pushes the resulting pointer, calls `0x00501850`, cleans the stack with `pop ecx`, and returns.
 */

#include "je_common.h"

extern int g_nSoundEnvCount;
extern CResRef g_aSoundEnvStack[16];

extern void ResetSoundEnvironments();
extern void RemoveSoundEnvironment(const CResRef* pResRef);

void PopTopSoundEnvironment() {
    if (g_nSoundEnvCount == 0) {
        ResetSoundEnvironments();
        return;
    }
    RemoveSoundEnvironment(&g_aSoundEnvStack[g_nSoundEnvCount - 1]);
}
