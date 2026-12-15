// Function: je_render_004a5770
// Address:  0x004a5770 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:02:31.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5770
/*
 * Notes:
 * Subsystem: World Timer / Aurora Calendar Conversion (Aurora_Renderer_D3D9.cpp / CWorldTimer).
 * Role: CWorldTimer::GetDayFromCalendar converts a validated (year, month, day) Aurora calendar date into a linear day count using the BioWare Aurora calendar constants of 12 months per year and 28 days per month (336 days per year).
 * 
 * Parameters & Conventions (__thiscall, ret 0xC, this unused):
 * - nYear (uint32_t): calendar year; accepted when <= 1400 (0x578), otherwise contributes 0 days.
 * - nMonth (uint32_t): 0-based month index; accepted when <= 11 (0x0B), otherwise contributes 0 days.
 * - nDay (uint32_t): day offset; accepted when <= 28 (0x1C), otherwise contributes 0 days.
 * - Return (EAX): total accumulated day count (uint32_t).
 * 
 * Algorithm & Codegen:
 * Evaluates nTotalDays = (nYear <= 1400) ? (nYear * 336) : 0, then conditionally adds nMonth * 28 when nMonth <= 11 and nDay when nDay <= 28. All three range checks use unsigned cmp/ja. Under MSVC 7.1 (/O2 /G7), constant multiplication by 336 lowers to lea eax,[ecx*8]; sub eax,ecx; lea eax,[eax+eax*2]; shl eax,4 (7*3*16) and multiplication by 28 lowers to lea edx,[ecx*8]; sub edx,ecx; lea eax,[eax+edx*4] (7*4), while the ternary emits xor eax,eax in the else branch after jmp.
 */

#include "je_common.h"

class CWorldTimer {
public:
    uint32_t GetDayFromCalendar(uint32_t nYear, uint32_t nMonth, uint32_t nDay);
};

uint32_t CWorldTimer::GetDayFromCalendar(uint32_t nYear, uint32_t nMonth, uint32_t nDay) {
    uint32_t nTotalDays = (nYear <= 1400) ? (nYear * 336) : 0;
    if (nMonth <= 11) {
        nTotalDays += nMonth * 28;
    }
    if (nDay <= 28) {
        nTotalDays += nDay;
    }
    return nTotalDays;
}
