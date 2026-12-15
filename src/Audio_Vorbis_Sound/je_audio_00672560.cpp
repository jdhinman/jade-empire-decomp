// Function: je_audio_00672560
// Address:  0x00672560 (1959 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:45:13.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00672560
/*
 * Notes:
 * SoundAPI_DuplicateSound(unsigned int hSound, unsigned int nNewFlags) in SoundAPI.cpp (Audio_Vorbis_Sound.cpp) duplicates an existing DirectSound sound handle into a newly allocated slot under g_SoundApiCritSec.
 * 
 * Validation & Slot Allocation: Returns 0xFFFFFFFF immediately if g_nSoundApiNoSound == 1. Acquires g_SoundApiCritSec, resolves hSound via ResolveSoundHandle (rejecting type-4 stream handles where nFlags & 4), allocates a new handle via AllocateSoundHandle(nNewFlags, &status), and resolves the destination CSoundChannelSlot*. Copies the 0x328-byte slot struct, clears cache/stream fields (+0x20..+0x28, +0x40), allocates and zeroes m_ppBuffers (m_nNumChannels * 4), and clears m_dwField14 (+0x14).
 * 
 * Dual-Channel FX Path ((nFlags & 0x10) && m_nNumChannels > 1): Acquires channel 0 from pSrcSlot's cached buffer bitmask (m_ppCachedBuffers +0x20, m_nCachedCount +0x24, m_nCachedMask +0x26) or falls back to IDirectSound8::DuplicateSoundBuffer + QueryInterface(IID_IDirectSoundBuffer8). For channel 1, reads WAVEFORMATEX (packed 18 B) and buffer byte length via DSBLOCK_ENTIREBUFFER Lock/Unlock, builds DSBUFFERDESC (3D HRTF/default algorithm when nNewFlags & 2, DSBCAPS_CTRLFX 0x200 with fallback on 0x887800b4), creates and QIs the buffer, attaches I3DL2Reverb via SetFX (setting slot flag 0x10 on success), and copies PCM bytes through a temporary heap buffer.
 * 
 * Standard Path: Allocates per-channel buffers from pSrcSlot's cache pool when available, otherwise loops DuplicateSoundBuffer + QueryInterface across all m_nNumChannels.
 * 
 * Codegen: Both static __declspec(noinline) helpers (ResolveSoundHandle, AllocateSoundHandle) reproduce their exact custom register ABIs; separate if(hr != 0) and if(hr < 0) checks plus packed SWaveFormatEx and uint32[2] SGuid yield a 646/646 exact match.
 */

#include <string.h>
#include <stdlib.h>

struct SGuid {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned long Data4[2];
};

#pragma pack(push, 1)
struct SWaveFormatEx {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};
#pragma pack(pop)

struct SDSBufferDesc {
    unsigned long dwSize;
    unsigned long dwFlags;
    unsigned long dwBufferBytes;
    unsigned long dwReserved;
    SWaveFormatEx* lpwfxFormat;
    SGuid guid3DAlgorithm;
};

struct SDSEffectDesc {
    unsigned long dwSize;
    unsigned long dwFlags;
    SGuid guidDSFXClass;
    unsigned long dwReserved1;
    unsigned long dwReserved2;
};

struct SCriticalSection {
    unsigned long m_data[6];
};

struct IDirectSoundBuffer {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual long __stdcall GetFormat(SWaveFormatEx* pwfxFormat, unsigned long dwSizeAllocated, unsigned long* pdwSizeWritten) = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V09() = 0;
    virtual void __stdcall V10() = 0;
    virtual long __stdcall Lock(unsigned long dwOffset, unsigned long dwBytes, void** ppvAudioPtr1, unsigned long* pdwAudioBytes1, void** ppvAudioPtr2, unsigned long* pdwAudioBytes2, unsigned long dwFlags) = 0;
    virtual void __stdcall V12() = 0;
    virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual void __stdcall V18() = 0;
    virtual long __stdcall Unlock(void* pvAudioPtr1, unsigned long dwAudioBytes1, void* pvAudioPtr2, unsigned long dwAudioBytes2) = 0;
    virtual void __stdcall V20() = 0;
    virtual long __stdcall SetFX(unsigned long dwEffectsCount, SDSEffectDesc* pDSFXDesc, unsigned long* pdwResultCodes) = 0;
};

