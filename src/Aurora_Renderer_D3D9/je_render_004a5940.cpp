// Function: je_render_004a5940
// Address:  0x004a5940 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:56:02.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5940
/*
 * Notes:
 * Calendar timestamp comparator in BioWare's Aurora world timer (`CWorldTimer::CompareCalendarTime`, `__thiscall`, 4 stack parameters: `uint32_t nDayA, uint32_t nTimeOfDayA, uint32_t nDayB, uint32_t nTimeOfDayB`, returning `int`). First validates that both unsigned time-of-day values fall strictly below `this->m_nMillisecondsPerDay` at offset `+0x38`; if either `nTimeOfDayA` or `nTimeOfDayB` is `>= m_nMillisecondsPerDay`, it immediately returns `-2` (`0xfffffffe`) as an invalid-argument sentinel without touching callee-saved registers. Otherwise it performs a lexicographical unsigned comparison of `(nDayA, nTimeOfDayA)` against `(nDayB, nTimeOfDayB)`: returns `1` if timestamp A is later than B, `-1` if A is earlier than B, and `0` if both day and time-of-day are equal. Called across AI, animation, and game-logic timers to test cooldown expiration and scheduled event ordering. Compiler codegen: MSVC 7.1 `/O2` performs shrink-wrapping by deferring `push esi` until after the invalid-time guard, then lowers both unsigned ternaries into branchless carry-flag sequences — `cmp edx, ecx; jbe` followed by `sbb eax, eax` for `(nTimeOfDayA < nTimeOfDayB) ? -1 : 0`, and `cmp esi, eax; jne` followed by `sbb eax, eax; and eax, 2; add eax, -1` for `(nDayA > nDayB) ? 1 : -1`.
 */

#include "je_common.h"

class CWorldTimer {
public:
    unsigned char m_pad000[0x38];
    uint32_t m_nMillisecondsPerDay;

    int CompareCalendarTime(uint32_t nDayA, uint32_t nTimeOfDayA, uint32_t nDayB, uint32_t nTimeOfDayB);
};

int CWorldTimer::CompareCalendarTime(uint32_t nDayA, uint32_t nTimeOfDayA, uint32_t nDayB, uint32_t nTimeOfDayB) {
    if (nTimeOfDayA >= m_nMillisecondsPerDay || nTimeOfDayB >= m_nMillisecondsPerDay) {
        return -2;
    }
    if (nDayA == nDayB) {
        if (nTimeOfDayA > nTimeOfDayB) {
            return 1;
        }
        return (nTimeOfDayA < nTimeOfDayB) ? -1 : 0;
    }
    return (nDayA > nDayB) ? 1 : -1;
}
