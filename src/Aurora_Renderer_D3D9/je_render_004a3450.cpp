// Function: je_render_004a3450
// Address:  0x004a3450 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:59:48.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a3450
/*
 * Notes:
 * Returns elapsed high-resolution time in milliseconds (`GetHighResTimeMs`) using the Win32 performance counter, falling back to `timeGetTime()` if hardware performance counters are unavailable.
 * 
 * Global State:
 * - `g_bPerfCounterInitialized` (`bool` at `0x76c958`): One-time initialization guard.
 * - `g_nStartPerfCount` (`__int64` at `0x76c950`): Baseline 64-bit counter captured on first invocation.
 * 
 * Algorithm & Side Effects:
 * 1. On the first call (`!g_bPerfCounterInitialized`), samples `QueryPerformanceCounter(&g_nStartPerfCount)` and sets `g_bPerfCounterInitialized = true`.
 * 2. Queries `QueryPerformanceFrequency(&nFreq)` and `QueryPerformanceCounter(&nNow)`.
 * 3. If both calls succeed, computes `((nNow - g_nStartPerfCount) * 1000LL) / nFreq` using 64-bit signed arithmetic (`__allmul` + `__alldiv`) and returns the lower 32 bits (`unsigned int`).
 * 4. If either performance counter API fails, falls back to Win32 `timeGetTime()`.
 */

extern "C" {
    __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64* lpPerformanceCount);
    __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64* lpFrequency);
    __declspec(dllimport) unsigned int __stdcall timeGetTime();
}

extern bool g_bPerfCounterInitialized;
extern __int64 g_nStartPerfCount;

unsigned int GetHighResTimeMs() {
    if (!g_bPerfCounterInitialized) {
        QueryPerformanceCounter(&g_nStartPerfCount);
        g_bPerfCounterInitialized = true;
    }
    __int64 nFreq;
    __int64 nNow;
    if (QueryPerformanceFrequency(&nFreq) && QueryPerformanceCounter(&nNow)) {
        return (unsigned int)(((nNow - g_nStartPerfCount) * 1000LL) / nFreq);
    }
    return timeGetTime();
}
