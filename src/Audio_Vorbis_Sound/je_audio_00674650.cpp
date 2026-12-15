// Function: je_audio_00674650
// Address:  0x00674650 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:29:20.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674650
/*
 * Notes:
 * SoundAPI_Set3DSoundDistances(unsigned int hSound, float fMinDistance, float fMaxDistance) (VA 0x00674650, 389 bytes, SoundAPI.cpp) configures the DirectSound8 3D attenuation minimum and maximum distances for a 3D sound handle.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - fMinDistance (stack +0x08): minimum distance (DS3D_IMMEDIATE apply flag = 0).
 * - fMaxDistance (stack +0x0c): maximum distance (DS3D_IMMEDIATE apply flag = 0).
 * - CSoundChannelSlot: +0x00 IDirectSoundBuffer8** m_ppBuffers, +0x08 int m_nNumChannels.
 * - Globals: g_nSoundApiNoSound (0x0088836c), g_bSoundApiReentry (0x00888390), IID_IDirectSound3DBuffer (0x00715aa8).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if g_nSoundApiNoSound == 1, hSound == 0xFFFFFFFF, ResolveSoundHandle (0x006708b0) returns NULL, nCategory == 15, or m_ppBuffers == NULL.
 * 2. If dual/reverb flag 0x10 is set and !g_bSoundApiReentry, sets the guard, recursively updates channel 0 (and channel 1 if m_nNumChannels > 1) via MAKE_SOUND_HANDLE, clears the guard, and returns.
 * 3. Requires 3D flag 0x02, queries IID_IDirectSound3DBuffer (vtable +0x00, logs at SoundAPI.cpp:6361), calls SetMinDistance (vtable +0x44, logs at :6370), SetMaxDistance (vtable +0x40, logs at :6377), and Release (vtable +0x08, logs non-zero return at :6380).
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) forwards float parameters via GPR mov/push, coalesces uninitialized p3DBuffer into the dead nCategory stack slot ([esp+0x8]), and generates custom register ABI for static __declspec(noinline) ResolveSoundHandle.
 */

struct SGuid {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct IDirectSound3DBuffer {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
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
    virtual void __stdcall V15() = 0;
    virtual long __stdcall SetMaxDistance(float flMaxDistance, unsigned long dwApply) = 0;
    virtual long __stdcall SetMinDistance(float flMinDistance, unsigned long dwApply) = 0;
};

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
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
extern bool g_bSoundApiReentry;
extern const SGuid IID_IDirectSound3DBuffer;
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

void SoundAPI_Set3DSoundDistances(unsigned int hSound, float fMinDistance, float fMaxDistance) {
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
    if (nCategory == 15) {
        return;
    }
    if (pSlot->m_ppBuffers == 0) {
        return;
    }

    if ((nFlags & 0x10) != 0 && !g_bSoundApiReentry) {
        g_bSoundApiReentry = true;
        SoundAPI_Set3DSoundDistances(MAKE_SOUND_HANDLE(0, nFlags, nIndex), fMinDistance, fMaxDistance);
        if (pSlot->m_nNumChannels > 1) {
            SoundAPI_Set3DSoundDistances(MAKE_SOUND_HANDLE(1, nFlags, nIndex), fMinDistance, fMaxDistance);
        }
        g_bSoundApiReentry = false;
        return;
    }

    if ((nFlags & 2) == 0) {
        return;
    }

    IDirectSound3DBuffer* p3DBuffer;
    long hr = pSlot->m_ppBuffers[nCategory]->QueryInterface(IID_IDirectSound3DBuffer, (void**)&p3DBuffer);
    if (hr != 0) {
        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x18d9);
    }
    if (p3DBuffer != 0) {
        hr = p3DBuffer->SetMinDistance(fMinDistance, 0);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x18e2);
        }
        hr = p3DBuffer->SetMaxDistance(fMaxDistance, 0);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x18e9);
        }
        unsigned long nRef = p3DBuffer->Release();
        if (nRef != 0) {
            SoundAPI_LogDirectSoundError(nRef, ".\\SoundAPI.cpp", 0x18ec);
        }
    }
}
