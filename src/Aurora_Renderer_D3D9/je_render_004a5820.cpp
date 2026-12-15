// Function: je_render_004a5820
// Address:  0x004a5820 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:12:14.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5820
/*
 * Notes:
 * CWorldTimer::SetWorldTime(uint32_t nCalendarDay, uint32_t nTimeOfDay, int bUpdateTimer) sets the in-game world clock to a target calendar day and millisecond time-of-day by recalibrating the timer's additive day and time-of-day offsets relative to its underlying monotonic 64-bit microsecond counter.
 * 
 * Using the __thiscall convention (ret 0xc), the method first checks whether bUpdateTimer == 1; if so, it calls AdvanceTime(1.0f) to bring the internal 64-bit counter m_nCurrentTimeUsec (+0x08) up to date at normal 1.0x time scale. It then converts m_nCurrentTimeUsec to milliseconds via unsigned 64-bit division by 1000 (emitting the CRT helper __aulldiv) and divides that millisecond total by the 32-bit day duration m_nMillisecondsPerDay (+0x38, zero-extended to 64 bits) to obtain both the current elapsed day count (quotient) and elapsed milliseconds within the current day (remainder). Finally, it stores (nCalendarDay - nCurrentDay) into m_nCalendarDayOffset (+0x2c) and (nTimeOfDay - nCurrentTimeOfDay) into m_nTimeOfDayOffset (+0x30).
 * 
 * Under MSVC 7.1 /O2 /Oy, computing both quotient and remainder on the same 64-bit unsigned operands causes the compiler to emit a single __aulldvrm call returning the quotient in EDX:EAX and remainder in EBX:ECX, spilling the unused upper 32-bit halves onto an 8-byte local stack frame before subtracting the low 32-bit halves from the target parameters.
 */

#include "je_common.h"

class CWorldTimer {
public:
    void AdvanceTime(float fTimeScale);
    void SetWorldTime(uint32_t nCalendarDay, uint32_t nTimeOfDay, int bUpdateTimer);

    uint8_t m_pad00[0x8];
    uint64_t m_nCurrentTimeUsec;     // 0x08
    uint8_t m_pad10[0x1c];
    uint32_t m_nCalendarDayOffset;   // 0x2c
    uint32_t m_nTimeOfDayOffset;     // 0x30
    uint32_t m_nPad34;               // 0x34
    uint32_t m_nMillisecondsPerDay;  // 0x38
};

void CWorldTimer::SetWorldTime(uint32_t nCalendarDay, uint32_t nTimeOfDay, int bUpdateTimer)
{
    if (bUpdateTimer == 1) {
        AdvanceTime(1.0f);
    }

    uint64_t nTimeMs = m_nCurrentTimeUsec / 1000;
    uint32_t nCurrentDay = (uint32_t)(nTimeMs / m_nMillisecondsPerDay);
    uint32_t nCurrentTimeOfDay = (uint32_t)(nTimeMs % m_nMillisecondsPerDay);
    m_nCalendarDayOffset = nCalendarDay - nCurrentDay;
    m_nTimeOfDayOffset = nTimeOfDay - nCurrentTimeOfDay;
}
