// Function: je_game_0065fbb0
// Address:  0x0065fbb0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:44:44.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fbb0
/*
 * Notes:
 * Role & Subsystem:
 * `EnsureCriticalSection` (VA 0x0065fbb0, 35 bytes) in `BioWare_GameLogic.cpp`. Lazily allocates and initializes a Win32 `CRITICAL_SECTION` synchronization primitive on first use. Called from Aurora D3D9 renderer mutex/locking routines (`0x005d99c0`, `0x005d9af0`, `0x005daa10`, `0x005dadd0`) before entering a critical section.
 * 
 * Parameters & Key Offsets:
 * - `ppSection` (`[esp+0x4]`, `CRITICAL_SECTION**`): Pointer to a nullable `CRITICAL_SECTION*` slot. Must be non-null.
 * - Allocated object size: `0x18` (24 bytes), matching Win32 32-bit `sizeof(CRITICAL_SECTION)`.
 * 
 * Algorithm & Side Effects:
 * - Checks `*ppSection == NULL`. If already initialized, returns immediately without touching `esi` or allocating memory.
 * - Otherwise, allocates 24 bytes via `malloc(0x18)` (`0x006b27aa`), initializes the structure via `KERNEL32.dll!InitializeCriticalSection(pSection)` (Win32 `__stdcall` IAT call), and publishes the pointer into `*ppSection`.
 * - Note: There is no null check on the `malloc` return value and no double-checked locking around `*ppSection`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Saving `ppSection` in `edi` at entry and deferring `push esi` inside the `if (*ppSection == 0)` block reproduces MSVC 7.1's shrink-wrapped `esi` save/restore around `malloc` and `InitializeCriticalSection`.
 */

#include "je_common.h"
#include <windows.h>

extern "C" void* malloc(uint32_t nSize);

void EnsureCriticalSection(CRITICAL_SECTION** ppSection) {
    if (*ppSection == 0) {
        CRITICAL_SECTION* pSection = (CRITICAL_SECTION*)malloc(sizeof(CRITICAL_SECTION));
        InitializeCriticalSection(pSection);
        *ppSection = pSection;
    }
}
