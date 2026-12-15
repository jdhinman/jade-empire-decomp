// Function: je_audio_006735f0
// Address:  0x006735f0 (462 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:02:05.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006735f0
/*
 * Notes:
 * Subsystem & Role: SoundAPI audio playback completion monitor (SoundAPI.cpp, SoundAPI_UpdateSoundWatches). Polls the global singly-linked sound watch list under a critical section to detect finished or invalidated sounds and queue completion notifications.
 * 
 * Data Structures & Globals:
 * - g_pSoundWatches (0x821b60) / g_pCompletedWatches (0x821b64): linked lists of 24-byte SSoundWatchNode structs (+0x00 m_hSound, +0x04 m_nUserData, +0x08 m_nResult, +0x0c m_pCallback, +0x10 m_pCallbackData, +0x14 m_pNext).
 * - g_csSoundWatches (0x7ef2a8): Win32 CRITICAL_SECTION guarding watch list traversal and removal.
 * - g_nSoundApiNoSound (0x88836c) and g_pDirectSound (0x888370): early-outs when audio is enabled but DirectSound is uninitialized.
 * - CSoundChannelSlot fields: +0x00 m_ppBuffers (IDirectSoundBuffer8**), +0x08 m_nNumChannels, +0x18 m_dwDuration (ms), +0x1c m_dwStartTime (GetTickCount ms).
 * 
 * Algorithm & Edge Cases:
 * - Guards against freed-heap sentinel handle 0xFEEEFEEE by clearing g_pSoundWatches to NULL and logging via OutputDebugStringA.
 * - Resolves each handle via ResolveSoundHandle; removes watches whose slot is null, has zero channels (in no-sound mode), or has null buffer array (logging a warning).
 * - Skips category 15 handles. In no-sound mode, completes once GetTickCount() exceeds m_dwStartTime + m_dwDuration. With DirectSound active, queries IDirectSoundBuffer8::GetCurrentPosition (logging errors at SoundAPI.cpp line 5051 / 0x13bb); when play and write cursors match and elapsed time exceeds max(m_dwDuration, 1500) ms, appends a completed node with m_nResult = 0xFFFFFFFF and removes the active watch.
 * 
 * Codegen Details:
 * - Same-TU static __declspec(noinline) helpers ResolveSoundHandle, AppendCompletedWatch (hSound in ebx), and RemoveSoundWatch (pTarget in esi) reproduce the exact custom register ABIs; breaking out of the watch loop on 0xFEEEFEEE enables MSVC 7.1 to shrink-wrap push/pop ebx,edi inside the non-empty list guard.
 */

#include <stdlib.h>

struct SCriticalSection {
    unsigned char m_data[24];
};

struct IDirectSoundBuffer8 {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCaps(void* pDSBufferCaps) = 0;
    virtual long __stdcall GetCurrentPosition(unsigned long* pdwCurrentPlayCursor, unsigned long* pdwCurrentWriteCursor) = 0;
};

struct CSoundChannelSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x0c];
    unsigned long m_dwDuration;
    unsigned long m_dwStartTime;
    unsigned char m_pad20[0x328 - 0x20];
};

struct CSoundStreamSlot {
    IDirectSoundBuffer8** m_ppBuffers;
    unsigned int m_nSlotFlags;
    int m_nNumChannels;
    unsigned char m_pad0c[0x0c];
    unsigned long m_dwDuration;
    unsigned long m_dwStartTime;
    unsigned char m_pad20[0x340 - 0x20];
};

struct SSoundWatchNode {
    unsigned int m_hSound;
    unsigned int m_nUserData;
    unsigned int m_nResult;
    void* m_pCallback;
    void* m_pCallbackData;
    SSoundWatchNode* m_pNext;
};

extern int g_nSoundApiNoSound;
extern void* g_pDirectSound;
extern SCriticalSection g_csSoundWatches;
extern SSoundWatchNode* g_pSoundWatches;
extern SSoundWatchNode* g_pCompletedWatches;
extern CSoundChannelSlot g_SoundSlotsType1[256];
extern CSoundStreamSlot g_SoundSlotsType4[256];
extern CSoundChannelSlot g_SoundSlotsType2[256];

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(SCriticalSection* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(SCriticalSection* lpCriticalSection);
    __declspec(dllimport) unsigned long __stdcall GetTickCount();
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
}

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

