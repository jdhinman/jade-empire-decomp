// Function: je_render_004a5fc0
// Address:  0x004a5fc0 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:04:36.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5fc0
/*
 * Notes:
 * CWorldTimer::CWorldTimer() initializes the Aurora engine's in-game world clock/calendar timer from the high-resolution system timer (`CExoTimers::GetHighResTimer`).
 * 
 * Parameters & Struct Layout (this in ecx, returns this in eax):
 * - `+0x00` (`unsigned __int64 m_nStartTime`): zero-initialized
 * - `+0x08` (`unsigned __int64 m_nLastTime`): zero-initialized, then set to current high-res timer
 * - `+0x10` (`unsigned __int64 m_nCurrentTime`): set to `m_nLastTime`
 * - `+0x18` (`unsigned __int64 m_nAccumTime`): zero-initialized, then set to `m_nLastTime`
 * - `+0x20` (`int m_bPaused`): set to `0`
 * - `+0x2c` (`int m_nCalendarDayOffset`): negated initial day count (`-(int)(nMillis / m_nMillisPerDay)`)
 * - `+0x30` (`int m_nTimeOfDayOffset`): negated initial time-of-day remainder (`-(int)(nMillis % m_nMillisPerDay)`)
 * - `+0x34` (`unsigned char m_nMinutesPerHour`): `60` (`0x3c`)
 * - `+0x38` (`unsigned int m_nMillisPerDay`): `0x61c46800`
 * - `+0x3c` (`unsigned int m_nMillisPerHour`): `36000000` (`0x2255100`)
 * 
 * Algorithm & Compiler Codegen (MSVC 7.1 /O2):
 * - Queries `g_pExoBase->m_pTimers->GetHighResTimer()` (returning 64-bit ticks in `edx:eax`), stores to `m_nLastTime`, and copies `m_nLastTime` into `m_nCurrentTime` and `m_nAccumTime` (causing MSVC to copy `edx` into `ecx` for the subsequent 64-bit stores and dividend push).
 * - Divides by `1000` via CRT `__aulldiv` (`0x6b28e0`), then computes both `nMillis / m_nMillisPerDay` and `nMillis % m_nMillisPerDay`, which MSVC 7.1 fuses into a single CRT `__aulldvrm` (`0x6b4350`) call returning quotient in `edx:eax` and remainder in `ebx:ecx` (explaining the `neg eax` / `neg ecx` and dead high-half spills to `[esp+0x8]`/`[esp+0xc]`).
 */

struct CExoTimers {
    unsigned __int64 GetHighResTimer();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimers* m_pTimers;
};

extern CExoBase* g_pExoBase;

class CWorldTimer {
public:
    unsigned __int64 m_nStartTime;       // +0x00
    unsigned __int64 m_nLastTime;        // +0x08
    unsigned __int64 m_nCurrentTime;     // +0x10
    unsigned __int64 m_nAccumTime;       // +0x18
    int m_bPaused;                       // +0x20
    unsigned char m_pad24[0x8];
    int m_nCalendarDayOffset;            // +0x2c
    int m_nTimeOfDayOffset;              // +0x30
    unsigned char m_nMinutesPerHour;     // +0x34
    unsigned char m_pad35[0x3];
    unsigned int m_nMillisPerDay;        // +0x38
    unsigned int m_nMillisPerHour;       // +0x3c

    CWorldTimer();
};

CWorldTimer::CWorldTimer() {
    m_nLastTime = 0;
    m_nAccumTime = 0;
    m_nStartTime = 0;
    m_nMinutesPerHour = 60;
    m_nMillisPerHour = 36000000;
    m_nMillisPerDay = 0x61c46800;

    m_nLastTime = g_pExoBase->m_pTimers->GetHighResTimer();
    m_nCurrentTime = m_nLastTime;
    m_nAccumTime = m_nLastTime;

    unsigned __int64 nMillis = m_nLastTime / 1000;
    m_nCalendarDayOffset = -(int)(nMillis / m_nMillisPerDay);
    m_nTimeOfDayOffset = -(int)(nMillis % m_nMillisPerDay);
    m_bPaused = 0;
}
