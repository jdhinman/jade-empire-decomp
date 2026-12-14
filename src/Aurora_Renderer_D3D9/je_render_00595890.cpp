// Function: je_render_00595890
// Address:  0x00595890 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:58:31.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595890
/*
 * Notes:
 * Function Role & Subsystem:
 * SetCrashDumpEnabled toggles a global crash-reporting boolean option in the Jade Empire: Special Edition exception/crash handler subsystem (called during startup initialization alongside the crash callback setter and application name registration) and maintains the active crash-handler option reference counter.
 * 
 * Parameters & Global State:
 * - `bEnabled` (stack arg `[esp+0x4]`, `bool`, `__cdecl`): Desired state of the crash-dump enable flag.
 * - `g_bCrashDumpEnabled` (`0x76da1c`, 1-byte `bool`): Current crash-dump enable state.
 * - `g_nCrashHandlerOptionCount` (`0x76da20`, 32-bit signed `int32_t`): Shared reference count of active crash-handler features (also incremented/decremented by the adjacent crash-callback setter).
 * 
 * Algorithm & Side Effects:
 * 1. Reads the previous value `bPrevious` from `g_bCrashDumpEnabled` and immediately stores `bEnabled` into `g_bCrashDumpEnabled`.
 * 2. If `bPrevious == bEnabled`, returns without modifying the counter.
 * 3. If transitioning from enabled to disabled (`bPrevious` is true), decrements `g_nCrashHandlerOptionCount` only when it is strictly greater than 0.
 * 4. If transitioning from disabled to enabled (`bPrevious` is false), increments `g_nCrashHandlerOptionCount` by 1.
 * 
 * Edge Cases & Invariants:
 * Idempotent when called repeatedly with the same boolean value. Clamps the decrement with a signed `> 0` check so the shared counter cannot underflow below zero even if toggled out of order.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy /G7` (`__cdecl`, plain `ret`). Pentium 4 tuning (`/G7`) emits `sub DWORD PTR ds:[...], 1` and `add DWORD PTR ds:[...], 1` instead of `dec`/`inc` to avoid partial-flags stalls, schedules `mov g_bCrashDumpEnabled, cl` between `cmp al, cl` and `je` because `mov` preserves EFLAGS, and emits separate `ret` instructions for the decrement and increment paths.
 */

#include "je_common.h"

extern bool g_bCrashDumpEnabled;
extern int32_t g_nCrashHandlerOptionCount;

void SetCrashDumpEnabled(bool bEnabled) {
    bool bPrevious = g_bCrashDumpEnabled;
    g_bCrashDumpEnabled = bEnabled;
    if (bPrevious != bEnabled) {
        if (bPrevious) {
            if (g_nCrashHandlerOptionCount > 0) {
                --g_nCrashHandlerOptionCount;
            }
        } else {
            ++g_nCrashHandlerOptionCount;
        }
    }
}
