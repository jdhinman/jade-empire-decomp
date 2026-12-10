// Function: je_render_004a5b80
// Address:  0x004a5b80 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:42:47.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5b80
/*
 * Notes:
 * CWorldTimer::SubtractWorldTimes (VA 0x004a5b80, 110 bytes, Aurora_Renderer_D3D9.cpp) computes the elapsed difference between two Aurora world timestamps `(day, millisecond)` with underflow borrowing across `m_nMsPerDay`.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CWorldTimer` instance with `uint32_t m_nMsPerDay` at +0x38.
 * - `nDayA`, `nMsA` (stack +0x04/+0x08): Minuend world timestamp.
 * - `nDayB`, `nMsB` (stack +0x0C/+0x10): Subtrahend world timestamp.
 * - `pnOutDay`, `pnOutMs` (stack +0x14/+0x18, `ret 0x18`): Output pointers receiving the resulting day and millisecond delta.
 * 
 * Algorithm & Side Effects:
 * 1. Calls inlined `CompareWorldTimes(nDayA, nMsA, nDayB, nMsB)`: if both `nMsA < m_nMsPerDay` and `nMsB < m_nMsPerDay` and `(nDayA, nMsA) < (nDayB, nMsB)`, zeroes both outputs and returns `-2` (`0xFFFFFFFE`).
 * 2. Otherwise computes `*pnOutDay = nDayA - nDayB` and `*pnOutMs = nMsA - nMsB`.
 * 3. If unsigned underflow caused `*pnOutMs >= m_nMsPerDay`, decrements `*pnOutDay` and adds `m_nMsPerDay` to `*pnOutMs`.
 * 4. Returns `0` on success.
 * 
 * Modding & Codegen Notes:
 * Inlining the 3-way `CompareWorldTimes` helper (`-1`/`0`/`+1`) with `nDayA == nDayB` checked first reproduces MSVC 7.1's exact `jne` -> `ja` branch structure and places the `-2` error path at the function tail.
 */

#include "je_common.h"

class CWorldTimer {
public:
    unsigned char m_pad00[0x38];
    uint32_t m_nMsPerDay;

    int CompareWorldTimes(uint32_t nDayA, uint32_t nMsA, uint32_t nDayB, uint32_t nMsB) {
        if (nMsA >= m_nMsPerDay || nMsB >= m_nMsPerDay) {
            return 1;
        }
        if (nDayA == nDayB) {
            if (nMsA > nMsB) {
                return 1;
            }
            if (nMsA < nMsB) {
                return -1;
            }
            return 0;
        }
        if (nDayA > nDayB) {
            return 1;
        }
        return -1;
    }

    int SubtractWorldTimes(uint32_t nDayA, uint32_t nMsA, uint32_t nDayB, uint32_t nMsB, uint32_t* pnOutDay, uint32_t* pnOutMs);
};

int CWorldTimer::SubtractWorldTimes(uint32_t nDayA, uint32_t nMsA, uint32_t nDayB, uint32_t nMsB, uint32_t* pnOutDay, uint32_t* pnOutMs) {
    if (CompareWorldTimes(nDayA, nMsA, nDayB, nMsB) < 0) {
        *pnOutDay = 0;
        *pnOutMs = 0;
        return -2;
    }
    *pnOutDay = nDayA - nDayB;
    *pnOutMs = nMsA - nMsB;
    if (*pnOutMs >= m_nMsPerDay) {
        (*pnOutDay)--;
        *pnOutMs += m_nMsPerDay;
    }
    return 0;
}
