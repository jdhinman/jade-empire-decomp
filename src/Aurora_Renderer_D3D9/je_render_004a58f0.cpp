// Function: je_render_004a58f0
// Address:  0x004a58f0 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:25:20.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a58f0
/*
 * Notes:
 * CWorldTimer::AddWorldTimes (VA 0x004a58f0, 74 bytes, Aurora_Renderer_D3D9.cpp / Aurora world-clock subsystem) adds two `(day, timeOfDay)` world-time pairs using the timer's configured ticks/milliseconds-per-day modulus, carrying overflow into the output day counter.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CWorldTimer*`): World timer instance (`__thiscall`, cleans 24 bytes via `ret 0x18`):
 *   - `+0x38`: `uint32_t m_nMillisecondsPerDay` (day-length modulus governing valid time-of-day range `[0, m_nMillisecondsPerDay)`).
 * - `nDayA`, `nTimeOfDayA` (`uint32_t`, stack args 1–2): First world-time operand.
 * - `nDayB`, `nTimeOfDayB` (`uint32_t`, stack args 3–4): Second world-time operand.
 * - `pnOutDay`, `pnOutTimeOfDay` (`uint32_t*`, stack args 5–6): Output pointers receiving the summed day and normalized time-of-day.
 * 
 * Algorithm & Edge Cases:
 * 1. Validates `nTimeOfDayA < m_nMillisecondsPerDay` and `nTimeOfDayB < m_nMillisecondsPerDay` using unsigned comparison (`jae`). If either operand is out of range, returns `-2` (`0xfffffffe`) without writing outputs.
 * 2. Stores `*pnOutDay = nDayA + nDayB` and `*pnOutTimeOfDay = nTimeOfDayA + nTimeOfDayB`.
 * 3. If `*pnOutTimeOfDay >= m_nMillisecondsPerDay`, increments `*pnOutDay` by 1 and subtracts `m_nMillisecondsPerDay` from `*pnOutTimeOfDay`.
 * 4. Returns `0` on success. Note: assumes `pnOutDay` and `pnOutTimeOfDay` are non-null and do not alias `this->m_nMillisecondsPerDay`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy /G7`) defers `push edi` past the two validation checks, reloads `[ecx+0x38]` after the output pointer stores due to aliasing, emits `add DWORD PTR [edx], 0x1` under `/G7` tuning, and returns via separate `xor eax, eax; pop esi; ret 0x18` and `mov eax, 0xfffffffe; pop esi; ret 0x18` epilogues.
 */

#include "je_common.h"

class CWorldTimer {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nMillisecondsPerDay;

    int AddWorldTimes(uint32_t nDayA, uint32_t nTimeOfDayA, uint32_t nDayB, uint32_t nTimeOfDayB, uint32_t* pnOutDay, uint32_t* pnOutTimeOfDay);
};

int CWorldTimer::AddWorldTimes(uint32_t nDayA, uint32_t nTimeOfDayA, uint32_t nDayB, uint32_t nTimeOfDayB, uint32_t* pnOutDay, uint32_t* pnOutTimeOfDay) {
    if (nTimeOfDayA >= m_nMillisecondsPerDay || nTimeOfDayB >= m_nMillisecondsPerDay) {
        return -2;
    }
    *pnOutDay = nDayA + nDayB;
    *pnOutTimeOfDay = nTimeOfDayA + nTimeOfDayB;
    if (*pnOutTimeOfDay >= m_nMillisecondsPerDay) {
        (*pnOutDay)++;
        *pnOutTimeOfDay -= m_nMillisecondsPerDay;
    }
    return 0;
}
