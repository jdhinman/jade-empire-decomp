// Function: je_audio_00672d10
// Address:  0x00672d10 (465 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:02:17.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00672d10
/*
 * Notes:
 * SoundAPI_ReleaseSound(unsigned int hSound) releases all DirectSound buffers, duplicate-cache entries, and streaming file resources associated with a sound handle, then zeroes the channel slot under the global audio critical section.
 * 
 * Parameters & Key Offsets:
 * - `hSound` (`[esp+0x10]`): packed 32-bit sound handle (`category:4 | flags:12 | index:16`). Returns immediately if `hSound == 0xFFFFFFFF`.
 * - `CSoundChannelSlot` (0x328 bytes, 2D/3D) and `CSoundStreamSlot` (0x340 bytes, stream flag `0x4`):
 *   - `+0x00`: `m_ppBuffers` (`IDirectSoundBuffer8**`), `+0x04`: `m_nSlotFlags`, `+0x08`: `m_nNumChannels`
 *   - `+0x20`: `m_ppCachedBuffers`, `+0x24`: `m_nCachedCount` (`short`), `+0x26`: `m_wCachedInUseMask` (`unsigned short`), `+0x28`: `m_pParentSlot`
 *   - Stream-only: `+0x2c`: `m_hmmio` (`HMMIO`), `+0x40`: `m_pStreamBuffer`, `+0x44`: `m_hStreamFile` (`HANDLE`), `+0x58`: `m_ovFile` (`OggVorbis_File`)
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `hSound` via same-TU custom-ABI `ResolveSoundHandle` (`ecx=hSound`, `edx=&nFlags`, `eax=&nIndex`, stack `&nCategory`) and enters `g_csSoundAPI`.
 * 2. When `pSlot != NULL` and `g_nSoundApiNoSound != 1`:
 *    - Releases all non-in-use buffers in `m_ppCachedBuffers` (calling `Release()` twice per entry), frees the array, and zeroes `+0x20/+0x24/+0x26`.
 *    - If `m_pParentSlot != NULL` and the parent has active cached buffers, clears matching bits in `m_pParentSlot->m_wCachedInUseMask` and nulls those entries in `m_ppBuffers`, then nulls `m_pParentSlot`.
 *    - If `m_ppBuffers != NULL`, clears bit `0x80` of `m_nSlotFlags`, releases every non-null channel buffer twice; for stream slots (`nFlags & 4`), frees `m_pStreamBuffer`, calls `ov_clear(&m_ovFile)` and `CloseHandle(m_hStreamFile)` when `(nFlags & 0xC) && m_hStreamFile`, and closes `m_hmmio` via `mmioClose`; then frees `m_ppBuffers`.
 * 3. Zero-fills the entire slot (`0x340` bytes / `0xd0` dwords for streams, `0x328` bytes / `0xca` dwords otherwise) via `rep stosd` and leaves `g_csSoundAPI`.
 */

#include <stddef.h>
#include <string.h>

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long SpinCount;
};

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
    __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
    __declspec(dllimport) unsigned int __stdcall mmioClose(void* hmmio, unsigned int fuClose);
    void __cdecl ov_clear(void* pVorbisFile);
}

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;       // +0x00
    unsigned int m_nSlotFlags;               // +0x04
    int m_nNumChannels;                      // +0x08
    unsigned char m_pad0C[0x14];
    IDirectSoundBuffer8** m_ppCachedBuffers; // +0x20
    short m_nCachedCount;                    // +0x24
    unsigned short m_wCachedInUseMask;       // +0x26
    CSoundChannelSlot* m_pParentSlot;        // +0x28
    unsigned char m_pad2C[0x328 - 0x2c];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;       // +0x00
    unsigned int m_nSlotFlags;               // +0x04
    int m_nNumChannels;                      // +0x08
    unsigned char m_pad0C[0x14];
    IDirectSoundBuffer8** m_ppCachedBuffers; // +0x20
    short m_nCachedCount;                    // +0x24
    unsigned short m_wCachedInUseMask;       // +0x26
    CSoundChannelSlot* m_pParentSlot;        // +0x28
    void* m_hmmio;                           // +0x2c
    unsigned char m_pad30[0x10];
    unsigned char* m_pStreamBuffer;          // +0x40
    void* m_hStreamFile;                     // +0x44
    unsigned char m_pad48[0x10];
    unsigned char m_ovFile[0x340 - 0x58];    // +0x58
};

