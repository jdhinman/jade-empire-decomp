// Function: je_crt_004e9370
// Address:  0x004e9370 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:26.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9370
/*
 * Notes:
 * CAurAudioSystem::ClearActiveHandle (11 bytes) is a __thiscall leaf method in the Aurora audio/engine subsystem that clears the active handle pointer at offset `+0x1270` to null.
 * 
 * Parameters and struct layout:
 * - `this` (`CAurAudioSystem*` in `ecx`):
 *   - `+0x1270`: `m_pActiveHandle` (`void*` / 32-bit field), reset unconditionally to `0`.
 * 
 * Algorithm and side effects:
 * - Writes `0` directly into `[ecx+0x1270]` (`mov DWORD PTR [ecx+0x1270], 0x0`) and returns (`ret`). Does not free or release any underlying resource; callers are responsible for prior cleanup if required.
 * 
 * Edge cases and codegen details:
 * - Compiled by MSVC 7.1 `/O2` as a 10-byte `mov DWORD PTR [ecx+disp32], 0` instruction followed by a 1-byte `ret`, with no stack frame or callee-saved register usage.
 */

struct CAurAudioSystem {
    unsigned char m_pad00[0x1270];
    void* m_pActiveHandle;

    void ClearActiveHandle();
};

void CAurAudioSystem::ClearActiveHandle() {
    m_pActiveHandle = 0;
}
