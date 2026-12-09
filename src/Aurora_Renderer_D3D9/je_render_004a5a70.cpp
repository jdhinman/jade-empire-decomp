// Function: je_render_004a5a70
// Address:  0x004a5a70 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:00:40.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5a70
/*
 * Notes:
 * CWorldTimer::GetTimeOfDayFromSeconds (0x004a5a70, 193 B) converts a floating-point duration in seconds into a wrapped within-day millisecond timestamp (time of day) relative to the world timer's configured day length.
 * 
 * Parameters & Layout:
 * - this (CWorldTimer*): holds uint32_t m_nSecondsPerDay at offset +0x3C (number of real-time seconds per in-game calendar day).
 * - fSeconds (float): input duration in seconds (callee-cleaned ret 0x4).
 * 
 * Algorithm & Side Effects:
 * 1. Guards negative inputs: if fSeconds < 0.0f, returns 0 immediately.
 * 2. Converts unsigned m_nSecondsPerDay to float (emitting fild + sign-bit check + 2^32 bias add for uint32_t).
 * 3. Fast path: if fSeconds < (float)m_nSecondsPerDay, directly multiplies by 1000.0f and truncates to integer milliseconds.
 * 4. Otherwise copies fSeconds to local fRem and repeatedly subtracts (float)m_nSecondsPerDay while fRem >= (float)m_nSecondsPerDay, then returns (uint32_t)(int)(fRem * 1000.0f). Pure read-only query with no side effects.
 * 
 * Codegen Notes:
 * - Writing (float)m_nSecondsPerDay inline with a separate local float fRem prevents MSVC 7.1 from coalescing the CSE'd day-length float onto the fSeconds parameter slot, preserving the 8-byte stack frame (sub esp, 0x8) and [esp]/[esp+0x4] CSE copy. Under /O2 /G7, both (int)(... * 1000.0f) truncations expand inline via fnstcw / or ah, 0xc / fldcw / fistp / fldcw, matching all 57 instructions byte-for-byte.
 */

#include "je_common.h"

class CWorldTimer {
public:
    uint8_t m_pad00[0x3C];
    uint32_t m_nSecondsPerDay; // +0x3C

    uint32_t GetTimeOfDayFromSeconds(float fSeconds);
};

uint32_t CWorldTimer::GetTimeOfDayFromSeconds(float fSeconds) {
    if (fSeconds < 0.0f) {
        return 0;
    }
    if (fSeconds < (float)m_nSecondsPerDay) {
        return (uint32_t)(int)(fSeconds * 1000.0f);
    }
    float fRem = fSeconds;
    while (fRem >= (float)m_nSecondsPerDay) {
        fRem -= (float)m_nSecondsPerDay;
    }
    return (uint32_t)(int)(fRem * 1000.0f);
}
