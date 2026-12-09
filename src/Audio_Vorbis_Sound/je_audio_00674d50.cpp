// Function: je_audio_00674d50
// Address:  0x00674d50 (1802 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:05:33.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674d50
/*
 * Notes:
 * Role & Subsystem: DirectSound streaming buffer refill routine in Audio_Vorbis_Sound.cpp (original source SoundAPI.cpp) that services an active Ogg Vorbis or WAV/MMIO streaming sound handle, handles wrap-around play/write position safety, recovers from DSERR_BUFFERLOST, and enqueues end-of-stream completion callbacks.
 * 
 * Parameters & Key Structures:
 * - nHandle (unsigned int): Packed 32-bit sound handle decoded by static helper DecodeSoundHandle into channel type (bits 31..28), flags (bits 27..16, bit 2 = streaming, bits 2/3 = Vorbis, bit 4 = mirrored secondary buffer), and table index (bits 15..0).
 * - SoundStream (832 B): Stores IDirectSoundBuffer** m_apBuffers (+0x00), m_nFlags (+0x04: 0x0200 loop, 0x2000 draining EOF, 0x4000 wrap-wait), m_hMmio (+0x2c), m_nWavDataOffset (+0x30), m_nBufferSize (+0x34), m_nNextWriteOffset (+0x38), m_nChunkSize (+0x3c), staging m_pTempBuffer (+0x40), OggVorbisFile m_ovFile (+0x58), and callback metadata (+0x328..+0x338).
 * 
 * Algorithm & Side Effects:
 * 1. Exits if audio is disabled (g_bSoundDisabled == 1), handle is invalid, non-streaming, or buffer table is null.
 * 2. Queries IDirectSoundBuffer::GetCurrentPosition (+0x10), checks EOF drain/stop condition (calling StopStreamingSound and static AllocNotifyNode when m_bHasCallback is set), and guards the circular [dwLockOffset, dwEndOffset] window against the play/write offset gap.
 * 3. Decodes the next chunk via ov_read/ov_pcm_seek (Vorbis) or mmioRead/mmioSeek (WAV), marking 0x2000 on non-looping EOF.
 * 4. Locks m_apBuffers[nType] (+0x2c), restores and zeroes on DSERR_BUFFERLOST (0x88780096), writes PCM or silence, advances m_nNextWriteOffset, and unlocks (+0x4c); repeats lock/copy/unlock for mirrored m_apBuffers[1] when bit 4 is set.
 * 
 * Codegen Notes:
 * - Defining DecodeSoundHandle and AllocNotifyNode as static in the same TU causes MSVC 7.1 to emit their exact custom register ABIs (ECX/EAX/EDX + 1 push, and EBX), achieving 670/670 instruction parity.
 */

#include "je_common.h"
#include <string.h>

struct IDirectSoundBuffer {
    virtual int __stdcall QueryInterface(void*, void**) = 0; // +0x00
    virtual unsigned int __stdcall AddRef() = 0;             // +0x04
    virtual unsigned int __stdcall Release() = 0;            // +0x08
    virtual int __stdcall GetCaps(void*) = 0;                // +0x0c
    virtual int __stdcall GetCurrentPosition(unsigned int* pdwCurrentPlayCursor, unsigned int* pdwCurrentWriteCursor) = 0; // +0x10
    virtual int __stdcall GetFormat(void*, unsigned int, unsigned int*) = 0; // +0x14
    virtual int __stdcall GetVolume(int*) = 0;               // +0x18
    virtual int __stdcall GetPan(int*) = 0;                  // +0x1c
    virtual int __stdcall GetFrequency(unsigned int*) = 0;   // +0x20
    virtual int __stdcall GetStatus(unsigned int*) = 0;      // +0x24
    virtual int __stdcall Initialize(void*, void*) = 0;      // +0x28
    virtual int __stdcall Lock(
        unsigned int dwOffset,
        unsigned int dwBytes,
        void** ppvAudioPtr1,
        unsigned int* pdwAudioBytes1,
        void** ppvAudioPtr2,
        unsigned int* pdwAudioBytes2,
        unsigned int dwFlags
    ) = 0; // +0x2c
    virtual int __stdcall Play(unsigned int, unsigned int, unsigned int) = 0; // +0x30
    virtual int __stdcall SetCurrentPosition(unsigned int) = 0; // +0x34
    virtual int __stdcall SetFormat(const void*) = 0;        // +0x38
    virtual int __stdcall SetVolume(int) = 0;                // +0x3c
    virtual int __stdcall SetPan(int) = 0;                   // +0x40
    virtual int __stdcall SetFrequency(unsigned int) = 0;    // +0x44
    virtual int __stdcall Stop() = 0;                        // +0x48
    virtual int __stdcall Unlock(
        void* pvAudioPtr1,
        unsigned int dwAudioBytes1,
        void* pvAudioPtr2,
        unsigned int dwAudioBytes2
    ) = 0; // +0x4c
    virtual int __stdcall Restore() = 0;                     // +0x50
};

