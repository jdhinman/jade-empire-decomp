// Function: je_render_004a5f80
// Address:  0x004a5f80 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:12:59.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5f80
/*
 * Notes:
 * CWorldTimer::GetIsDusk is a __thiscall time-of-day predicate (BioWare Aurora world timer / lighting subsystem, VA 0x004a5f80, 24 bytes) that reports whether the current in-game hour falls within the dusk window [17, 18).
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CWorldTimer, forwarded implicitly to CWorldTimer::GetWorldTimeHour (0x004a5c30).
 * - No stack arguments.
 * - Return (EAX): 1 if the current unsigned hour is >= 17 (0x11) and < 18 (0x12), i.e. hour 17, otherwise 0.
 * 
 * Algorithm & Side Effects:
 * Read-only query with no state mutations. Invokes GetWorldTimeHour (0x004a5c30), checks `h >= 17` (`cmp eax, 0x11; jb`) and `h < 18` (`cmp eax, 0x12; jae`), and returns 1 on success or 0 otherwise. Part of the four-method day/night cycle family alongside GetIsDay (0x004a5f40, [7, 17)), GetIsDawn (0x004a5f60, [6, 7)), and GetIsNight (0x004a5fa0).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, writing `if (h >= 17 && h < 18) return 1; return 0;` emits both explicit unsigned comparisons and separate return epilogues (`mov eax, 1; ret` / `xor eax, eax; ret`), matching all 9 instructions / 24 bytes with zero stack frame overhead.
 */

class CWorldTimer {
public:
    unsigned int GetWorldTimeHour();
    int GetIsDusk();
};

int CWorldTimer::GetIsDusk() {
    unsigned int h = GetWorldTimeHour();
    if (h >= 17 && h < 18) {
        return 1;
    }
    return 0;
}
