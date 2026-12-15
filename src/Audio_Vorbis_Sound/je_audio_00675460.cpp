// Function: je_audio_00675460
// Address:  0x00675460 (1387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:37:16.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00675460
/*
 * Notes:
 * SoundAPI_UpdateStreamBuffer(unsigned int hSound) in SoundAPI.cpp (Audio_Vorbis_Sound.cpp) refills the DirectSound circular streaming buffer for an active sound handle.
 * 
 * Validation: Exits early if g_nSoundApiNoSound == 1 or hSound == 0xFFFFFFFF. Resolves hSound via internal ResolveSoundHandle (category [31:28], flags [27:16], index [15:0]) to a CSoundChannelSlot*, rejecting null slots, category 15, type-4 handles (nFlags & 4), or null m_ppBuffers (+0x00) / m_pStreamTempBuf (+0x40).
 * 
 * Algorithm: Queries GetCurrentPosition on m_ppBuffers[nCategory], advancing dwWriteCursor by 64 (wrapped by m_dwBufferSize +0x34) if equal to dwPlayCursor. Zeroes m_pStreamTempBuf for m_dwChunkSize (+0x3c) bytes, then fills it via ov_read (&m_ovFile +0x58, 16-bit signed LE) when m_hMmio (+0x2c) is null, or mmioRead otherwise. On EOF (0 bytes), frees m_pStreamTempBuf, clears m_ovFile, closes m_hFile (+0x44) and m_hMmio, and returns. Otherwise locks m_ppBuffers[nCategory] at m_dwNextWriteOffset (+0x38), handling DSERR_BUFFERLOST (0x88780096) via Restore + full-buffer zero-fill + relock, advances m_dwNextWriteOffset with wrap, sets flag 0x4000 in m_nSlotFlags (+0x04) if (0x2000 && dwPlayCursor > m_dwNextWriteOffset), copies across 1-2 lock regions, and unlocks. Repeats lock/restore/copy/unlock on m_ppBuffers[1] when (nFlags & 0x10) && m_nNumChannels (+0x08) > 1 (preserving the original DSERR_BUFFERLOST clear indexing m_ppBuffers[nCategory]).
 * 
 * Codegen: static __declspec(noinline) ResolveSoundHandle reproduces the custom register ABI; a do-while ov_read loop with dwTotalRead before nBitstream matches MSVC 7.1 register allocation identically (496/496 insns).
 */

#include <string.h>
#include <stdlib.h>

struct SOggVorbisFile {
    unsigned char m_data[0x2d0];
};

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall V03() = 0;
    virtual long __stdcall GetCurrentPosition(unsigned long* pdwCurrentPlayCursor, unsigned long* pdwCurrentWriteCursor) = 0;
    virtual void __stdcall V05() = 0;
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
    virtual long __stdcall Restore() = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x20];
    void* m_hMmio;
    unsigned char m_pad30[0x04];
    unsigned long m_dwBufferSize;
    unsigned long m_dwNextWriteOffset;
    unsigned long m_dwChunkSize;
    char* m_pStreamTempBuf;
    void* m_hFile;
    unsigned char m_pad48[0x10];
    SOggVorbisFile m_ovFile;
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x340 - 0x0c];
};

extern int g_nSoundApiNoSound;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

extern void SoundAPI_LogDirectSoundError(long hr, const char* pFile, int nLine);

