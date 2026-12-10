// Function: je_crt_0066ca20
// Address:  0x0066ca20 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:21:35.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066ca20
/*
 * Notes:
 * CSoundMixer::StopChannel halts playback on an active audio channel owned by the mixer and optionally unregisters and releases the channel handle.
 * 
 * Parameters: CSoundChannel* pChannel (target channel object) and int bRelease (when non-zero, clears the channel's slot in the mixer and releases the channel handle).
 * 
 * Key fields on CSoundChannel: m_pBuffer (+0x04), m_nChannelId (+0x08), m_bPlaying (+0x18), and m_nSlotIndex (+0x1C). On CSoundMixer, m_aSlots resides at offset +0x344.
 * 
 * Algorithm: validates that pChannel, pChannel->m_pBuffer, and pChannel->m_bPlaying are all non-zero, then confirms that *m_aSlots.GetSlot(pChannel->m_nSlotIndex) equals pChannel. When valid, it invokes pChannel->m_pBuffer->StopPlayback(pChannel->m_nChannelId) and clears pChannel->m_bPlaying to 0. If bRelease is non-zero, it calls ClearSlot(pChannel->m_nSlotIndex) on the mixer followed by pChannel->ReleaseHandle().
 * 
 * Under MSVC 7.1 /O2, preserving pChannel in esi and this in edi across all guard checks and member calls reproduces all 32 instructions with zero stack delta.
 */

class CSoundBuffer {
public:
    void StopPlayback(int nChannel);
};

struct CSoundChannel {
    int m_nPad0;
    CSoundBuffer* m_pBuffer;
    int m_nChannelId;
    int m_nPadC[3];
    int m_bPlaying;
    int m_nSlotIndex;

    void ReleaseHandle();
};

class CChannelSlotTable {
public:
    CSoundChannel** GetSlot(int nSlotIndex);
};

class CSoundMixer {
public:
    int m_nPad0[209];
    CChannelSlotTable m_aSlots;

    CSoundChannel* GetChannel(int nIdx) { return *m_aSlots.GetSlot(nIdx); }
    void ClearSlot(int nSlotIndex);
    void StopChannel(CSoundChannel* pChannel, int bRelease);
};

void CSoundMixer::StopChannel(CSoundChannel* pChannel, int bRelease) {
    if (pChannel != 0 && pChannel->m_pBuffer != 0 && pChannel->m_bPlaying != 0) {
        if (GetChannel(pChannel->m_nSlotIndex) == pChannel) {
            pChannel->m_pBuffer->StopPlayback(pChannel->m_nChannelId);
            pChannel->m_bPlaying = 0;
            if (bRelease != 0) {
                ClearSlot(pChannel->m_nSlotIndex);
                pChannel->ReleaseHandle();
            }
        }
    }
}