extern int g_nSoundApiNoSound;
extern CRITICAL_SECTION g_csSoundAPI;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

static __declspec(noinline) CSoundChannelSlot* ResolveSoundHandle(
    unsigned int hSound,
    unsigned int* pFlags,
    unsigned int* pCategory,
    unsigned int* pIndex)
{
    if (hSound == 0xFFFFFFFF || hSound == 0xFEEEFEEE) {
        return NULL;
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
    return NULL;
}

void SoundAPI_ReleaseSound(unsigned int hSound) {
    unsigned int nIndex;
    unsigned int nCategory;
    unsigned int nFlags;

    nIndex = 0;
    nFlags = 0;
    nCategory = 0;

    if (hSound == 0xFFFFFFFF) {
        return;
    }

    CSoundChannelSlot* pSlot = ResolveSoundHandle(hSound, &nFlags, &nCategory, &nIndex);
    EnterCriticalSection(&g_csSoundAPI);
    if (pSlot != NULL) {
        if (g_nSoundApiNoSound != 1) {
            if (pSlot->m_ppCachedBuffers != NULL) {
                for (int i = 0; i < pSlot->m_nCachedCount; i++) {
                    if (pSlot->m_ppCachedBuffers[i] != NULL && !((1 << i) & pSlot->m_wCachedInUseMask)) {
                        pSlot->m_ppCachedBuffers[i]->Release();
                        pSlot->m_ppCachedBuffers[i]->Release();
                    }
                }
                delete[] pSlot->m_ppCachedBuffers;
                pSlot->m_ppCachedBuffers = NULL;
                pSlot->m_nCachedCount = 0;
                pSlot->m_wCachedInUseMask = 0;
            }

            if (pSlot->m_pParentSlot != NULL) {
                if (pSlot->m_pParentSlot->m_ppBuffers != NULL && pSlot->m_pParentSlot->m_nCachedCount != 0) {
                    for (int i = 0; i < pSlot->m_nNumChannels; i++) {
                        for (int j = 0; j < pSlot->m_pParentSlot->m_nCachedCount; j++) {
                            if (pSlot->m_pParentSlot->m_ppCachedBuffers[j] == pSlot->m_ppBuffers[i]) {
                                pSlot->m_pParentSlot->m_wCachedInUseMask &= ~(1 << j);
                                pSlot->m_ppBuffers[i] = NULL;
                            }
                        }
                    }
                }
                pSlot->m_pParentSlot = NULL;
            }

            if (pSlot->m_ppBuffers != NULL) {
                pSlot->m_nSlotFlags &= ~0x80;
                for (int i = 0; i < pSlot->m_nNumChannels; i++) {
                    if (pSlot->m_ppBuffers[i] != NULL) {
                        pSlot->m_ppBuffers[i]->Release();
                        pSlot->m_ppBuffers[i]->Release();
                    }
                }
                if (nFlags & 4) {
                    CSoundStreamSlot* pStream = (CSoundStreamSlot*)pSlot;
                    delete[] pStream->m_pStreamBuffer;
                    if ((nFlags & 0xC) != 0 && pStream->m_hStreamFile != NULL) {
                        ov_clear(pStream->m_ovFile);
                        CloseHandle(pStream->m_hStreamFile);
                        pStream->m_hStreamFile = NULL;
                    }
                    if (pStream->m_hmmio != NULL) {
                        mmioClose(pStream->m_hmmio, 0);
                    }
                }
                delete[] pSlot->m_ppBuffers;
                pSlot->m_ppBuffers = NULL;
            }
        }

        if (nFlags & 4) {
            memset(pSlot, 0, sizeof(CSoundStreamSlot));
        } else {
            memset(pSlot, 0, sizeof(CSoundChannelSlot));
        }
    }
    LeaveCriticalSection(&g_csSoundAPI);
}
