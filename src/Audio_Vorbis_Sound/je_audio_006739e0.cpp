// Function: je_audio_006739e0
// Address:  0x006739e0 (499 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:03:32.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006739e0
/*
 * Notes:
 * Subsystem & Role: SoundAPI 2D/buffer sound property setter (SoundAPI.cpp, SoundAPI_SetSoundProperty). Updates volume, pan, or frequency on DirectSound secondary buffers resolved from a packed 32-bit sound handle, supporting multi-channel broadcast and stereo-pair reentry.
 * 
 * Parameters & Data Structures:
 * - hSound (uint32): packed sound handle encoding category (bits 28..31), flags (bits 16..27), and slot index (bits 0..15).
 * - nProperty (int): 1 = Volume (hundredths of a dB), 2 = Pan, 3 = Frequency (Hz).
 * - lValue (long): property value to apply.
 * - CSoundChannelSlot: +0x00 m_ppBuffers (IDirectSoundBuffer8**), +0x08 m_nNumChannels, +0x14 m_lVolume (cached volume).
 * - Globals: g_nSoundApiNoSound (0x88836c), g_bSoundApiReentry (0x888390).
 * 
 * Algorithm & Edge Cases:
 * - Rejects invalid handle 0xFFFFFFFF and unresolved slots via ResolveSoundHandle (0x6708b0).
 * - In no-sound mode (g_nSoundApiNoSound == 1), only caches m_lVolume for property 1 and returns.
 * - For dual-channel flagged handles (nFlags & 0x10) outside reentry, sets g_bSoundApiReentry, recursively updates channel 0 (and channel 1 if m_nNumChannels > 1), then clears the flag.
 * - For broadcast category 15, iterates all channels 0..m_nNumChannels-1 recursively.
 * - Property 1 clamps lValue to [-10000, 0], stores m_lVolume, adds +350 (+3.5 dB) if (nFlags & 0x10) with an upper clamp to 0, and calls IDirectSoundBuffer8::SetVolume (vtable +0x3c, error log line 0x1548).
 * - Property 2 skips 3D-flagged buffers (nFlags & 2) and calls SetPan (+0x40, line 0x1553).
 * - Property 3 clamps lValue to [100, 200000] Hz and calls SetFrequency (+0x44, line 0x155e).
 * 
 * Codegen Details:
 * - Same-TU static __declspec(noinline) ResolveSoundHandle reproduces the exact custom register ABI (ecx/eax/edx + stack); MSVC 7.1 tail-merges all three SoundAPI_LogDirectSoundError calls onto a shared logging block.
 */

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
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
    virtual long __stdcall SetPan(long lPan) = 0;
    virtual long __stdcall SetFrequency(unsigned long dwFrequency) = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x08];
    long m_lVolume;
    unsigned char m_pad18[0x328 - 0x18];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x08];
    long m_lVolume;
    unsigned char m_pad18[0x340 - 0x18];
};

extern int g_nSoundApiNoSound;
extern bool g_bSoundApiReentry;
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

void SoundAPI_SetSoundProperty(unsigned int hSound, int nProperty, long lValue) {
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

    if (g_nSoundApiNoSound == 1) {
        if (nProperty == 1) {
            pSlot->m_lVolume = lValue;
        }
        return;
    }

    if (pSlot->m_ppBuffers == 0) {
        return;
    }

    if ((nFlags & 0x10) != 0 && !g_bSoundApiReentry) {
        g_bSoundApiReentry = true;
        SoundAPI_SetSoundProperty(MAKE_SOUND_HANDLE(0, nFlags, nIndex), nProperty, lValue);
        if (pSlot->m_nNumChannels > 1) {
            SoundAPI_SetSoundProperty(MAKE_SOUND_HANDLE(1, nFlags, nIndex), nProperty, lValue);
        }
        g_bSoundApiReentry = false;
        return;
    }

    if (nCategory == 15) {
        for (int i = 0; i < pSlot->m_nNumChannels; ++i) {
            SoundAPI_SetSoundProperty(MAKE_SOUND_HANDLE(i, nFlags, nIndex), nProperty, lValue);
        }
        return;
    }

    if (nProperty == 1) {
        if (lValue > 0) {
            lValue = 0;
        } else if (lValue < -10000) {
            lValue = -10000;
        }
        pSlot->m_lVolume = lValue;
        if ((nFlags & 0x10) != 0) {
            lValue += 350;
        }
        if (lValue > 0) {
            lValue = 0;
        }
        long hr = pSlot->m_ppBuffers[nCategory]->SetVolume(lValue);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1548);
        }
    } else if (nProperty == 2) {
        if ((nFlags & 2) == 0) {
            long hr = pSlot->m_ppBuffers[nCategory]->SetPan(lValue);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1553);
            }
        }
    } else if (nProperty == 3) {
        if (lValue > 200000) {
            lValue = 200000;
        } else if (lValue < 100) {
            lValue = 100;
        }
        long hr = pSlot->m_ppBuffers[nCategory]->SetFrequency(lValue);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x155e);
        }
    }
}
