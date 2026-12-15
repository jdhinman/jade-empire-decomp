// Function: je_render_004a5f40
// Address:  0x004a5f40 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:12:13.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5f40
/*
 * Notes:
 * CWorldTimer::GetIsDay is a __thiscall time-of-day predicate (BioWare Aurora world timer / lighting subsystem, VA 0x004a5f40, 24 bytes) that reports whether the current in-game hour falls within daytime hours [7, 17).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CWorldTimer, forwarded implicitly to CWorldTimer::GetWorldTimeHour (0x004a5c30).
 * - No stack arguments.
 * - Return (EAX): 1 if the current hour is >= 7 and < 17 (0x07..0x10), otherwise 0.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutation. Calls GetWorldTimeHour (0x004a5c30) to obtain the current unsigned hour in EAX, then performs two unsigned bounds checks (`cmp eax, 7; jb` and `cmp eax, 0x11; jae`). Returns 1 when both hold, or 0 otherwise. Part of the four-method day/night cycle family alongside GetIsDawn (0x004a5f60, [6, 7)), GetIsDusk (0x004a5f80, [17, 18)), and GetIsNight (0x004a5fa0).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, writing `if (h >= 7 && h < 17) return 1; return 0;` preserves the two explicit unsigned comparisons and separate return paths (`mov eax, 1; ret` vs `xor eax, eax; ret`), matching all 9 instructions / 24 bytes with zero stack frame overhead.
 */

class CWorldTimer {
public:
    unsigned int GetWorldTimeHour();
    int GetIsDay();
};
int CWorldTimer::GetIsDay() {
    unsigned int h = GetWorldTimeHour();
    if (h >= 7 && h < 17) return 1;
    return 0;
}
