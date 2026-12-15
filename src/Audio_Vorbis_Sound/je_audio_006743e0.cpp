// Function: je_audio_006743e0
// Address:  0x006743e0 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:27:54.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006743e0
/*
 * Notes:
 * SoundAPI_StopSound(unsigned int hSound) (VA 0x006743e0, 367 bytes, SoundAPI.cpp) stops playback of a sound handle, handling dual/reverb channels, wildcard category 15 (all channels), and DirectSound8 buffer muting/stopping.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - CSoundChannelSlot: +0x00 IDirectSoundBuffer8** m_ppBuffers, +0x04 unsigned int m_nSlotFlags (bit 0x100 cleared on stop), +0x08 int m_nNumChannels.
 * - Globals: g_nSoundApiNoSound (0x0088836c), g_bStopSoundReentry (0x00888390, boolean recursion guard).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if hSound == 0xFFFFFFFF, ResolveSoundHandle (0x006708b0) returns NULL, or m_ppBuffers == NULL when audio is active.
 * 2. If reverb/dual flag 0x10 is set and !g_bStopSoundReentry, sets the guard, recursively stops channel 0 (and channel 1 if m_nNumChannels > 1), clears the guard, and returns.
 * 3. If nCategory == 15, loops 0..m_nNumChannels-1 calling SoundAPI_StopSound recursively; otherwise (when not in no-sound mode), validates nCategory < m_nNumChannels and non-NULL buffer, calls SetVolume(-10000) (vtable +0x3c, logs errors at SoundAPI.cpp:6169) and Stop() (vtable +0x48, logs at SoundAPI.cpp:6172).
 * 4. Clears bit 0x100 in m_nSlotFlags (and BYTE PTR [edi+0x5], 0xfe).
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) uses a custom register ABI for static __declspec(noinline) ResolveSoundHandle and expands MAKE_SOUND_HANDLE inline as shift/or bit-packing.
 */

struct IDirectSoundBuffer8 {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V01() = 0;
    virtual void __stdcall V02() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V09() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V11() = 0;
    virtual void __stdcall V12() = 0;
    virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0;
    virtual long __stdcall SetVolume(long lVolume) = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual long __stdcall Stop() = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x328 - 0x0c];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
extern bool g_bStopSoundReentry;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

extern void SoundAPI_LogDirectSoundError(long hr, const char* pFile, int nLine);

static __declspec(noinline) CSoundChannelSlot* ResolveSoundHandle(
    unsigned int hSound,
    unsigned int* pFlags,
    unsigned int* pCategory,
    unsigned int* pIndex)
{
    if (hSound == 0xFFFFFFFF || hSound == 0xFEEEFEEE) {
        return 0;
    }
    *pCategory = hSound >> 28;
    *pFlags = (hSound >> 16) & 0xFFF;
    *pIndex = hSound & 0xFFFF;
    if ((int)*pCategory <= 8 || *pCategory == 15) {
        if ((*pFlags & 1) && (int)*pIndex < 256) {
            return &g_SoundSlotsType1[*pIndex];
        }
        if ((*pFlags & 4) && (int)*pIndex < 256) {
            return (CSoundChannelSlot*)&g_SoundSlotsType4[*pIndex];
        }
        if ((*pFlags & 2) && (int)*pIndex < 256) {
            return &g_SoundSlotsType2[*pIndex];
        }
    }
    return 0;
}

#define MAKE_SOUND_HANDLE(nCategory, nFlags, nIndex) \
    (((((nCategory) << 12) | ((nFlags) & 0xFFF)) << 16) | ((nIndex) & 0xFFFF))

void SoundAPI_StopSound(unsigned int hSound) {
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;

    if (hSound == 0xFFFFFFFF) {
        return;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if (pSlot == 0) {
        return;
    }
    if (g_nSoundApiNoSound != 1 && pSlot->m_ppBuffers == 0) {
        return;
    }

    if ((nFlags & 0x10) != 0 && !g_bStopSoundReentry) {
        g_bStopSoundReentry = true;
        SoundAPI_StopSound(MAKE_SOUND_HANDLE(0, nFlags, nIndex));
        if (pSlot->m_nNumChannels > 1) {
            SoundAPI_StopSound(MAKE_SOUND_HANDLE(1, nFlags, nIndex));
        }
        g_bStopSoundReentry = false;
        return;
    }

    if (nCategory == 15) {
        for (int i = 0; i < pSlot->m_nNumChannels; ++i) {
            SoundAPI_StopSound(MAKE_SOUND_HANDLE(i, nFlags, nIndex));
        }
    } else {
        if (g_nSoundApiNoSound == 1) {
            return;
        }
        if ((int)nCategory < pSlot->m_nNumChannels && pSlot->m_ppBuffers[nCategory] != 0) {
            long hr = pSlot->m_ppBuffers[nCategory]->SetVolume(-10000);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1819);
            }
            hr = pSlot->m_ppBuffers[nCategory]->Stop();
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x181c);
            }
        }
    }

    pSlot->m_nSlotFlags &= ~0x100;
}
