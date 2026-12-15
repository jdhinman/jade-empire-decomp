// Function: je_audio_00677a30
// Address:  0x00677a30 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:24:43.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677a30
/*
 * Notes:
 * CAudioRingPool::AdvanceAll (0x00677a30, 161 bytes, Audio_Sound.cpp) advances all five sliding-window ring buffers used by the audio subsystem to throttle concurrent sound categories per tick.
 * 
 * Struct layout (CAudioRingPool, 0x64 bytes = 5 x CAudioRingSlot at stride 0x14):
 * - +0x00 (int* m_pSamples): circular sample buffer (20 ints = 0x50 bytes, allocated in constructor 0x00677980).
 * - +0x04 (int m_nHead): current ring write index (0..m_nCapacity-1).
 * - +0x08 (int m_nSum): running sum of samples currently in the window.
 * - +0x0c (int m_nCapacity): ring length (20 entries).
 * - +0x10 (int m_nLimit): per-category limit (2 for slots 0..3, 3 for slot 4).
 * 
 * Algorithm & side effects:
 * Loops i = 0..4 calling CAudioRingSlot::Advance(): increments m_nHead, wraps to 0 at m_nCapacity, subtracts expiring m_pSamples[m_nHead] from m_nSum, and zeros that bucket for new RecordEvent (0x00677ae0) counts.
 * 
 * Compiler codegen:
 * MSVC 7.1 (/O2 /G7) auto-unrolls the 5-iteration loop and inlines Advance(), hoisting 1 (edx) and 0 (esi) and using add instead of inc. Loop auto-unrolling (rather than manual unrolling) reproduces the exact index-before-base load order in slots 1..3.
 */

#include "je_common.h"

struct CAudioRingSlot {
    int* m_pSamples;
    int  m_nHead;
    int  m_nSum;
    int  m_nCapacity;
    int  m_nLimit;

    inline void Advance()
    {
        m_nHead++;
        if (m_nHead == m_nCapacity)
            m_nHead = 0;
        m_nSum -= m_pSamples[m_nHead];
        m_pSamples[m_nHead] = 0;
    }
};

struct CAudioRingPool {
    CAudioRingSlot m_aSlots[5];

    void AdvanceAll();
};

void CAudioRingPool::AdvanceAll()
{
    for (int i = 0; i < 5; ++i)
    {
        m_aSlots[i].Advance();
    }
}
