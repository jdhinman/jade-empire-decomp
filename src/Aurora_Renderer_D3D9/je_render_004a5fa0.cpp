// Function: je_render_004a5fa0
// Address:  0x004a5fa0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:23.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5fa0
/*
 * Notes:
 * CWorldTimer::GetIsNight is a __thiscall time-of-day predicate (BioWare Aurora world timer / lighting subsystem, VA 0x004a5fa0, 24 bytes) completing the four-method day/night cycle family alongside GetIsDay (0x004a5f40, [7, 17)), GetIsDawn (0x004a5f60, [6, 7)), and GetIsDusk (0x004a5f80, [17, 18)).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CWorldTimer, forwarded implicitly to CWorldTimer::GetWorldTimeHour (0x004a5c30).
 * - No stack arguments.
 * - Return (EAX): 1 if `h >= 18 && h < 6` (unsatisfiable in practice), otherwise 0.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutations. Invokes GetWorldTimeHour (0x004a5c30) and checks `h >= 18` (`cmp eax, 0x12; jb`) followed by `h < 6` (`cmp eax, 0x6; jae`). Because the original BioWare implementation used logical AND (`&&`) instead of logical OR (`||`) across the midnight wraparound boundary, the condition can never be true for any unsigned integer and always returns 0 at runtime.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, the compiler does not perform cross-comparison range-contradiction elimination on `if (h >= 18 && h < 6) return 1; return 0;`, emitting both explicit `cmp` instructions and both return paths (`mov eax, 1; ret` / `xor eax, eax; ret`), matching all 9 instructions / 24 bytes identically.
 */

class CWorldTimer {
public:
    unsigned int GetWorldTimeHour();
    int GetIsNight();
};

int CWorldTimer::GetIsNight() {
    unsigned int h = GetWorldTimeHour();
    if (h >= 18 && h < 6) {
        return 1;
    }
    return 0;
}
