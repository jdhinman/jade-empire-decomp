// Function: je_game_0068f7e0
// Address:  0x0068f7e0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:19:25.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068f7e0
/*
 * Notes:
 * Allocates a free or stealable voice slot from the 30-voice audio pool and starts sound playback on that slot (CSoundVoicePool::SpawnVoice, __thiscall, 7 stack arguments, returns handle/status int). CSoundVoicePool embeds an inline array m_aSlots[30] of 360-byte (0x168 = 90 dwords) CSoundVoiceSlot records spanning offsets +0x0000..+0x2a2f, immediately followed by the round-robin index m_nNextSlotIndex at offset +0x2a30. It calls AllocateVoiceSlot(m_aSlots, 30, &m_aSlots[m_nNextSlotIndex], &m_nNextSlotIndex) to find an available voice slot starting from the current ring position. If AllocateVoiceSlot returns -1 (no slot available and priority insufficient to steal), SpawnVoice returns 0 immediately. Otherwise it forwards all seven playback parameters directly to m_aSlots[nSlotIndex].StartVoice(...) and returns the resulting voice status or handle. Compiler notes: MSVC 7.1 computes the 360-byte stride (0x168) using shift-subtract-lea ((idx << 4) - idx) * 3 * 8 for both the current-slot pointer argument and the selected slot this-pointer.
 */

struct CSoundVoiceSlot {
    int m_aData[90];

    int StartVoice(int nSoundDef, int nPriority, int nVolume, int nPitch, int nPan, int nFlags, int nUserData);
};

class CSoundVoicePool {
public:
    CSoundVoiceSlot m_aSlots[30];
    int m_nNextSlotIndex;

    int AllocateVoiceSlot(CSoundVoiceSlot* pSlots, int nMaxSlots, CSoundVoiceSlot* pCurrentSlot, int* pNextIndex);
    int SpawnVoice(int nSoundDef, int nPriority, int nVolume, int nPitch, int nPan, int nFlags, int nUserData);
};

int CSoundVoicePool::SpawnVoice(int nSoundDef, int nPriority, int nVolume, int nPitch, int nPan, int nFlags, int nUserData) {
    int nSlotIndex = AllocateVoiceSlot(m_aSlots, 30, &m_aSlots[m_nNextSlotIndex], &m_nNextSlotIndex);
    if (nSlotIndex != -1) {
        return m_aSlots[nSlotIndex].StartVoice(nSoundDef, nPriority, nVolume, nPitch, nPan, nFlags, nUserData);
    }
    return 0;
}
