// Function: je_audio_00675c50
// Address:  0x00675c50 (645 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:31:11.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00675c50
/*
 * Notes:
 * SoundAPI_PauseSound(unsigned int hSound, bool bPause) (VA 0x00675c50, 645 bytes, SoundAPI.cpp) pauses or resumes playback of an active DirectSound8 sound handle, supporting dual/reverb channels and wildcard category 15.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - bPause (stack +0x08): true to pause, false to resume.
 * - CSoundChannelSlot: +0x00 IDirectSoundBuffer8** m_ppBuffers, +0x04 m_nSlotFlags (bit 0x1000 paused, bit 0x200 looping), +0x08 m_nNumChannels, +0x14 m_nVolume.
 * - Globals: g_nSoundApiNoSound (0x0088836c), g_bSoundApiReentry (0x00888390).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if g_nSoundApiNoSound == 1, hSound == 0xFFFFFFFF, ResolveSoundHandle (0x006708b0) returns NULL, or m_ppBuffers == NULL.
 * 2. If dual/reverb flag 0x10 is set and !g_bSoundApiReentry, sets the guard, recursively pauses/resumes channel 0 (and channel 1 if m_nNumChannels > 1), clears the guard, and returns.
 * 3. Pause (bPause == true): for category 15, queries GetStatus on each channel (logs at :5939) and calls SoundAPI_StopSound (0x006743e0) if playing; otherwise queries GetStatus (:5953), mutes via SetVolume(-10000), sets flag 0x1000, and calls Stop (:5961). Always sets flag 0x1000.
 * 4. Resume (bPause == false): requires flag 0x1000; computes bLoop from (m_nSlotFlags & 0x200) || (nFlags & 4); for category 15 plays buffer 0 (:5979), else nudges buffer 0 volume (-15 at :5984, +15 at :5990) around Play (:5987), and clears flag 0x1000.
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) uses a custom register ABI for static __declspec(noinline) ResolveSoundHandle and coalesces a single uninitialized dwStatus into the dead nIndex slot ([esp+0x10]).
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
    virtual long __stdcall GetStatus(unsigned long* pdwStatus) = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V11() = 0;
    virtual long __stdcall Play(unsigned long dwReserved1, unsigned long dwPriority, unsigned long dwFlags) = 0;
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
    int m_nField0C;
    int m_nField10;
    int m_nVolume;
    unsigned char m_pad18[0x328 - 0x18];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
extern bool g_bSoundApiReentry;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

extern void SoundAPI_LogDirectSoundError(long hr, const char* pFile, int nLine);
extern void SoundAPI_StopSound(unsigned int hSound);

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

void SoundAPI_PauseSound(unsigned int hSound, bool bPause) {
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;

    if (g_nSoundApiNoSound == 1) {
        return;
    }
    if (hSound == 0xFFFFFFFF) {
        return;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if (pSlot == 0) {
        return;
    }
    if (pSlot->m_ppBuffers == 0) {
        return;
    }

    if ((nFlags & 0x10) != 0 && !g_bSoundApiReentry) {
        g_bSoundApiReentry = true;
        SoundAPI_PauseSound(MAKE_SOUND_HANDLE(0, nFlags, nIndex), bPause);
        if (pSlot->m_nNumChannels > 1) {
            SoundAPI_PauseSound(MAKE_SOUND_HANDLE(1, nFlags, nIndex), bPause);
        }
        g_bSoundApiReentry = false;
        return;
    }

    if (bPause) {
        unsigned long dwStatus;
        if (nCategory == 15) {
            for (int i = 0; i < pSlot->m_nNumChannels; ++i) {
                long hr = pSlot->m_ppBuffers[i]->GetStatus(&dwStatus);
                if (hr != 0) {
                    SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1733);
                }
                if (dwStatus & 1) {
                    SoundAPI_StopSound(MAKE_SOUND_HANDLE(i, nFlags, nIndex));
                }
            }
        } else {
            long hr = pSlot->m_ppBuffers[nCategory]->GetStatus(&dwStatus);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1741);
            }
            if (dwStatus & 1) {
                pSlot->m_ppBuffers[nCategory]->SetVolume(-10000);
                pSlot->m_nSlotFlags |= 0x1000;
                hr = pSlot->m_ppBuffers[nCategory]->Stop();
                if (hr != 0) {
                    SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1749);
                }
            }
        }
        pSlot->m_nSlotFlags |= 0x1000;
    } else {
        if ((pSlot->m_nSlotFlags & 0x1000) == 0) {
            return;
        }
        bool bLoop = ((pSlot->m_nSlotFlags & 0x200) != 0) || ((nFlags & 4) != 0);
        if (nCategory == 15) {
            long hr = pSlot->m_ppBuffers[0]->Play(0, 0, bLoop ? 1 : 0);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x175b);
            }
        } else {
            long hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume - 15);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1760);
            }
            hr = pSlot->m_ppBuffers[nCategory]->Play(0, 0, bLoop ? 1 : 0);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1763);
            }
            hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume + 15);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1766);
            }
        }
        pSlot->m_nSlotFlags &= ~0x1000;
    }
}
