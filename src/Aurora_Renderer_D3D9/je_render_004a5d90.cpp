// Function: je_render_004a5d90
// Address:  0x004a5d90 (429 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:23:34.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5d90
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine world clock (`CWorldTimer::SetWorldTime` in `Aurora_Renderer_D3D9.cpp` / timer subsystem). Normalizes caller-supplied hours, minutes, seconds, and milliseconds, advances the calendar date forward if the new time falls earlier than the current time of day or overflows into extra days, and updates the timer's day and millisecond offsets.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CWorldTimer*` in `ecx` (preserved in `esi`); `(int nHours, int nMinutes, int nSeconds, int nMillis)` on stack (`ret 0x10`).
 * - `+0x08` (`m_nElapsedTicks`, `unsigned __int64`): engine tick counter multiplied by `1000` (`__allmul` `0x6b28e0`) and divided/modded by `m_nMillisPerDay` (`__aulldvrm` `0x6b4350`).
 * - `+0x2c` (`m_nDayOffset`, `unsigned int`), `+0x30` (`m_nTimeOffset`, `unsigned int`), `+0x38` (`m_nMillisPerDay`, `unsigned int`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if any of `nHours`, `nMinutes`, `nSeconds`, or `nMillis` is negative.
 * 2. Carries milliseconds into seconds (`/ 1000`, `% 1000`), seconds into minutes (`/ 60`, `% 60`), minutes into hours (`/ 60`, `% 60`), and hours into `nExtraDays` (`/ 10001`, `% 10001`).
 * 3. Fetches current `(nCurDay, nCurTime)` via `GetWorldTime` (`0x4a5b40`) and decomposes `nCurDay` into `(nYear, nMonth, nDay)` using 28 days/month and 12 months/year.
 * 4. If `nExtraDays == 0` and `CompareWorldTimes(nCurDay, nCurTime, nCurDay, nNewTime) == 1` (`0x4a5940`), sets `nExtraDays = 1`.
 * 5. If `nExtraDays > 0`, adds `nExtraDays` with 29-day/12-month carry and aborts if `nYear > 1400`.
 * 6. Computes `(nBaseDays, nBaseTime)` from `(m_nElapsedTicks * 1000) /% m_nMillisPerDay`, stores `m_nDayOffset = nTargetDay - nBaseDays` and `m_nTimeOffset = nTargetTime - nBaseTime`.
 * 
 * Modding & Codegen Notes:
 * Unsigned constant divisions emit MSVC 7.1 magic multipliers (`0x10624dd3` for 1000, `0x88888889` for 60, `0xd1b1b919` for 10001) while signed `%` emits `cdq; idiv`.
 */

class CWorldTimer {
public:
    unsigned char m_pad00[8];
    unsigned __int64 m_nElapsedTicks;
    unsigned char m_pad10[0x1C];
    unsigned int m_nDayOffset;
    unsigned int m_nTimeOffset;
    unsigned char m_pad34[4];
    unsigned int m_nMillisPerDay;

    void GetWorldTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
    unsigned int GetCalendarDayFromAdjustedTime(unsigned int nYear, unsigned int nMonth, unsigned int nDay);
    unsigned int GetTimeOfDayFromAdjustedTime(int nHours, int nMinutes, int nSeconds, int nMillis);
    int CompareWorldTimes(unsigned int nDay1, unsigned int nTime1, unsigned int nDay2, unsigned int nTime2);
    void SetWorldTime(int nHours, int nMinutes, int nSeconds, int nMillis);
};

void CWorldTimer::SetWorldTime(int nHours, int nMinutes, int nSeconds, int nMillis) {
    if (nHours < 0 || nMinutes < 0 || nSeconds < 0 || nMillis < 0) {
        return;
    }
    nSeconds += (unsigned int)nMillis / 1000;
    nMillis %= 1000;
    nMinutes += (unsigned int)nSeconds / 60;
    nSeconds %= 60;
    nHours += (unsigned int)nMinutes / 60;
    nMinutes %= 60;
    unsigned int nExtraDays = (unsigned int)nHours / 10001;
    nHours %= 10001;

    unsigned int nDay, nMonth, nYear;
    {
        unsigned int nCurDay;
        unsigned int nCurTime;
        GetWorldTime(&nCurDay, &nCurTime);
        nDay = nCurDay % 28;
        unsigned int nTotalMonths = nCurDay / 28;
        nMonth = nTotalMonths % 12;
        nYear = nTotalMonths / 12;
        if (nExtraDays == 0) {
            unsigned int nNewTime = GetTimeOfDayFromAdjustedTime(nHours, nMinutes, nSeconds, nMillis);
            if (CompareWorldTimes(nCurDay, nCurTime, nCurDay, nNewTime) == 1) {
                nExtraDays = 1;
            }
        }
    }
    if (nExtraDays > 0) {
        nDay += nExtraDays;
        nMonth += nDay / 29;
        nDay %= 29;
        nYear += nMonth / 12;
        nMonth %= 12;
        if (nYear > 1400) {
            return;
        }
    }

    unsigned int nTargetTime = GetTimeOfDayFromAdjustedTime(nHours, nMinutes, nSeconds, nMillis);
    unsigned __int64 nTotalMillis = m_nElapsedTicks * 1000;
    unsigned int nBaseDays = (unsigned int)(nTotalMillis / m_nMillisPerDay);
    unsigned int nBaseTime = (unsigned int)(nTotalMillis % m_nMillisPerDay);
    unsigned int nTargetDay = GetCalendarDayFromAdjustedTime(nYear, nMonth, nDay);
    m_nDayOffset = nTargetDay - nBaseDays;
    m_nTimeOffset = nTargetTime - nBaseTime;
}
