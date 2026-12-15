// Function: je_audio_00674c70
// Address:  0x00674c70 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:22:22.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674c70
/*
 * Notes:
 * SoundAPI_SetI3DL2ReverbParams(unsigned int hSound, const DSFXI3DL2Reverb* pParams) (VA 0x00674c70, 224 bytes, SoundAPI.cpp) applies DirectSound8 I3DL2 environmental reverb parameters to an active sound handle.
 * 
 * Parameters & Key Structures:
 * - hSound (stack +0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - pParams (stack +0x08): pointer to a DSFXI3DL2Reverb parameter block.
 * - CSoundChannelSlot: +0x00 CSoundBufferWrapper* m_pBufferWrapper (contains IDirectSoundBuffer8* at +0x04), +0x08 int m_nState (must equal 2).
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if g_nSoundApiShutdown (0x0088836c) == 1, hSound == 0xFFFFFFFF, or pParams == NULL.
 * 2. Resolves hSound via the internal helper ResolveSoundHandle (0x006708b0), validating non-NULL slot/wrapper, flag bit 0x10 (reverb-enabled), slot state == 2, and non-NULL IDirectSoundBuffer8*.
 * 3. Calls IDirectSoundBuffer8::GetObjectInPath (vtable +0x5c) with GUID_DSFX_STANDARD_I3DL2REVERB (0x00715a78) and IID_IDirectSoundFXI3DL2Reverb (0x00715a98), logging any non-zero HRESULT at SoundAPI.cpp:6855.
 * 4. On SUCCEEDED(hr) with non-NULL interface, calls SetAllParameters (vtable +0x0c), logs errors at SoundAPI.cpp:6863, and calls Release (vtable +0x08).
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) auto-generates a custom register ABI (ecx=hSound, eax=&nCategory, edx=&nFlags, [esp+4]=&nIndex) for the static __declspec(noinline) helper ResolveSoundHandle within the same TU.
 */

struct SGuid {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct DSFXI3DL2Reverb {
    long m_nRoom;
    long m_nRoomHF;
    float m_fRoomRolloffFactor;
    float m_fDecayTime;
    float m_fDecayHFRatio;
    long m_nReflections;
    float m_fReflectionsDelay;
    long m_nReverb;
    float m_fReverbDelay;
    float m_fDiffusion;
    float m_fDensity;
    float m_fHFReference;
};

struct IDirectSoundFXI3DL2Reverb {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall SetAllParameters(const DSFXI3DL2Reverb* pcDsFxI3DL2Reverb) = 0;
};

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
    virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual void __stdcall V18() = 0;
    virtual void __stdcall V19() = 0;
    virtual void __stdcall V20() = 0;
    virtual void __stdcall V21() = 0;
    virtual void __stdcall V22() = 0;
    virtual long __stdcall GetObjectInPath(const SGuid& rguidObject, unsigned long dwIndex, const SGuid& rguidInterface, void** ppObject) = 0;
};

struct CSoundBufferWrapper {
    unsigned long m_nPad00;
    IDirectSoundBuffer8* m_pDSBuffer8;
};

struct CSoundChannelSlot {
    CSoundBufferWrapper* m_pBufferWrapper;
    unsigned long m_nPad04;
    int m_nState;
    unsigned char m_pad0c[0x328 - 0x0c];
};

struct CSoundStreamSlot {
    CSoundBufferWrapper* m_pBufferWrapper;
    unsigned long m_nPad04;
    int m_nState;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiShutdown;
extern const SGuid GUID_DSFX_STANDARD_I3DL2REVERB;
extern const SGuid IID_IDirectSoundFXI3DL2Reverb;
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

void SoundAPI_SetI3DL2ReverbParams(unsigned int hSound, const DSFXI3DL2Reverb* pParams) {
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;
    IDirectSoundFXI3DL2Reverb* pReverbFx = 0;

    if (g_nSoundApiShutdown == 1) {
        return;
    }
    if (hSound == 0xFFFFFFFF) {
        return;
    }
    if (pParams == 0) {
        return;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if (pSlot == 0) {
        return;
    }
    CSoundBufferWrapper* pBufWrap = pSlot->m_pBufferWrapper;
    if (pBufWrap == 0) {
        return;
    }
    if ((nFlags & 0x10) == 0) {
        return;
    }
    if (pSlot->m_nState != 2) {
        return;
    }
    if (pBufWrap->m_pDSBuffer8 == 0) {
        return;
    }

    long hr = pBufWrap->m_pDSBuffer8->GetObjectInPath(
        GUID_DSFX_STANDARD_I3DL2REVERB,
        0,
        IID_IDirectSoundFXI3DL2Reverb,
        (void**)&pReverbFx);
    if (hr != 0) {
        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1ac7);
    }
    if (hr >= 0 && pReverbFx != 0) {
        long hrSet = pReverbFx->SetAllParameters(pParams);
        if (hrSet != 0) {
            SoundAPI_LogDirectSoundError(hrSet, ".\\SoundAPI.cpp", 0x1acf);
        }
        pReverbFx->Release();
    }
}
