// Function: je_render_004a5f60
// Address:  0x004a5f60 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:12:35.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5f60
/*
 * Notes:
 * CWorldTimer::GetIsDawn is a __thiscall time-of-day predicate (BioWare Aurora world timer / lighting subsystem, VA 0x004a5f60, 24 bytes) that reports whether the current in-game hour falls within the dawn window [6, 7).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CWorldTimer, forwarded implicitly to CWorldTimer::GetWorldTimeHour (0x004a5c30).
 * - No stack arguments.
 * - Return (EAX): 1 if the current unsigned hour is >= 6 and < 7 (i.e. hour 6), otherwise 0.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutations. Invokes GetWorldTimeHour (0x004a5c30), checks `h >= 6` (`cmp eax, 6; jb`) and `h < 7` (`cmp eax, 7; jae`), and returns 1 on success or 0 on failure. Part of the four-method day/night cycle family alongside GetIsDay (0x004a5f40, [7, 17)), GetIsDusk (0x004a5f80, [17, 18)), and GetIsNight (0x004a5fa0).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, even though [6, 7) is a single-element unsigned interval, writing `if (h >= 6 && h < 7) return 1; return 0;` preserves both explicit `cmp` instructions and dual return epilogues (`mov eax, 1; ret` / `xor eax, eax; ret`), matching all 9 instructions / 24 bytes.
 */

class CWorldTimer {
public:
    unsigned int GetWorldTimeHour();
    int GetIsDawn();
};

int CWorldTimer::GetIsDawn() {
    unsigned int h = GetWorldTimeHour();
    if (h >= 6 && h < 7) {
        return 1;
    }
    return 0;
}
