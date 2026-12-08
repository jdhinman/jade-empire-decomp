// Function: je_ai_00424ab0
// Address:  0x00424ab0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:30:40.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424ab0
/*
 * Notes:
 * Time-formatting helper in AI_Pathing_WalkMesh.cpp. It converts a 64-bit microsecond timestamp into wall-clock fields: it reads the engine timer (QueryPerformanceCounter when the timer object is in QPC mode, otherwise GetTickCount()*1000, both scaled to microseconds), adds the 64-bit interval kept at this+0x160 (end) minus this+0x158 (start), truncates to whole seconds (divide by 1000000) and then splits them into hours (divide by the 3600 global at 0x6EC89C), minutes and seconds (divide by the 60 global at 0x6EC898). All three out-pointers are optional; NULL is skipped. The return value is the seconds pointer, not a status, so callers can chain it. Invariants: the interval is unsigned 64-bit, so end < start wraps instead of going negative; the second count is truncated to 32 bits before the hour/minute split, so the hour field wraps after roughly 136 years of uptime. Modding hooks: both divisors are writable .data globals, so a mod can rescale the displayed time (for example a 100-minute hour or a 100-second minute) without touching code; the timer object reached through 0x76C588 controls whether time comes from QPC or GetTickCount, which matters for determinism in replays. Callers at 0x427ae4, 0x4284e3 and 0x55694c use it for elapsed AI/campaign time display and logging.
 */

// Reconstructed time-splitting helper: converts a 64-bit microsecond
// timestamp into hours / minutes / seconds through optional out-pointers.

typedef unsigned __int64 uint64;
typedef unsigned int uint32;

// High-resolution clock object reached through the engine time manager.
struct CEngineTimer
{
    __int64 GetMicroseconds();
};

struct CTimeManager
{
    char pad[4];
    CEngineTimer *m_pTimer;   // +0x4
};

extern CTimeManager *g_pTimeManager;   // 0x76C588
extern uint32 g_nSecondsPerHour;        // 0x6EC89C (3600)
extern uint32 g_nSecondsPerMinute;      // 0x6EC898 (60)

struct CTimeSplitter
{
    char pad[0x158];
    uint64 m_nStart;   // 0x158
    uint64 m_nEnd;     // 0x160

    int *Split(int *pHours, int *pMinutes, int *pSeconds);
};

int *CTimeSplitter::Split(int *pHours, int *pMinutes, int *pSeconds)
{
    uint64 nTotal = (m_nEnd - m_nStart) + (uint64)g_pTimeManager->m_pTimer->GetMicroseconds();
    uint32 nSeconds = (uint32)(nTotal / 1000000);

    uint32 nHours = nSeconds / g_nSecondsPerHour;
    uint32 nRest = nSeconds % g_nSecondsPerHour;
    uint32 nMinutes = nRest / g_nSecondsPerMinute;
    uint32 nSecs = nRest % g_nSecondsPerMinute;

    if (pHours)
        *pHours = nHours;
    if (pMinutes)
        *pMinutes = nMinutes;
    if (pSeconds)
        *pSeconds = nSecs;
    return pSeconds;
}
