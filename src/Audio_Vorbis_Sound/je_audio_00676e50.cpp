// Function: je_audio_00676e50
// Address:  0x00676e50 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:32:24.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676e50
/*
 * Notes:
 * CSoundChannel::AccumulateVoiceCounts (Audio_Sound.cpp, 0x00676e50) tallies active vs. inactive audio voices on a sound channel by incrementing one of two caller-supplied integer counters.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CSoundChannel*): m_pVoice (+0x20, CSoundVoice*) points to the voice descriptor attached to this channel.
 * - CSoundVoice: m_pState (+0x04, int*) points to the voice's active/playing state word; m_nEnabled (+0x18, int) indicates whether the voice is active/valid for counting.
 * - pActiveCount (int*, `[esp+0x4]`): incremented when `*m_pVoice->m_pState != 0`.
 * - pInactiveCount (int*, `[esp+0x8]`): incremented when `*m_pVoice->m_pState == 0`.
 * 
 * Algorithm & Side Effects:
 * Checks `m_pVoice != 0 && m_pVoice->m_nEnabled != 0`; if either is zero, returns immediately without modifying either counter. Otherwise dereferences `m_pVoice->m_pState` and increments `*pActiveCount` if non-zero, or `*pInactiveCount` if zero.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /G7) tail-merges the two `(*pCounter)++` branches into a single `add DWORD PTR [eax], 0x1` (using `/G7` `add` rather than `inc`), hoisting `mov eax, DWORD PTR [esp+0x4]` before `jne` (between `cmp [eax], 0` and `jne`) and overwriting `eax` with `[esp+0x8]` on the fall-through path, matching all 12 instructions byte-for-byte with `stack_delta == 0`.
 */

struct CSoundVoice {
    int m_nField00;
    int* m_pState;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    int m_nEnabled;
};

class CSoundChannel {
public:
    int m_pad00[8];
    CSoundVoice* m_pVoice;
    void AccumulateVoiceCounts(int* pActiveCount, int* pInactiveCount);
};

void CSoundChannel::AccumulateVoiceCounts(int* pActiveCount, int* pInactiveCount)
{
    if (m_pVoice != 0 && m_pVoice->m_nEnabled != 0) {
        if (*m_pVoice->m_pState != 0) {
            (*pActiveCount)++;
        } else {
            (*pInactiveCount)++;
        }
    }
}
