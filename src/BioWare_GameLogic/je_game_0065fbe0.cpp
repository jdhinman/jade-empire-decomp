// Function: je_game_0065fbe0
// Address:  0x0065fbe0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:05:46.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fbe0
/*
 * Notes:
 * Role & Subsystem:
 * Synchronization teardown helper (`DestroyCriticalSectionPtr`) in `BioWare_GameLogic.cpp` (called from `0x005DA9F0`) that safely destroys and frees a heap-allocated Win32 `CRITICAL_SECTION` owned through a pointer-to-pointer handle and clears the caller's pointer to `NULL`.
 * 
 * Parameters & Layout:
 * - `ppSection` (`[esp+0x4]` at entry, `CRITICAL_SECTION**`, `__cdecl`): pointer to the caller's `CRITICAL_SECTION*` slot.
 * - Return: `void` (caller cleans 4 bytes, plain `ret`).
 * 
 * Algorithm & Side Effects:
 * Dereferences `*ppSection` into `pSection`. If `pSection` is non-null, calls `KERNEL32.dll!DeleteCriticalSection(pSection)` (`0x006E11D0`) to release OS synchronization resources, frees the heap block via CRT `free(pSection)` (`0x006B2306`), and writes `NULL` (`0`) back to `*ppSection` to prevent dangling-pointer reuse or double-free.
 * 
 * Edge Cases & Invariants:
 * Idempotent and safe when `*ppSection == NULL` (exits immediately without calling `DeleteCriticalSection` or `free`). Assumes `ppSection` itself is non-null and that no other thread currently holds or waits on `*ppSection` at destruction time.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `ppSection` is preserved in `EDI` and `pSection = *ppSection` in `ESI` across both calls. `DeleteCriticalSection` is `__stdcall` (callee-cleaned), while `free` is `__cdecl` (cleaned by `add esp, 0x4`), followed by `mov DWORD PTR [edi], 0x0; pop edi; pop esi; ret`.
 */

#include "je_common.h"
#include <windows.h>
#include <stdlib.h>

void DestroyCriticalSectionPtr(CRITICAL_SECTION** ppSection) {
    CRITICAL_SECTION* pSection = *ppSection;
    if (pSection) {
        DeleteCriticalSection(pSection);
        free(pSection);
        *ppSection = 0;
    }
}
