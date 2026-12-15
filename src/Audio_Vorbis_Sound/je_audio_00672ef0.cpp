// Function: je_audio_00672ef0
// Address:  0x00672ef0 (1393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:45:24.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00672ef0
/*
 * Notes:
 * SoundAPI_PlaySound (SoundAPI.cpp, VA 0x00672ef0, 1,393 B) starts playback of a static, streamed, or music DirectSound buffer identified by a packed 32-bit handle (bits 31..28 channel, bits 27..16 type bitmask, bits 15..0 table index). Returns the resolved handle with the active channel, 0 if handle decoding fails, or 0xffffffff on invalid handle, buffer write failure, or lost/unready DirectSound buffer.
 * 
 * SSoundEntry offsets: +0x00 IDirectSoundBuffer** m_ppBuffers, +0x04 m_nFlags (0x40 dynamic free-channel search, 0x100 playing, 0x200 looping, 0x8000 skip stream prime), +0x08 m_nNumBuffers, +0x10 m_nBytesPerSec, +0x1c m_nStartTime, +0x2c m_hMmio, +0x30 m_nDataOffset, +0x34 m_nStreamBufSize, +0x38 m_nStreamOffset, +0x58 OggVorbis_File m_OggFile, +0x33c m_nDelayMs.
 * 
 * Flow: Decodes handle via DecodeSoundHandle; handles dual-channel recursion (type & 0x10) guarded by g_bInDualPlay; resolves channel 0xf via FindFreeSoundChannel when flag 0x40 is set; stops/rewinds buffer; primes streamed buffers (type & 0x4, !(flags & 0x8000)) via ov_pcm_seek/ov_read (type & 0xc) or mmioSeek/mmioRead with optional 2-byte-aligned delay silence padding, uploading to all buffers via WriteSoundBufferData; plays with DSBPLAY_LOOPING if streamed or bLoop, muting to -10000 dB if bMuteStart; recovers DSERR_BUFFERLOST (0x88780096) via Restore+zero-fill; updates m_nFlags and m_nStartTime (timeGetTime).
 * 
 * Codegen: MSVC 7.1 /O2 /G7. Three static __declspec(noinline) helpers get automatic custom register ABIs; hoisted char* pWrite + do-while prevents Ogg loop inversion; uint-to-float delay uses inline fnstcw/fldcw/fistp.
 */

#include <string.h>

struct IDirectSoundBuffer {
    virtual int __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual int __stdcall GetCaps(void*);
    virtual int __stdcall GetCurrentPosition(unsigned long*, unsigned long*);
    virtual int __stdcall GetFormat(void*, unsigned long, unsigned long*);
    virtual int __stdcall GetVolume(long*);
    virtual int __stdcall GetPan(long*);
    virtual int __stdcall GetFrequency(unsigned long*);
    virtual int __stdcall GetStatus(unsigned long*);
    virtual int __stdcall Initialize(void*, void*);
    virtual int __stdcall Lock(unsigned long dwOffset, unsigned long dwBytes, void** ppAudio1, unsigned long* pBytes1, void** ppAudio2, unsigned long* pBytes2, unsigned long dwFlags);
    virtual int __stdcall Play(unsigned long dwReserved1, unsigned long dwPriority, unsigned long dwFlags);
    virtual int __stdcall SetCurrentPosition(unsigned long dwNewPosition);
    virtual int __stdcall SetFormat(void*);
    virtual int __stdcall SetVolume(long lVolume);
    virtual int __stdcall SetPan(long lPan);
    virtual int __stdcall SetFrequency(unsigned long dwFrequency);
    virtual int __stdcall Stop();
    virtual int __stdcall Unlock(void* pAudio1, unsigned long dwBytes1, void* pAudio2, unsigned long dwBytes2);
    virtual int __stdcall Restore();
};

struct SSoundEntry {
    IDirectSoundBuffer** m_ppBuffers;
    unsigned int m_nFlags;
    int m_nNumBuffers;
    unsigned int m_pad0c;
    unsigned int m_nBytesPerSec;
    unsigned int m_pad14[2];
    unsigned int m_nStartTime;
    unsigned int m_pad20[3];
    void* m_hMmio;
    long m_nDataOffset;
    unsigned int m_nStreamBufSize;
    unsigned int m_nStreamOffset;
    unsigned char m_pad3c[0x1c];
    unsigned char m_OggFile[0x2e4];
    unsigned int m_nDelayMs;
};

extern int g_nSoundMode;
extern bool g_bInDualPlay;
extern SSoundEntry g_StaticSounds[256];
extern SSoundEntry g_StreamSounds[256];
extern SSoundEntry g_MusicSounds[256];

