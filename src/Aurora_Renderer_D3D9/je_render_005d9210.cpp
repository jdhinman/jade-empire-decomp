// Function: je_render_005d9210
// Address:  0x005d9210 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:35:35.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9210
/*
 * Notes:
 * Subsystem & Role:
 * `UpdateFrameTimer()` (VA `0x005d9210`, 272 bytes, `Aurora_Renderer_D3D9.cpp`, called by `0x005d9900`) updates the D3D9 renderer's rolling frames-per-second counter, frame timestamp, delta-time clamp, and cumulative elapsed render time.
 * 
 * Globals & Key Constants:
 * - `GetTimeMilliseconds()` (`0x004a3450`): returns current millisecond timestamp as signed `int`.
 * - `g_bTimerInitialized` (`0x0079be08`): one-time initialization guard flag.
 * - `g_nFrameCount` (`0x0079be04`), `g_nSampleStartTime` (`0x0079bdfc`): primary FPS sampling window frame count and start timestamp.
 * - `g_nHalfWindowFrameCount` (`0x0079bdf8`), `g_nHalfWindowStartTime` (`0x0079bdf0`): secondary staggered half-window counters swapped into the primary window every >2 seconds (with >10 frames) or on timer wrap-around.
 * - `g_nCurrentTime` (`0x0079bdf4`), `g_nLastFrameTime` (`0x0079be00`): current and previous frame timestamps.
 * - `g_fDeltaTime` (`0x0075ecd0`), `g_fFramesPerSecond` (`0x0075ecd4`), `g_fTotalTime` (`0x0079bda8`): renderer timing state floats.
 * 
 * Algorithm & Edge Cases:
 * 1. On first invocation (`!g_bTimerInitialized`), resets `g_nFrameCount = 0`, snapshots `GetTimeMilliseconds()` into both `g_nLastFrameTime` and `g_nSampleStartTime`, and sets `g_bTimerInitialized = 1`.
 * 2. Increments both `g_nFrameCount` and `g_nHalfWindowFrameCount`, samples `g_nCurrentTime = GetTimeMilliseconds()`, and computes `dElapsed = (g_nCurrentTime - g_nSampleStartTime) * 0.001` in double precision.
 * 3. Computes `dFps = (dElapsed != 0.0) ? (g_nFrameCount / dElapsed) : -1.0`.
 * 4. If `dElapsed < 0.0` (clock wrap) or `(dElapsed > 2.0 && g_nFrameCount > 10)`, rotates the staggered half-window into the primary window (`g_nSampleStartTime = g_nHalfWindowStartTime`, `g_nFrameCount = g_nHalfWindowFrameCount`), resets `g_nHalfWindowStartTime = GetTimeMilliseconds()`, and zeroes `g_nHalfWindowFrameCount`.
 * 5. If `g_nCurrentTime == g_nLastFrameTime` (zero-millisecond frame), sets `g_fDeltaTime = 0.002f` (`0x3b03126f`). Finally updates `g_nLastFrameTime = g_nCurrentTime`, stores `g_fFramesPerSecond = (float)dFps`, and accumulates `g_fTotalTime += g_fDeltaTime`.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2 /G7):
 * - Uses an 8-byte stack slot (`sub esp, 8`) shared between the integer-to-x87 conversion (`fild DWORD PTR [esp]`) and spilling `dFps` (`fstp QWORD PTR [esp]`) while keeping `dElapsed` on `ST(0)` for `fcom 0.0` / `fcomp 2.0`.
 * - All 59 instructions match 100% including `/G7` `add DWORD PTR [...], 1` and exact x87 `fucompp` / `fcom` / `fcomp` status-word flag tests.
 */

#include "je_common.h"

extern int GetTimeMilliseconds();

extern int g_bTimerInitialized;
extern int g_nFrameCount;
extern int g_nLastFrameTime;
extern int g_nSampleStartTime;
extern int g_nHalfWindowFrameCount;
extern int g_nCurrentTime;
extern int g_nHalfWindowStartTime;
extern float g_fDeltaTime;
extern float g_fFramesPerSecond;
extern float g_fTotalTime;

void UpdateFrameTimer() {
    if (!g_bTimerInitialized) {
        g_nFrameCount = 0;
        int nNow = GetTimeMilliseconds();
        g_nLastFrameTime = nNow;
        g_nSampleStartTime = nNow;
        g_bTimerInitialized = 1;
    }
    g_nFrameCount++;
    g_nHalfWindowFrameCount++;
    g_nCurrentTime = GetTimeMilliseconds();
    double dElapsed = (g_nCurrentTime - g_nSampleStartTime) * 0.001;
    double dFps;
    if (dElapsed != 0.0) {
        dFps = g_nFrameCount / dElapsed;
    } else {
        dFps = -1.0;
    }
    if (dElapsed < 0.0 || (dElapsed > 2.0 && g_nFrameCount > 10)) {
        g_nSampleStartTime = g_nHalfWindowStartTime;
        g_nFrameCount = g_nHalfWindowFrameCount;
        g_nHalfWindowStartTime = GetTimeMilliseconds();
        g_nHalfWindowFrameCount = 0;
    }
    if (g_nCurrentTime == g_nLastFrameTime) {
        g_fDeltaTime = 0.002f;
    }
    g_nLastFrameTime = g_nCurrentTime;
    g_fFramesPerSecond = (float)dFps;
    g_fTotalTime += g_fDeltaTime;
}