struct IDirectSound8 {
    virtual long __stdcall QueryInterface(const SGuid& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateSoundBuffer(const SDSBufferDesc* pcDSBufferDesc, IDirectSoundBuffer** ppDSBuffer, void* pUnkOuter) = 0;
    virtual void __stdcall V04() = 0;
    virtual long __stdcall DuplicateSoundBuffer(IDirectSoundBuffer8* pDSBufferOriginal, IDirectSoundBuffer** ppDSBufferDuplicate) = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x08];
    unsigned int m_dwField14;
    unsigned char m_pad18[0x08];
    IDirectSoundBuffer8** m_ppCachedBuffers;
    short m_nCachedCount;
    unsigned short m_nCachedMask;
    CSoundChannelSlot* m_pCacheOwner;
    unsigned char m_pad2c[0x14];
    char* m_pStreamTempBuf;
    unsigned char m_pad44[0x328 - 0x44];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
extern IDirectSound8* g_pDirectSound;
extern unsigned long g_dwSoundApi3DMode;
extern unsigned long g_dwSoundApiCaps;
extern SCriticalSection g_SoundApiCritSec;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];
extern const SGuid IID_IDirectSoundBuffer8;
extern const SGuid GUID_DSFX_STANDARD_I3DL2REVERB;
extern const SGuid DS3DALG_HRTF_LIGHT;
extern const SGuid GUID_DS3D_DEFAULT;

extern void SoundAPI_LogDirectSoundError(long hr, const char* pFile, int nLine);

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(SCriticalSection* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(SCriticalSection* lpCriticalSection);
}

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

static __declspec(noinline) unsigned int AllocateSoundHandle(
    unsigned int nFlags,
    int* pOutStatus)
{
    int nIndex = 0;
    if (nFlags & 1) {
        if (g_nSoundApiNoSound == 1) {
            while (g_SoundSlotsType1[nIndex].m_nNumChannels != 0) {
                nIndex++;
            }
        } else {
            while (g_SoundSlotsType1[nIndex].m_ppBuffers != 0) {
                nIndex++;
            }
        }
    } else if (nFlags & 4) {
        if (g_nSoundApiNoSound == 1) {
            while (g_SoundSlotsType4[nIndex].m_nNumChannels != 0) {
                nIndex++;
            }
        } else {
            while (g_SoundSlotsType4[nIndex].m_ppBuffers != 0) {
                nIndex++;
            }
        }
    } else if (nFlags & 2) {
        if (g_nSoundApiNoSound == 1) {
            while (g_SoundSlotsType2[nIndex].m_nNumChannels != 0) {
                nIndex++;
            }
        } else {
            while (g_SoundSlotsType2[nIndex].m_ppBuffers != 0) {
                nIndex++;
            }
        }
    } else {
        *pOutStatus = -1;
        return 0xFFFFFFFF;
    }
    *pOutStatus = 256;
    return ((nFlags & 0xFFF) << 16) | (nIndex & 0xFFFF);
}