extern "C" {
    long ov_read(SOggVorbisFile* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
    int ov_clear(SOggVorbisFile* vf);
    __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
    __declspec(dllimport) unsigned int __stdcall mmioClose(void* hmmio, unsigned int fuClose);
    __declspec(dllimport) long __stdcall mmioRead(void* hmmio, char* pch, long cch);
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

void SoundAPI_UpdateStreamBuffer(unsigned int hSound) {
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;
    unsigned long dwPlayCursor = 0;
    unsigned long dwWriteCursor = 0;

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
    if ((nFlags & 4) != 0) {
        return;
    }
    if (pSlot->m_ppBuffers == 0) {
        return;
    }
    if (pSlot->m_pStreamTempBuf == 0) {
        return;
    }

    long hr = pSlot->m_ppBuffers[nCategory]->GetCurrentPosition(&dwPlayCursor, &dwWriteCursor);
    if (hr != 0) {
        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1db7);
    }

    if (dwPlayCursor == dwWriteCursor) {
        dwWriteCursor += 64;
        if (dwWriteCursor > pSlot->m_dwBufferSize) {
            dwWriteCursor -= pSlot->m_dwBufferSize;
        }
    }

    unsigned long dwWriteOffset = pSlot->m_dwNextWriteOffset;
    unsigned long dwChunkSize = pSlot->m_dwChunkSize;
    memset(pSlot->m_pStreamTempBuf, 0, dwChunkSize);

    if (pSlot->m_hMmio == 0) {
        unsigned long dwTotalRead = 0;
        int nBitstream = 0;
        long nBytesRead;
        do {
            if (dwTotalRead >= dwChunkSize) {
                break;
            }
            nBytesRead = ov_read(&pSlot->m_ovFile, pSlot->m_pStreamTempBuf + dwTotalRead, dwChunkSize - dwTotalRead, 0, 2, 1, &nBitstream);
            dwTotalRead += nBytesRead;
        } while (nBytesRead != 0);
        if (dwTotalRead == 0) {
            free(pSlot->m_pStreamTempBuf);
            pSlot->m_pStreamTempBuf = 0;
            if (pSlot->m_hFile != 0) {
                ov_clear(&pSlot->m_ovFile);
                CloseHandle(pSlot->m_hFile);
                pSlot->m_hFile = 0;
            }
            if (pSlot->m_hMmio != 0) {
                mmioClose(pSlot->m_hMmio, 0);
            }
        }
    } else {
        if (mmioRead(pSlot->m_hMmio, pSlot->m_pStreamTempBuf, dwChunkSize) == 0) {
            free(pSlot->m_pStreamTempBuf);
            pSlot->m_pStreamTempBuf = 0;
            if (pSlot->m_hFile != 0) {
                ov_clear(&pSlot->m_ovFile);
                CloseHandle(pSlot->m_hFile);
                pSlot->m_hFile = 0;
            }
            if (pSlot->m_hMmio != 0) {
                mmioClose(pSlot->m_hMmio, 0);
            }
        }
    }

    if (pSlot->m_pStreamTempBuf == 0) {
        return;
    }

    void* pvAudioPtr1;
    unsigned long dwAudioBytes1;
    void* pvAudioPtr2;
    unsigned long dwAudioBytes2;

    hr = pSlot->m_ppBuffers[nCategory]->Lock(dwWriteOffset, dwChunkSize, &pvAudioPtr1, &dwAudioBytes1, &pvAudioPtr2, &dwAudioBytes2, 0);
    if (hr != 0) {
        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1e61);
    }
    if (hr == (long)0x88780096) {
        pSlot->m_ppBuffers[nCategory]->Restore();
        void* pvRestorePtr1 = 0;
        void* pvRestorePtr2 = 0;
        unsigned long dwRestoreBytes1 = 0;
        unsigned long dwRestoreBytes2 = 0;
        if (pSlot->m_ppBuffers[nCategory]->Lock(0, 0, &pvRestorePtr1, &dwRestoreBytes1, &pvRestorePtr2, &dwRestoreBytes2, 2) >= 0) {
            memset(pvRestorePtr1, 0, dwRestoreBytes1);
            if (pvRestorePtr2 != 0) {
                memset(pvRestorePtr2, 0, dwRestoreBytes2);
            }
            long hrUnlock = pSlot->m_ppBuffers[nCategory]->Unlock(pvRestorePtr1, dwRestoreBytes1, pvRestorePtr2, dwRestoreBytes2);
            if (hrUnlock != 0) {
                SoundAPI_LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0x1e79);
            }
        }
        pSlot->m_ppBuffers[nCategory]->Lock(dwWriteOffset, dwChunkSize, &pvAudioPtr1, &dwAudioBytes1, &pvAudioPtr2, &dwAudioBytes2, 0);
    }

    if (pvAudioPtr1 == 0) {
        return;
    }

    pSlot->m_dwNextWriteOffset += dwChunkSize;
    if (pSlot->m_dwNextWriteOffset >= pSlot->m_dwBufferSize) {
        pSlot->m_dwNextWriteOffset -= pSlot->m_dwBufferSize;
    }

    if ((pSlot->m_nSlotFlags & 0x2000) != 0) {
        if (dwPlayCursor > pSlot->m_dwNextWriteOffset) {
            pSlot->m_nSlotFlags |= 0x4000;
        }
    }

    memcpy(pvAudioPtr1, pSlot->m_pStreamTempBuf, dwAudioBytes1);
    if (pvAudioPtr2 != 0) {
        memcpy(pvAudioPtr2, pSlot->m_pStreamTempBuf + dwAudioBytes1, dwAudioBytes2);
    }

    long hrUnlock = pSlot->m_ppBuffers[nCategory]->Unlock(pvAudioPtr1, dwAudioBytes1, pvAudioPtr2, dwAudioBytes2);
    if (hrUnlock != 0) {
        SoundAPI_LogDirectSoundError(hrUnlock, ".\\SoundAPI.cpp", 0x1ea4);
    }

    if ((nFlags & 0x10) != 0 && pSlot->m_nNumChannels > 1) {
        hr = pSlot->m_ppBuffers[1]->Lock(dwWriteOffset, dwChunkSize, &pvAudioPtr1, &dwAudioBytes1, &pvAudioPtr2, &dwAudioBytes2, 0);
        if (hr != 0) {
            SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x1eb0);
        }
        if (hr == (long)0x88780096) {
            pSlot->m_ppBuffers[1]->Restore();
            void* pvRestorePtr1 = 0;
            void* pvRestorePtr2 = 0;
            unsigned long dwRestoreBytes1 = 0;
            unsigned long dwRestoreBytes2 = 0;
            if (pSlot->m_ppBuffers[nCategory]->Lock(0, 0, &pvRestorePtr1, &dwRestoreBytes1, &pvRestorePtr2, &dwRestoreBytes2, 2) >= 0) {
                memset(pvRestorePtr1, 0, dwRestoreBytes1);
                if (pvRestorePtr2 != 0) {
                    memset(pvRestorePtr2, 0, dwRestoreBytes2);
                }
                long hrUnlock2 = pSlot->m_ppBuffers[nCategory]->Unlock(pvRestorePtr1, dwRestoreBytes1, pvRestorePtr2, dwRestoreBytes2);
                if (hrUnlock2 != 0) {
                    SoundAPI_LogDirectSoundError(hrUnlock2, ".\\SoundAPI.cpp", 0x1ec8);
                }
            }
            pSlot->m_ppBuffers[1]->Lock(dwWriteOffset, dwChunkSize, &pvAudioPtr1, &dwAudioBytes1, &pvAudioPtr2, &dwAudioBytes2, 0);
        }

        if (pvAudioPtr1 != 0) {
            memcpy(pvAudioPtr1, pSlot->m_pStreamTempBuf, dwAudioBytes1);
            if (pvAudioPtr2 != 0) {
                memcpy(pvAudioPtr2, pSlot->m_pStreamTempBuf + dwAudioBytes1, dwAudioBytes2);
            }
            long hrUnlock2 = pSlot->m_ppBuffers[1]->Unlock(pvAudioPtr1, dwAudioBytes1, pvAudioPtr2, dwAudioBytes2);
            if (hrUnlock2 != 0) {
                SoundAPI_LogDirectSoundError(hrUnlock2, ".\\SoundAPI.cpp", 0x1ee4);
            }
        }
    }
}