struct OggVorbisFile {
    unsigned char m_data[0x2d0];
};

struct SoundStream {
    IDirectSoundBuffer** m_apBuffers; // +0x00
    unsigned int m_nFlags;            // +0x04
    unsigned char m_pad08[0x24];
    void* m_hMmio;                    // +0x2c
    int m_nWavDataOffset;             // +0x30
    unsigned int m_nBufferSize;       // +0x34
    unsigned int m_nNextWriteOffset;  // +0x38
    unsigned int m_nChunkSize;        // +0x3c
    unsigned char* m_pTempBuffer;     // +0x40
    unsigned char m_pad44[0x14];
    OggVorbisFile m_ovFile;           // +0x58 .. +0x327
    unsigned int m_nCallbackId;       // +0x328
    unsigned char m_bHasCallback;     // +0x32c
    unsigned char m_pad32d[0x03];
    unsigned int m_nCallbackUser0;    // +0x330
    unsigned int m_nCallbackUser1;    // +0x334
    unsigned int m_nCallbackUser2;    // +0x338
    unsigned char m_pad33c[0x04];
};

struct SoundEntryA { unsigned char m_data[808]; };
struct SoundEntryB { unsigned char m_data[832]; };
struct SoundEntryC { unsigned char m_data[808]; };

struct SoundNotifyNode {
    unsigned int m_nCallbackId;    // +0x00
    SoundStream* m_pStream;        // +0x04
    unsigned int m_nField08;       // +0x08
    unsigned int m_nUser1;         // +0x0c
    unsigned int m_nUser2;         // +0x10
    SoundNotifyNode* m_pNext;      // +0x14
};

extern SoundEntryA g_aSoundTableA[256];
extern SoundEntryB g_aSoundTableB[256];
extern SoundEntryC g_aSoundTableC[256];
extern SoundNotifyNode* g_pSoundNotifyHead;
extern int g_bSoundDisabled;

