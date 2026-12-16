// Function: je_audio_006747e0
// Address:  0x006747e0 (670 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:33:00.883Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006747e0
/*
 * Notes:
 * SoundAPI_Set3DSoundProperty(unsigned int hSound, int nProperty, float fX, float fY, float fZ, unsigned long dwValue) (VA 0x006747e0, 992 bytes, SoundAPI.cpp) updates a 3D DirectSound8 buffer property (mode or DS3DBUFFER field) on an active 3D sound handle.
 * 
 * Parameters & Key Structures:
 * - hSound (+0x04): packed 32-bit sound handle (bits 28..31 category, bits 16..27 flags, bits 0..15 slot index).
 * - nProperty (+0x08): property ID (6=position, 7=velocity, 8=inside cone angle, 9=outside cone angle, 10=cone orientation, 11=cone outside volume, 12=min distance, 13=max distance, 14=3D mode).
 * - fX/fY/fZ (+0x0c/+0x10/+0x14): vector or scalar float arguments; dwValue (+0x18): integer/flag parameter.
 * - SDS3DBuffer (0x40 bytes): standard DirectSound DS3DBUFFER layout.
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if g_nSoundApiNoSound (0x0088836c) == 1, hSound == 0xFFFFFFFF, ResolveSoundHandle (0x006708b0) returns NULL, nCategory == 15, or m_ppBuffers == NULL.
 * 2. If dual/reverb flag 0x10 is set and !g_bSoundApiReentry (0x00888390), recursively updates channel 0 (and channel 1 if m_nNumChannels > 1) via MAKE_SOUND_HANDLE.
 * 3. Requires 3D flag 0x02, queries IID_IDirectSound3DBuffer (0x00715aa8, logs at :6446). For nProperty == 14 calls SetMode(dwValue == 1 ? 2 : 0, 0) (:6459/:6468); otherwise zeroes and queries DS3DBUFFER (:6477), switches on cases 6..13 via an 8-entry jump table, sets dwMode = 0, calls SetAllParameters (:6521), and calls Release (:6525).
 * 
 * Compiler Notes:
 * MSVC 7.1 (/O2) emits rep stosd for the 64-byte DS3DBUFFER clear, a dense 8-entry jump table for cases 6..13, and custom register ABI for static __declspec(noinline) ResolveSoundHandle.
 */

#include <string.h>

struct SGuid {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SDS3DBuffer {
    unsigned long dwSize;
    SVector3 vPosition;
    SVector3 vVelocity;
    unsigned long dwInsideConeAngle;
    unsigned long dwOutsideConeAngle;
    SVector3 vConeOrientation;
    long lConeOutsideVolume;
    float flMinDistance;
    float flMaxDistance;
    unsigned long dwMode;
};

struct IDirectSound3DBuffer {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetAllParameters(SDS3DBuffer* pDs3dBuffer) = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V09() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V11() = 0;
    virtual long __stdcall SetAllParameters(const SDS3DBuffer* pcDs3dBuffer, unsigned long dwApply) = 0;
    virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual long __stdcall SetMode(unsigned long dwMode, unsigned long dwApply) = 0;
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

void SoundAPI_Set3DSoundProperty(unsigned int hSound, int nProperty, float fX, float fY, float fZ, unsigned long dwValue) {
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
        SoundAPI_Set3DSoundProperty(MAKE_SOUND_HANDLE(0, nFlags, nIndex), nProperty, fX, fY, fZ, dwValue);
        if (pSlot->m_nNumChannels > 1) {
            SoundAPI_Set3DSoundProperty(MAKE_SOUND_HANDLE(1, nFlags, nIndex), nProperty, fX, fY, fZ, dwValue);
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
        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x192e);
    }
    if (p3DBuffer != 0) {
        if (nProperty == 14) {
            if (dwValue == 1) {
                hr = p3DBuffer->SetMode(2, 0);
                if (hr != 0) {
                    SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x193b);
                }
            } else {
                hr = p3DBuffer->SetMode(0, 0);
                if (hr != 0) {
                    SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1944);
                }
            }
        } else {
            SDS3DBuffer ds3dBuf;
            memset(&ds3dBuf, 0, sizeof(ds3dBuf));
            ds3dBuf.dwSize = sizeof(SDS3DBuffer);
            hr = p3DBuffer->GetAllParameters(&ds3dBuf);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x194d);
            }
            switch (nProperty) {
                case 6:
                    ds3dBuf.vPosition.x = fX;
                    ds3dBuf.vPosition.y = fY;
                    ds3dBuf.vPosition.z = fZ;
                    break;
                case 7:
                    ds3dBuf.vVelocity.x = fX;
                    ds3dBuf.vVelocity.y = fY;
                    ds3dBuf.vVelocity.z = fZ;
                    break;
                case 8:
                    ds3dBuf.dwInsideConeAngle = dwValue;
                    break;
                case 9:
                    ds3dBuf.dwOutsideConeAngle = dwValue;
                    break;
                case 10:
                    ds3dBuf.vConeOrientation.x = fX;
                    ds3dBuf.vConeOrientation.y = fY;
                    ds3dBuf.vConeOrientation.z = fZ;
                    break;
                case 11:
                    ds3dBuf.lConeOutsideVolume = (long)dwValue;
                    break;
                case 12:
                    ds3dBuf.flMinDistance = fX;
                    break;
                case 13:
                    ds3dBuf.flMaxDistance = fX;
                    break;
            }
            ds3dBuf.dwMode = 0;
            hr = p3DBuffer->SetAllParameters(&ds3dBuf, 0);
            if (hr != 0) {
                SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1979);
            }
        }
        unsigned long nRef = p3DBuffer->Release();
        if (nRef != 0) {
            SoundAPI_LogDirectSoundError(nRef, ".\\SoundAPI.cpp", 0x197d);
        }
    }
}