unsigned int SoundAPI_DuplicateSound(unsigned int hSound, unsigned int nNewFlags) {
    int nNewSlotStatus = 0;
    if (g_nSoundApiNoSound == 1) {
        return 0xFFFFFFFF;
    }

    EnterCriticalSection(&g_SoundApiCritSec);

    unsigned int nFlags;
    unsigned int nCategory;
    unsigned int nIndex;
    CSoundChannelSlot* pSrcSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    if ((nFlags & 4) != 0) {
        LeaveCriticalSection(&g_SoundApiCritSec);
        return 0xFFFFFFFF;
    }

    unsigned int hNewSound = AllocateSoundHandle(nNewFlags, &nNewSlotStatus);
    if (nNewSlotStatus < 0) {
        LeaveCriticalSection(&g_SoundApiCritSec);
        return 0xFFFFFFFF;
    }

    unsigned int nNewFlagsOut;
    unsigned int nNewCategory;
    unsigned int nNewIndex;
    CSoundChannelSlot* pDstSlot = ResolveSoundHandle(hNewSound, &nNewFlagsOut, &nNewCategory, &nNewIndex);
    if (pDstSlot == 0) {
        LeaveCriticalSection(&g_SoundApiCritSec);
        return 0xFFFFFFFF;
    }

    memcpy(pDstSlot, pSrcSlot, sizeof(CSoundChannelSlot));
    pDstSlot->m_ppCachedBuffers = 0;
    pDstSlot->m_nCachedCount = 0;
    pDstSlot->m_nCachedMask = 0;
    pDstSlot->m_pCacheOwner = 0;
    pDstSlot->m_pStreamTempBuf = 0;

    if (g_nSoundApiNoSound != 1) {
        pDstSlot->m_ppBuffers = (IDirectSoundBuffer8**)malloc(pDstSlot->m_nNumChannels * 4);
        if (pDstSlot->m_ppBuffers == 0) {
            memset(pDstSlot, 0, sizeof(CSoundChannelSlot));
            LeaveCriticalSection(&g_SoundApiCritSec);
            return 0xFFFFFFFF;
        }
        memset(pDstSlot->m_ppBuffers, 0, pDstSlot->m_nNumChannels * 4);
    }

    pDstSlot->m_dwField14 = 0;

    if (g_nSoundApiNoSound != 1) {
        if ((nFlags & 0x10) != 0 && pSrcSlot->m_nNumChannels > 1) {
            int nFoundIdx = -1;
            if (pSrcSlot->m_nCachedCount != 0) {
                for (int i = 0; i < pSrcSlot->m_nCachedCount; i++) {
                    if ((pSrcSlot->m_nCachedMask & (1 << i)) == 0) {
                        nFoundIdx = i;
                        break;
                    }
                }
            }
            if (nFoundIdx != -1) {
                pDstSlot->m_ppBuffers[0] = pSrcSlot->m_ppCachedBuffers[nFoundIdx];
                pDstSlot->m_pCacheOwner = pSrcSlot;
                pSrcSlot->m_nCachedMask |= (unsigned short)(1 << nFoundIdx);
            } else {
                IDirectSoundBuffer* pTempBuf;
                long hr = g_pDirectSound->DuplicateSoundBuffer(pSrcSlot->m_ppBuffers[0], &pTempBuf);
                if (hr != 0) {
                    SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0xd13);
                }
                if (hr < 0) {
                    free(pDstSlot->m_ppBuffers);
                    pDstSlot->m_ppBuffers = 0;
                    pDstSlot->m_nNumChannels = 0;
                    pDstSlot->m_nSlotFlags = 0;
                    LeaveCriticalSection(&g_SoundApiCritSec);
                    return 0xFFFFFFFF;
                }
                long hrQI = pTempBuf->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pDstSlot->m_ppBuffers[0]);
                if (hrQI != 0) {
                    SoundAPI_LogDirectSoundError(hrQI, ".\\SoundAPI.cpp", 0xd24);
                }
            }

            SWaveFormatEx wfx;
            long hrFmt = pSrcSlot->m_ppBuffers[1]->GetFormat(&wfx, sizeof(wfx), 0);
            if (hrFmt != 0) {
                SoundAPI_LogDirectSoundError(hrFmt, ".\\SoundAPI.cpp", 0xd2d);
            }

            SDSBufferDesc dsbd;
            memset(&dsbd, 0, sizeof(dsbd));
            dsbd.dwSize = sizeof(dsbd);
            if ((g_dwSoundApiCaps & 4) != 0 && (nNewFlags & 2) != 0) {
                dsbd.dwFlags = 0xa8;
            } else {
                dsbd.dwFlags = 0x400a0;
            }
            dsbd.dwBufferBytes = 0;
            dsbd.lpwfxFormat = &wfx;
            if ((nNewFlags & 2) != 0) {
                dsbd.dwFlags |= 0x20010;
                unsigned int nMode = g_dwSoundApi3DMode & 7;
                if (nMode == 4 || nMode == 1) {
                    dsbd.guid3DAlgorithm = DS3DALG_HRTF_LIGHT;
                } else {
                    dsbd.guid3DAlgorithm = GUID_DS3D_DEFAULT;
                }
            } else {
                dsbd.dwFlags |= 0x40;
            }
            dsbd.dwFlags |= 0x10000;

            void* pvPtr1 = 0;
            void* pvPtr2 = 0;
            unsigned long dwBytes1 = 0;
            unsigned long dwBytes2 = 0;
            long hrLock = pSrcSlot->m_ppBuffers[1]->Lock(0, 0, &pvPtr1, &dwBytes1, &pvPtr2, &dwBytes2, 2);
            if (hrLock != 0) {
                SoundAPI_LogDirectSoundError(hrLock, ".\\SoundAPI.cpp", 0xd59);
            }
            if (hrLock < 0) {
                free(pDstSlot->m_ppBuffers);
                pDstSlot->m_ppBuffers = 0;
                pDstSlot->m_nNumChannels = 0;
                pDstSlot->m_nSlotFlags = 0;
                LeaveCriticalSection(&g_SoundApiCritSec);
                return 0xFFFFFFFF;
            }
            dsbd.dwBufferBytes = dwBytes1 + dwBytes2;
            long hrUnlock = pSrcSlot->m_ppBuffers[1]->Unlock(pvPtr1, dwBytes1, pvPtr2, dwBytes2);
            if (hrUnlock != 0) {
                SoundAPI_LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0xd6b);
            }

            dsbd.dwFlags |= 0x200;
            IDirectSoundBuffer* pTempBuf2;
            long hrCreate = g_pDirectSound->CreateSoundBuffer(&dsbd, &pTempBuf2, 0);
            if (hrCreate == (long)0x887800b4) {
                dsbd.dwFlags &= ~0x200;
                hrCreate = g_pDirectSound->CreateSoundBuffer(&dsbd, &pTempBuf2, 0);
            }
            if (hrCreate != 0) {
                SoundAPI_LogDirectSoundError(hrCreate, ".\\SoundAPI.cpp", 0xd76);
            }
            if (hrCreate < 0) {
                free(pDstSlot->m_ppBuffers);
                pDstSlot->m_ppBuffers = 0;
                pDstSlot->m_nNumChannels = 0;
                pDstSlot->m_nSlotFlags = 0;
                LeaveCriticalSection(&g_SoundApiCritSec);
            }

            long hrQI2 = pTempBuf2->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pDstSlot->m_ppBuffers[1]);
            if (hrQI2 != 0) {
                SoundAPI_LogDirectSoundError(hrQI2, ".\\SoundAPI.cpp", 0xd84);
            }

            if ((dsbd.dwFlags & 0x200) != 0) {
                SDSEffectDesc fxDesc;
                memset(&fxDesc, 0, sizeof(fxDesc));
                fxDesc.dwSize = sizeof(fxDesc);
                fxDesc.guidDSFXClass = GUID_DSFX_STANDARD_I3DL2REVERB;
                unsigned long dwResult;
                if (pDstSlot->m_ppBuffers[1]->SetFX(1, &fxDesc, &dwResult) >= 0) {
                    pDstSlot->m_nSlotFlags |= 0x10;
                }
            }

            char* pCopyBuf = (char*)malloc(dsbd.dwBufferBytes);
            hrLock = pSrcSlot->m_ppBuffers[1]->Lock(0, 0, &pvPtr1, &dwBytes1, &pvPtr2, &dwBytes2, 2);
            if (hrLock != 0) {
                SoundAPI_LogDirectSoundError(hrLock, ".\\SoundAPI.cpp", 0xda3);
            }
            if (hrLock < 0) {
                free(pDstSlot->m_ppBuffers);
                pDstSlot->m_ppBuffers = 0;
                pDstSlot->m_nNumChannels = 0;
                pDstSlot->m_nSlotFlags = 0;
                LeaveCriticalSection(&g_SoundApiCritSec);
                return 0xFFFFFFFF;
            }
            memcpy(pCopyBuf, pvPtr1, dwBytes1);
            if (pvPtr2 != 0) {
                memcpy(pCopyBuf + dwBytes1, pvPtr2, dwBytes2);
            }
            hrUnlock = pSrcSlot->m_ppBuffers[1]->Unlock(pvPtr1, dwBytes1, pvPtr2, dwBytes2);
            if (hrUnlock != 0) {
                SoundAPI_LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0xdb9);
            }

            hrLock = pDstSlot->m_ppBuffers[1]->Lock(0, 0, &pvPtr1, &dwBytes1, &pvPtr2, &dwBytes2, 2);
            if (hrLock != 0) {
                SoundAPI_LogDirectSoundError(hrLock, ".\\SoundAPI.cpp", 0xdbd);
            }
            if (hrLock < 0) {
                free(pDstSlot->m_ppBuffers);
                pDstSlot->m_ppBuffers = 0;
                pDstSlot->m_nNumChannels = 0;
                pDstSlot->m_nSlotFlags = 0;
                LeaveCriticalSection(&g_SoundApiCritSec);
                return 0xFFFFFFFF;
            }
            memcpy(pvPtr1, pCopyBuf, dwBytes1);
            if (pvPtr2 != 0) {
                memcpy(pvPtr2, pCopyBuf + dwBytes1, dwBytes2);
            }
            hrUnlock = pDstSlot->m_ppBuffers[1]->Unlock(pvPtr1, dwBytes1, pvPtr2, dwBytes2);
            if (hrUnlock != 0) {
                SoundAPI_LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0xdd3);
            }
            free(pCopyBuf);
        } else {
            bool bUsedCache = false;
            if (pSrcSlot->m_nCachedCount != 0) {
                for (int ch = 0; ch < pDstSlot->m_nNumChannels; ch++) {
                    int nFoundIdx = -1;
                    for (int i = 0; i < pSrcSlot->m_nCachedCount; i++) {
                        if ((pSrcSlot->m_nCachedMask & (1 << i)) == 0) {
                            nFoundIdx = i;
                            break;
                        }
                    }
                    if (nFoundIdx != -1) {
                        bUsedCache = true;
                        pDstSlot->m_ppBuffers[ch] = pSrcSlot->m_ppCachedBuffers[nFoundIdx];
                        pDstSlot->m_pCacheOwner = pSrcSlot;
                        pSrcSlot->m_nCachedMask |= (unsigned short)(1 << nFoundIdx);
                    }
                }
            }
            if (!bUsedCache) {
                for (int ch = 0; ch < pDstSlot->m_nNumChannels; ch++) {
                    IDirectSoundBuffer* pTempBuf;
                    long hr = g_pDirectSound->DuplicateSoundBuffer(pSrcSlot->m_ppBuffers[ch], &pTempBuf);
                    if (hr != 0) {
                        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0xe0a);
                    }
                    if (hr < 0) {
                        free(pDstSlot->m_ppBuffers);
                        pDstSlot->m_ppBuffers = 0;
                        pDstSlot->m_nNumChannels = 0;
                        pDstSlot->m_nSlotFlags = 0;
                        LeaveCriticalSection(&g_SoundApiCritSec);
                        return 0xFFFFFFFF;
                    }
                    long hrQI = pTempBuf->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pDstSlot->m_ppBuffers[ch]);
                    if (hrQI != 0) {
                        SoundAPI_LogDirectSoundError(hrQI, ".\\SoundAPI.cpp", 0xe1b);
                    }
                }
            }
        }
    }

    LeaveCriticalSection(&g_SoundApiCritSec);
    return hNewSound;
}
