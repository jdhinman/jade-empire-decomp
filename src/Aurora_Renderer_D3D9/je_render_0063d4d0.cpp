// Function: je_render_0063d4d0
// Address:  0x0063d4d0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:32:54.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d4d0
/*
 * Notes:
 * Renderer-side batch statistics helper (Aurora_Renderer_D3D9.cpp). It receives a batch/subsystem index, looks up a 16-bit component array through m_pData[idx] and an element count through m_pCounts[idx] (the count is in bytes, so it is halved for 2-byte elements). It scans the array once computing the minimum and maximum value; the maximum starts at 0 and the minimum at 0xFFFF, so an empty array keeps those sentinels. It writes the minimum into m_pMins[idx] and the inclusive span (max-min+1) into m_pRanges[idx], which downstream code uses to size or pack index ranges. Calling convention is __thiscall with one stack argument (ret 4); ECX holds this, EBX the argument (reused as the array index), EBP the element pointer, ESI the element count, EDI the running minimum, and the running maximum lives in the reused argument stack slot [esp+0x14]. No calls, no globals, no FPU; all fields are int* arrays at +0x38/+0x3c/+0x40/+0x44.
 */

#include "je_common.h"

struct JE_Renderer6 {
    char pad[0x38];
    int* m_pCounts;  // +0x38
    int* m_pMins;    // +0x3c
    int* m_pRanges;  // +0x40
    int* m_pData;    // +0x44

    void Sub(int idx);
};

void JE_Renderer6::Sub(int idx) {
    unsigned short* p = (unsigned short*)m_pData[idx];
    unsigned short maxv = 0;
    unsigned short minv = 0xFFFF;
    for (unsigned i = 0; i < ((unsigned)m_pCounts[idx] >> 1); ++i) {
        unsigned short v = p[i];
        if (minv > v) minv = v;
        if (maxv < v) maxv = v;
    }
    m_pMins[idx] = minv;
    m_pRanges[idx] = maxv - minv + 1;
}