extern "C" {
    void LogDirectSoundError(int hr, const char* sFile, int nLine);
    void StopStreamingSound(unsigned int nHandle);
    int ov_read(OggVorbisFile* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
    int ov_pcm_seek(OggVorbisFile* vf, __int64 pos);
    __declspec(dllimport) long __stdcall mmioRead(void* hmmio, char* pch, long cch);
    __declspec(dllimport) long __stdcall mmioSeek(void* hmmio, long lOffset, int iOrigin);
}

static __declspec(noinline) SoundStream* DecodeSoundHandle(
    unsigned int nHandle,
    int* pOutFlags,
    int* pOutType,
    int* pOutIndex
) {
    if (nHandle == 0xffffffff || nHandle == 0xfeeefeee) {
        return 0;
    }
    *pOutType = nHandle >> 28;
    *pOutFlags = (nHandle >> 16) & 0xfff;
    *pOutIndex = nHandle & 0xffff;
    if (*pOutType > 8 && *pOutType != 0xf) {
        return 0;
    }
    if ((*pOutFlags & 1) && *pOutIndex < 256) {
        return (SoundStream*)&g_aSoundTableA[*pOutIndex];
    }
    if ((*pOutFlags & 4) && *pOutIndex < 256) {
        return (SoundStream*)&g_aSoundTableB[*pOutIndex];
    }
    if ((*pOutFlags & 2) && *pOutIndex < 256) {
        return (SoundStream*)&g_aSoundTableC[*pOutIndex];
    }
    return 0;
}

static __declspec(noinline) SoundNotifyNode* AllocNotifyNode(unsigned int nCallbackId) {
    SoundNotifyNode* pCur = g_pSoundNotifyHead;
    if (pCur == 0) {
        g_pSoundNotifyHead = new SoundNotifyNode;
        if (g_pSoundNotifyHead == 0) {
            return 0;
        }
        g_pSoundNotifyHead->m_pNext = 0;
        g_pSoundNotifyHead->m_nUser1 = 0;
        g_pSoundNotifyHead->m_nUser2 = 0;
        g_pSoundNotifyHead->m_nField08 = 0;
        g_pSoundNotifyHead->m_nCallbackId = nCallbackId;
        return g_pSoundNotifyHead;
    }
    while (pCur->m_pNext != 0) {
        pCur = pCur->m_pNext;
    }
    pCur->m_pNext = new SoundNotifyNode;
    if (pCur->m_pNext == 0) {
        return 0;
    }
    pCur->m_pNext->m_nCallbackId = nCallbackId;
    pCur->m_pNext->m_pNext = 0;
    pCur->m_pNext->m_nUser1 = 0;
    pCur->m_pNext->m_nUser2 = 0;
    pCur->m_pNext->m_nField08 = 0;
    return pCur->m_pNext;
}

void UpdateStreamingSound(unsigned int nHandle) {
    int nIndex = 0;
    int nFlags = 0;
    int nType = 0;
    unsigned int dwPlayCursor = 0;
    unsigned int dwWriteCursor = 0;
    bool bJustHitEof = false;

    if (g_bSoundDisabled == 1) {
        return;
    }
    if (nHandle == 0xffffffff) {
        return;
    }

    SoundStream* pStream = DecodeSoundHandle(nHandle, &nFlags, &nType, &nIndex);
    if (pStream == 0) {
        return;
    }
    if (nType == 0xf) {
        return;
    }
    if ((nFlags & 4) == 0) {
        return;
    }
    if (pStream->m_apBuffers == 0) {
        return;
    }

    int hr = pStream->m_apBuffers[nType]->GetCurrentPosition(&dwPlayCursor, &dwWriteCursor);
    if (hr != 0) {
        LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1b4f);
    }

    if (dwPlayCursor == dwWriteCursor) {
        dwWriteCursor += 0x40;
        if (dwWriteCursor > pStream->m_nBufferSize) {
            dwWriteCursor -= pStream->m_nBufferSize;
        }
    }

    if (pStream->m_nFlags & 0x2000) {
        if (pStream->m_nFlags & 0x4000) {
            if (dwPlayCursor <= pStream->m_nNextWriteOffset) {
                pStream->m_nFlags &= ~0x4000;
            }
        } else {
            if (dwPlayCursor >= pStream->m_nNextWriteOffset) {
                StopStreamingSound(nHandle);
                if (pStream->m_bHasCallback != 0) {
                    SoundNotifyNode* pNode = AllocNotifyNode(pStream->m_nCallbackId);
                    if (pNode != 0) {
                        pNode->m_pStream = pStream;
                        pNode->m_nUser1 = pStream->m_nCallbackUser1;
                        pNode->m_nUser2 = pStream->m_nCallbackUser2;
                        pNode->m_nField08 = 0xffffffff;
                    }
                }
                pStream->m_nFlags &= ~0x6000;
                return;
            }
        }
    }

    unsigned int dwLockOffset = pStream->m_nNextWriteOffset;
    unsigned int dwLockSize = pStream->m_nChunkSize;
    unsigned int dwBufSize = pStream->m_nBufferSize;
    unsigned int dwEndOffset = dwLockOffset + dwLockSize;
    if (dwEndOffset >= dwBufSize) {
        dwEndOffset -= dwBufSize;
    }

    if (dwEndOffset > dwLockOffset) {
        if (dwPlayCursor >= dwLockOffset && dwPlayCursor <= dwEndOffset) {
            return;
        }
    } else {
        if ((dwPlayCursor >= dwLockOffset && dwPlayCursor <= dwBufSize) || dwPlayCursor <= dwEndOffset) {
            return;
        }
    }

    bool bStartInGap;
    if (dwWriteCursor > dwPlayCursor) {
        bStartInGap = (dwLockOffset >= dwPlayCursor && dwLockOffset <= dwWriteCursor);
    } else {
        bStartInGap = ((dwLockOffset >= dwPlayCursor && dwLockOffset <= dwBufSize) || dwLockOffset <= dwWriteCursor);
    }
    if (bStartInGap) {
        dwLockOffset = dwWriteCursor + 4;
        dwEndOffset = dwLockOffset + dwLockSize;
        if (dwEndOffset >= dwBufSize) {
            dwEndOffset -= dwBufSize;
        }
    }

    bool bEndInGap;
    if (dwWriteCursor > dwPlayCursor) {
        bEndInGap = (dwEndOffset >= dwPlayCursor && dwEndOffset <= dwWriteCursor);
    } else {
        bEndInGap = ((dwEndOffset >= dwPlayCursor && dwEndOffset <= dwBufSize) || dwEndOffset <= dwWriteCursor);
    }
    if (bEndInGap) {
        if (dwPlayCursor > dwEndOffset) {
            dwLockSize = dwPlayCursor - dwLockOffset - 4;
        } else {
            dwLockSize = (dwBufSize - dwLockOffset) + dwPlayCursor - 4;
        }
    }

    memset(pStream->m_pTempBuffer, 0, pStream->m_nChunkSize);

    if ((pStream->m_nFlags & 0x2000) == 0) {
        if (nFlags & 0x0c) {
            unsigned int nTotalRead = 0;
            int nBitstream = 0;
            int nRead = 1;
            while (nRead != 0 && nTotalRead < dwLockSize) {
                nRead = ov_read(
                    &pStream->m_ovFile,
                    (char*)pStream->m_pTempBuffer + nTotalRead,
                    dwLockSize - nTotalRead,
                    0,
                    2,
                    1,
                    &nBitstream
                );
                nTotalRead += nRead;
            }
            if (nTotalRead < dwLockSize && (pStream->m_nFlags & 0x0200)) {
                ov_pcm_seek(&pStream->m_ovFile, 0);
                nRead = 1;
                while (nRead != 0 && nTotalRead < dwLockSize) {
                    nRead = ov_read(
                        &pStream->m_ovFile,
                        (char*)pStream->m_pTempBuffer + nTotalRead,
                        dwLockSize - nTotalRead,
                        0,
                        2,
                        1,
                        &nBitstream
                    );
                    nTotalRead += nRead;
                }
            }
            if (nTotalRead == 0 && (pStream->m_nFlags & 0x0200) == 0) {
                pStream->m_nFlags |= 0x2000;
                memset(pStream->m_pTempBuffer, 0, dwLockSize);
                bJustHitEof = true;
            }
        } else {
            int nRead = mmioRead(pStream->m_hMmio, (char*)pStream->m_pTempBuffer, dwLockSize);
            if (nRead < (int)dwLockSize && (pStream->m_nFlags & 0x0200)) {
                mmioSeek(pStream->m_hMmio, pStream->m_nWavDataOffset, 0);
                nRead = mmioRead(pStream->m_hMmio, (char*)pStream->m_pTempBuffer + nRead, dwLockSize - nRead);
            }
            if (nRead == 0 && (pStream->m_nFlags & 0x0200) == 0) {
                pStream->m_nFlags |= 0x2000;
                bJustHitEof = true;
            }
        }
    }

    void* pAudioPtr1;
    unsigned int dwAudioBytes1;
    void* pAudioPtr2;
    unsigned int dwAudioBytes2;

    hr = pStream->m_apBuffers[nType]->Lock(
        dwLockOffset,
        dwLockSize,
        &pAudioPtr1,
        &dwAudioBytes1,
        &pAudioPtr2,
        &dwAudioBytes2,
        0
    );
    if (hr != 0) {
        LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1c75);
    }
    if (hr == (int)0x88780096) {
        pStream->m_apBuffers[nType]->Restore();
        void* pRestore1 = 0;
        void* pRestore2 = 0;
        unsigned int dwRestore1 = 0;
        unsigned int dwRestore2 = 0;
        if (pStream->m_apBuffers[nType]->Lock(0, 0, &pRestore1, &dwRestore1, &pRestore2, &dwRestore2, 2) >= 0) {
            memset(pRestore1, 0, dwRestore1);
            if (pRestore2 != 0) {
                memset(pRestore2, 0, dwRestore2);
            }
            int hrUnlock = pStream->m_apBuffers[nType]->Unlock(pRestore1, dwRestore1, pRestore2, dwRestore2);
            if (hrUnlock != 0) {
                LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0x1c8d);
            }
        }
        pStream->m_apBuffers[nType]->Lock(
            dwLockOffset,
            dwLockSize,
            &pAudioPtr1,
            &dwAudioBytes1,
            &pAudioPtr2,
            &dwAudioBytes2,
            0
        );
    }

    if (pAudioPtr1 == 0) {
        return;
    }

    if (!bJustHitEof && (pStream->m_nFlags & 0x2000)) {
        memset(pAudioPtr1, 0, dwAudioBytes1);
        if (pAudioPtr2 != 0) {
            memset(pAudioPtr2, 0, dwAudioBytes2);
        }
        if (pStream->m_nNextWriteOffset < pStream->m_nChunkSize) {
            pStream->m_nNextWriteOffset += pStream->m_nChunkSize;
        }
        if (pStream->m_nBufferSize - pStream->m_nNextWriteOffset < pStream->m_nChunkSize) {
            pStream->m_nNextWriteOffset += pStream->m_nChunkSize;
        }
    } else {
        pStream->m_nNextWriteOffset += dwLockSize;
        if (pStream->m_nNextWriteOffset >= pStream->m_nBufferSize) {
            pStream->m_nNextWriteOffset -= pStream->m_nBufferSize;
        }
        if ((pStream->m_nFlags & 0x2000) && dwPlayCursor > pStream->m_nNextWriteOffset) {
            pStream->m_nFlags |= 0x4000;
        }
        memcpy(pAudioPtr1, pStream->m_pTempBuffer, dwAudioBytes1);
        if (pAudioPtr2 != 0) {
            memcpy(pAudioPtr2, pStream->m_pTempBuffer + dwAudioBytes1, dwAudioBytes2);
        }
    }

    hr = pStream->m_apBuffers[nType]->Unlock(pAudioPtr1, dwAudioBytes1, pAudioPtr2, dwAudioBytes2);
    if (hr != 0) {
        LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1cce);
    }

    if (nFlags & 0x10) {
        hr = pStream->m_apBuffers[1]->Lock(
            dwLockOffset,
            dwLockSize,
            &pAudioPtr1,
            &dwAudioBytes1,
            &pAudioPtr2,
            &dwAudioBytes2,
            0
        );
        if (hr != 0) {
            LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1cdb);
        }
        if (hr == (int)0x88780096) {
            pStream->m_apBuffers[1]->Restore();
            void* pRestore1 = 0;
            void* pRestore2 = 0;
            unsigned int dwRestore1 = 0;
            unsigned int dwRestore2 = 0;
            if (pStream->m_apBuffers[nType]->Lock(0, 0, &pRestore1, &dwRestore1, &pRestore2, &dwRestore2, 2) >= 0) {
                memset(pRestore1, 0, dwRestore1);
                if (pRestore2 != 0) {
                    memset(pRestore2, 0, dwRestore2);
                }
                int hrUnlock = pStream->m_apBuffers[nType]->Unlock(pRestore1, dwRestore1, pRestore2, dwRestore2);
                if (hrUnlock != 0) {
                    LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0x1cf3);
                }
            }
            pStream->m_apBuffers[1]->Lock(
                dwLockOffset,
                dwLockSize,
                &pAudioPtr1,
                &dwAudioBytes1,
                &pAudioPtr2,
                &dwAudioBytes2,
                0
            );
        }

        if (pAudioPtr1 == 0) {
            return;
        }

        if (!bJustHitEof && (pStream->m_nFlags & 0x2000)) {
            memset(pAudioPtr1, 0, dwAudioBytes1);
            if (pAudioPtr2 != 0) {
                memset(pAudioPtr2, 0, dwAudioBytes2);
            }
        } else {
            memcpy(pAudioPtr1, pStream->m_pTempBuffer, dwAudioBytes1);
            if (pAudioPtr2 != 0) {
                memcpy(pAudioPtr2, pStream->m_pTempBuffer + dwAudioBytes1, dwAudioBytes2);
            }
        }

        hr = pStream->m_apBuffers[1]->Unlock(pAudioPtr1, dwAudioBytes1, pAudioPtr2, dwAudioBytes2);
        if (hr != 0) {
            LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1d1d);
        }
    }
}