static __declspec(noinline) SSoundWatchNode* AppendCompletedWatch(unsigned int hSound) {
    SSoundWatchNode* pCur = g_pCompletedWatches;
    if (pCur != 0) {
        while (pCur->m_pNext != 0) {
            pCur = pCur->m_pNext;
        }
        pCur->m_pNext = (SSoundWatchNode*)malloc(sizeof(SSoundWatchNode));
        if (pCur->m_pNext == 0) {
            return 0;
        }
        pCur->m_pNext->m_hSound = hSound;
        pCur->m_pNext->m_pNext = 0;
        pCur->m_pNext->m_pCallback = 0;
        pCur->m_pNext->m_pCallbackData = 0;
        pCur->m_pNext->m_nResult = 0;
        pCur->m_pNext->m_nUserData = 0;
        return pCur->m_pNext;
    }
    g_pCompletedWatches = (SSoundWatchNode*)malloc(sizeof(SSoundWatchNode));
    if (g_pCompletedWatches == 0) {
        return 0;
    }
    g_pCompletedWatches->m_hSound = hSound;
    g_pCompletedWatches->m_pNext = 0;
    g_pCompletedWatches->m_pCallback = 0;
    g_pCompletedWatches->m_pCallbackData = 0;
    g_pCompletedWatches->m_nResult = 0;
    g_pCompletedWatches->m_nUserData = 0;
    return g_pCompletedWatches;
}

static __declspec(noinline) void RemoveSoundWatch(SSoundWatchNode* pTarget) {
    SSoundWatchNode* pHead = g_pSoundWatches;
    SSoundWatchNode* pCur = pHead;
    SSoundWatchNode* pPrev = 0;
    while (pCur != 0) {
        if (pCur == pTarget) {
            if (pPrev != 0) {
                pPrev->m_pNext = pCur->m_pNext;
            }
            if (pTarget == pHead) {
                g_pSoundWatches = pTarget->m_pNext;
            }
            free(pTarget);
            return;
        }
        pPrev = pCur;
        pCur = pCur->m_pNext;
    }
}

void SoundAPI_UpdateSoundWatches() {
    SSoundWatchNode* pWatch = g_pSoundWatches;
    unsigned int nIndex = 0;
    unsigned int nFlags = 0;
    unsigned int nCategory = 0;

    if (g_nSoundApiNoSound != 1 && g_pDirectSound == 0) {
        return;
    }

    EnterCriticalSection(&g_csSoundWatches);

    while (pWatch != 0) {
        if (pWatch->m_hSound == 0xFEEEFEEE) {
            g_pSoundWatches = 0;
            OutputDebugStringA("\n\n\n******************SOUNDAPI: Set SoundWatches to NULL****************\n\n\n\n");
            break;
        }

        CSoundChannelSlot* pSlot = ResolveSoundHandle(pWatch->m_hSound, &nFlags, &nCategory, &nIndex);
        if (pSlot == 0) {
            RemoveSoundWatch(pWatch);
            break;
        }

        if (g_nSoundApiNoSound == 1) {
            if (pSlot->m_nNumChannels == 0) {
                RemoveSoundWatch(pWatch);
                break;
            }
        } else {
            if (pSlot->m_ppBuffers == 0) {
                OutputDebugStringA("SOUNDAPI: sound has buffers == NULL. Removing\n");
                RemoveSoundWatch(pWatch);
                break;
            }
        }

        if (nCategory != 15) {
            if (g_nSoundApiNoSound == 1) {
                if (GetTickCount() > pSlot->m_dwStartTime + pSlot->m_dwDuration) {
                    SSoundWatchNode* pCompleted = AppendCompletedWatch(pWatch->m_hSound);
                    if (pCompleted != 0) {
                        pCompleted->m_nUserData = pWatch->m_nUserData;
                        pCompleted->m_pCallback = pWatch->m_pCallback;
                        pCompleted->m_pCallbackData = pWatch->m_pCallbackData;
                        pCompleted->m_nResult = 0xFFFFFFFF;
                    }
                    RemoveSoundWatch(pWatch);
                    break;
                }
            } else {
                if (pSlot->m_ppBuffers[nCategory] != 0) {
                    unsigned long dwPlayCursor = 0;
                    unsigned long dwWriteCursor = 0;
                    long hr = pSlot->m_ppBuffers[nCategory]->GetCurrentPosition(&dwPlayCursor, &dwWriteCursor);
                    if (hr != 0) {
                        SoundAPI_LogDirectSoundError(hr, ".\\SoundAPI.cpp", 0x13bb);
                    }
                    if (dwPlayCursor == dwWriteCursor) {
                        unsigned long dwNow = GetTickCount();
                        unsigned long dwDuration = pSlot->m_dwDuration;
                        if (dwDuration < 1500) {
                            dwDuration = 1500;
                        }
                        if (dwNow > pSlot->m_dwStartTime + dwDuration) {
                            SSoundWatchNode* pCompleted = AppendCompletedWatch(pWatch->m_hSound);
                            if (pCompleted != 0) {
                                pCompleted->m_nUserData = pWatch->m_nUserData;
                                pCompleted->m_pCallback = pWatch->m_pCallback;
                                pCompleted->m_pCallbackData = pWatch->m_pCallbackData;
                                pCompleted->m_nResult = 0xFFFFFFFF;
                            }
                            RemoveSoundWatch(pWatch);
                            break;
                        }
                    }
                }
            }
        }

        pWatch = pWatch->m_pNext;
    }

    LeaveCriticalSection(&g_csSoundWatches);
}
