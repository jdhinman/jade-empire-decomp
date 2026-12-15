// Function: je_audio_00673be0
// Address:  0x00673be0 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:26:16.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00673be0
/*
 * Notes:
 * SoundAPI_GetSoundProperty(unsigned int hSound, int nProperty) (VA 0x00673be0, 311 bytes, SoundAPI.cpp) queries one of five runtime properties from an active sound handle in both DirectSound8 hardware mode and silent/no-sound emulation mode.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - nProperty (stack +0x08): property selector (1=volume, 2=pan, 3=frequency, 4=slot field +0x0c, 5=duration at +0x18).
 * - CSoundChannelSlot: +0x00 IDirectSoundBuffer8** m_ppBuffers, +0x0c m_nField0C, +0x14 m_nVolume, +0x18 m_nDuration.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 if hSound == 0xFFFFFFFF, ResolveSoundHandle (0x006708b0) returns NULL, or m_ppBuffers == NULL when g_nSoundApiNoSound (0x0088836c) != 1. Normalizes category 15 to 0.
 * 2. Dispatches on nProperty:
 *    - 1: returns m_nVolume in no-sound mode, else calls IDirectSoundBuffer8::GetVolume (vtable +0x18) and logs errors at SoundAPI.cpp:5520.
 *    - 2: skips 3D sounds (nFlags & 2), returns 0 in no-sound mode, else calls GetPan (vtable +0x1c) and logs at SoundAPI.cpp:5538.
 *    - 3: returns 44100 (0xac44) in no-sound mode, else calls GetFrequency (vtable +0x20) and logs at SoundAPI.cpp:5551.
 *    - 4 / 5: returns slot fields +0x0c / +0x18 directly.
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) coalesces uninitialized lResult into the dead hSound parameter slot ([esp+0x14]) and dwFreq into the dead nIndex slot ([esp+0x0c]), with custom register ABI for static __declspec(noinline) ResolveSoundHandle.
 */

struct IDirectSoundBuffer8 {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V01() = 0;
    virtual void __stdcall V02() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual long __stdcall GetVolume(long* plVolume) = 0;
    virtual long __stdcall GetPan(long* plPan) = 0;
    virtual long __stdcall GetFrequency(unsigned long* pdwFrequency) = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nState;
    int m_nField0C;
    int m_nField10;
    int m_nVolume;
    int m_nDuration;
    unsigned char m_pad1c[0x328 - 0x1c];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nState;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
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

int SoundAPI_GetSoundProperty(unsigned int hSound, int nProperty) {
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;

    if (hSound == 0xFFFFFFFF) {
        return 0;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if (pSlot == 0) {
        return 0;
    }
    if (g_nSoundApiNoSound != 1 && pSlot->m_ppBuffers == 0) {
        return 0;
    }
    if (nCategory == 15) {
        nCategory = 0;
    }

    long lResult;
    if (nProperty == 1) {
        if (g_nSoundApiNoSound == 1) {
            return pSlot->m_nVolume;
        }
        long hr = pSlot->m_ppBuffers[nCategory]->GetVolume(&lResult);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1590);
        }
    } else if (nProperty == 2) {
        if ((nFlags & 2) == 0) {
            if (g_nSoundApiNoSound == 1) {
                return 0;
            }
            long hr = pSlot->m_ppBuffers[nCategory]->GetPan(&lResult);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x15a2);
            }
        }
    } else if (nProperty == 3) {
        if (g_nSoundApiNoSound == 1) {
            return 44100;
        }
        unsigned long dwFreq;
        long hr = pSlot->m_ppBuffers[nCategory]->GetFrequency(&dwFreq);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x15af);
        }
        return (int)dwFreq;
    } else if (nProperty == 4) {
        return pSlot->m_nField0C;
    } else if (nProperty == 5) {
        return pSlot->m_nDuration;
    }

    return lResult;
}