extern "C" {
    void __cdecl SoundAPI_LogError(const char* szFmt, ...);
    void __cdecl SoundAPI_CheckDSResult(int hr, const char* szFile, int nLine);
    int __cdecl ov_pcm_seek(void* vf, __int64 pos);
    long __cdecl ov_read(void* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
    __declspec(dllimport) long __stdcall mmioSeek(void* hmmio, long lOffset, int iOrigin);
    __declspec(dllimport) long __stdcall mmioRead(void* hmmio, char* pch, long cch);
    __declspec(dllimport) unsigned long __stdcall timeGetTime();
}

static __declspec(noinline) SSoundEntry* DecodeSoundHandle(unsigned int nHandle, int* pOutType, int* pOutChannel, int* pOutIndex) {
    if (nHandle == 0xffffffff || nHandle == 0xfeeefeee) {
        return 0;
    }
    *pOutChannel = (int)(nHandle >> 28);
    *pOutType = (int)((nHandle >> 16) & 0xfff);
    *pOutIndex = (int)(nHandle & 0xffff);
    if (*pOutChannel > 8 && *pOutChannel != 0xf) {
        return 0;
    }
    if ((*pOutType & 1) != 0 && *pOutIndex < 256) {
        return &g_StaticSounds[*pOutIndex];
    }
    if ((*pOutType & 4) != 0 && *pOutIndex < 256) {
        return &g_StreamSounds[*pOutIndex];
    }
    if ((*pOutType & 2) != 0 && *pOutIndex < 256) {
        return &g_MusicSounds[*pOutIndex];
    }
    return 0;
}

static __declspec(noinline) int FindFreeSoundChannel(SSoundEntry* pEntry) {
    if (g_nSoundMode == 1) {
        return 0;
    }
    for (int i = 0; i < pEntry->m_nNumBuffers; i++) {
        unsigned long dwStatus = 0;
        pEntry->m_ppBuffers[i]->GetStatus(&dwStatus);
        if ((dwStatus & 5) == 0) {
            return i;
        }
    }
    return 0;
}

static __declspec(noinline) bool WriteSoundBufferData(IDirectSoundBuffer* pBuf, unsigned int nOffset, void* pData, unsigned int nSize) {
    void* pAudio1 = 0;
    void* pAudio2 = 0;
    unsigned long nBytes1 = 0;
    unsigned long nBytes2 = 0;
    if (pBuf->Lock(nOffset, nSize, &pAudio1, &nBytes1, &pAudio2, &nBytes2, 2) < 0) {
        return false;
    }
    memcpy(pAudio1, pData, nBytes1);
    pBuf->Unlock(pAudio1, nBytes1, pAudio2, nBytes2);
    return true;
}

unsigned int SoundAPI_PlaySound(unsigned int nHandle, bool bLoop, bool bMuteStart) {
    unsigned int nPlayFlags = 0;
    int nIndex = 0;
    int nType = 0;
    int nChannel = 0;
    bool bWritten = false;

    if (nHandle == 0xffffffff) {
        return 0xffffffff;
    }

    SSoundEntry* pEntry = DecodeSoundHandle(nHandle, &nType, &nChannel, &nIndex);
    if (pEntry == 0) {
        return 0;
    }

    if (g_nSoundMode != 1 && pEntry->m_ppBuffers == 0) {
        SoundAPI_LogError("\t\tDSERROR! Sound type(%i)index(%i) not loaded!\r\n", nType, nIndex);
        return nHandle;
    }

    if ((nType & 0x10) != 0 && !g_bInDualPlay) {
        g_bInDualPlay = true;
        unsigned int nRetHandle = SoundAPI_PlaySound(((nType & 0xfff) << 16) | (nIndex & 0xffff), bLoop, false);
        if (pEntry->m_nNumBuffers > 1) {
            SoundAPI_PlaySound((((nType & 0xfff) | 0x1000) << 16) | (nIndex & 0xffff), bLoop, false);
        }
        g_bInDualPlay = false;
        return nRetHandle;
    }

    if (nChannel == 0xf) {
        if ((pEntry->m_nFlags & 0x40) != 0) {
            nChannel = FindFreeSoundChannel(pEntry);
        } else {
            nChannel = 0;
        }
    }

    if (g_nSoundMode != 1) {
        int hr = pEntry->m_ppBuffers[nChannel]->Stop();
        if (hr != 0) {
            SoundAPI_CheckDSResult(hr, ".\\SoundAPI.cpp", 0xf70);
        }
        hr = pEntry->m_ppBuffers[nChannel]->SetCurrentPosition(0);
        if (hr != 0) {
            SoundAPI_CheckDSResult(hr, ".\\SoundAPI.cpp", 0xf74);
        }

        if ((nType & 0x4) != 0 && (pEntry->m_nFlags & 0x8000) == 0) {
            pEntry->m_nStreamOffset = 0;
            unsigned char* pBuf = new unsigned char[pEntry->m_nStreamBufSize];
            if (pBuf == 0) {
                SoundAPI_LogError("\t\tDSERROR! Sound type(%i)index(%i) not playable(streamData(%i) not allocatable)\r\n", nType, nIndex, pEntry->m_nStreamBufSize);
                return nHandle;
            }

            memset(pBuf, 0, pEntry->m_nStreamBufSize);

            if ((nType & 0xc) != 0) {
                ov_pcm_seek(pEntry->m_OggFile, 0);
                unsigned int nToRead = pEntry->m_nStreamBufSize;
                unsigned int nTotalRead = 0;
                int nSilenceBytes = 0;
                int nBitstream = 0;
                if (pEntry->m_nDelayMs != 0) {
                    float fDelaySec = (float)pEntry->m_nDelayMs * 0.001f;
                    nSilenceBytes = (int)(fDelaySec * (float)pEntry->m_nBytesPerSec);
                    nSilenceBytes = (nSilenceBytes + 1) & ~1;
                    memset(pBuf, 0, nSilenceBytes);
                    nToRead -= nSilenceBytes;
                }
                char* pWrite = (char*)pBuf + nSilenceBytes;
                long nRead;
                do {
                    if (nTotalRead >= nToRead) {
                        break;
                    }
                    nRead = ov_read(pEntry->m_OggFile, pWrite + nTotalRead, nToRead - nTotalRead, 0, 2, 1, &nBitstream);
                    nTotalRead += nRead;
                } while (nRead != 0);
                for (int i = 0; i < pEntry->m_nNumBuffers; i++) {
                    bWritten = WriteSoundBufferData(pEntry->m_ppBuffers[i], 0, pBuf, pEntry->m_nStreamBufSize);
                    if (!bWritten) {
                        SoundAPI_LogError("\t\tDSERROR! Sound type(%i)index(%i) No sound data written!\r\n", nType, nIndex);
                        break;
                    }
                }
            } else {
                mmioSeek(pEntry->m_hMmio, pEntry->m_nDataOffset, 0);
                unsigned int nToRead = pEntry->m_nStreamBufSize;
                int nSilenceBytes = 0;
                if (pEntry->m_nDelayMs != 0) {
                    float fDelaySec = (float)pEntry->m_nDelayMs * 0.001f;
                    nSilenceBytes = (int)(fDelaySec * (float)pEntry->m_nBytesPerSec);
                    nSilenceBytes = (nSilenceBytes + 1) & ~1;
                    memset(pBuf, 0, nSilenceBytes);
                    nToRead -= nSilenceBytes;
                }
                mmioRead(pEntry->m_hMmio, (char*)pBuf + nSilenceBytes, nToRead);
                for (int i = 0; i < pEntry->m_nNumBuffers; i++) {
                    bWritten = WriteSoundBufferData(pEntry->m_ppBuffers[i], 0, pBuf, pEntry->m_nStreamBufSize);
                    if (!bWritten) {
                        SoundAPI_LogError("\t\tDSERROR! Sound type(%i)index(%i) No sound data written!\r\n", nType, nIndex);
                        break;
                    }
                }
            }

            delete[] pBuf;
            if (!bWritten) {
                return 0xffffffff;
            }
        }
        pEntry->m_nFlags &= ~0x8000;
    }

    if ((nType & 0x4) != 0 || bLoop) {
        nPlayFlags = 1;
    }

    if (g_nSoundMode != 1) {
        if (bMuteStart) {
            int hr = pEntry->m_ppBuffers[nChannel]->SetVolume(-10000);
            if (hr != 0) {
                SoundAPI_CheckDSResult(hr, ".\\SoundAPI.cpp", 0x101e);
            }
        }

        int hr = pEntry->m_ppBuffers[nChannel]->Play(0, 0, nPlayFlags);
        if (hr == (int)0x88780096) {
            pEntry->m_ppBuffers[nChannel]->Restore();
            void* pAudio1 = 0;
            void* pAudio2 = 0;
            unsigned long nBytes1 = 0;
            unsigned long nBytes2 = 0;
            if (pEntry->m_ppBuffers[nChannel]->Lock(0, 0, &pAudio1, &nBytes1, &pAudio2, &nBytes2, 2) >= 0) {
                memset(pAudio1, 0, nBytes1);
                if (pAudio2 != 0) {
                    memset(pAudio2, 0, nBytes2);
                }
                hr = pEntry->m_ppBuffers[nChannel]->Unlock(pAudio1, nBytes1, pAudio2, nBytes2);
                if (hr != 0) {
                    SoundAPI_CheckDSResult(hr, ".\\SoundAPI.cpp", 0x1036);
                }
            }
            return 0xffffffff;
        }
        if (hr == (int)0x88780032) {
            return 0xffffffff;
        }
        if (hr != 0) {
            SoundAPI_CheckDSResult(hr, ".\\SoundAPI.cpp", 0x103f);
        }
    }

    pEntry->m_nFlags |= (0x100 | (bLoop ? 0x200 : 0));
    pEntry->m_nStartTime = timeGetTime();
    return (((nType & 0xfff) | (nChannel << 12)) << 16) | (nIndex & 0xffff);
}
