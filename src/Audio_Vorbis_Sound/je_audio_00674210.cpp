// Function: je_audio_00674210
// Address:  0x00674210 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:08:36.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00674210
/*
 * Notes:
 * Stops all active DirectSound audio playback and clears pending fade-in/fade-out tracking lists under the global audio critical section (Audio_Vorbis_Sound.cpp).
 * 
 * Global State & Struct Layouts:
 * - g_nAudioMode (0x88836c): Audio backend mode (1 = null/disabled DirectSound playback, other = DirectSound active).
 * - g_bAudioInitialized (0x888370): Non-zero when the audio subsystem has been initialized.
 * - g_csAudioLock (0x7ef2a8): Win32 CRITICAL_SECTION guarding fade lists and sample arrays.
 * - g_pFadeInList (0x821b60) and g_pFadeOutList (0x821b64): Singly-linked lists of SSoundFadeNode (m_pNext at +0x14).
 * - g_aStaticSamples[256] (0x7ef320, stride 0x328), g_aDynamicSamples[256] (0x821b68, stride 0x328), and g_aStreamSamples[256] (0x854368, stride 0x340): Each slot holds IDirectSoundBuffer** m_ppBuffers at +0x00 and int m_nNumBuffers at +0x08.
 * 
 * Algorithm:
 * 1. Returns immediately if g_nAudioMode != 1 and g_bAudioInitialized == 0.
 * 2. Enters g_csAudioLock, then drains both g_pFadeInList and g_pFadeOutList by repeatedly unlinking and freeing the head node via RemoveSoundFadeNode.
 * 3. If g_nAudioMode != 1, iterates all 256 slots of each of the three sample/stream banks. For each non-NULL m_ppBuffers array, queries each IDirectSoundBuffer via COM GetStatus (vtable +0x24) and calls Stop (vtable +0x48) whenever (dwStatus & 5) is non-zero (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING).
 * 4. Releases g_csAudioLock via LeaveCriticalSection.
 * 
 * Compiler Codegen Notes:
 * - Passing slot pointers into __forceinline helpers keeps esi anchored at offset +0x00 (m_ppBuffers) rather than biasing to +0x08 (m_nNumBuffers), while preserving signed jl loop bounds.
 * - Checking if (!pHead) return; before the while (pCur) loop reproduces the exact xor edx,edx; test ecx,ecx; mov eax,ecx; je sequence.
 */

#include "je_common.h"
#include <windows.h>
#include <stdlib.h>

struct SSoundFadeNode {
    unsigned char m_pad00[0x14];
    SSoundFadeNode* m_pNext;
};

struct IDirectSoundBuffer {
    virtual HRESULT __stdcall QueryInterface(void*, void**) = 0; // 0x00
    virtual ULONG __stdcall AddRef() = 0;                         // 0x04
    virtual ULONG __stdcall Release() = 0;                        // 0x08
    virtual HRESULT __stdcall GetCaps(void*) = 0;                 // 0x0c
    virtual HRESULT __stdcall GetCurrentPosition(DWORD*, DWORD*) = 0; // 0x10
    virtual HRESULT __stdcall GetFormat(void*, DWORD, DWORD*) = 0;    // 0x14
    virtual HRESULT __stdcall GetVolume(LONG*) = 0;               // 0x18
    virtual HRESULT __stdcall GetPan(LONG*) = 0;                  // 0x1c
    virtual HRESULT __stdcall GetFrequency(DWORD*) = 0;           // 0x20
    virtual HRESULT __stdcall GetStatus(DWORD* pdwStatus) = 0;    // 0x24
    virtual HRESULT __stdcall Initialize(void*, void*) = 0;       // 0x28
    virtual HRESULT __stdcall Lock(DWORD, DWORD, void**, DWORD*, void**, DWORD*, DWORD) = 0; // 0x2c
    virtual HRESULT __stdcall Play(DWORD, DWORD, DWORD) = 0;      // 0x30
    virtual HRESULT __stdcall SetCurrentPosition(DWORD) = 0;      // 0x34
    virtual HRESULT __stdcall SetFormat(void*) = 0;               // 0x38
    virtual HRESULT __stdcall SetVolume(LONG) = 0;                // 0x3c
    virtual HRESULT __stdcall SetPan(LONG) = 0;                   // 0x40
    virtual HRESULT __stdcall SetFrequency(DWORD) = 0;            // 0x44
    virtual HRESULT __stdcall Stop() = 0;                         // 0x48
};

struct SSoundSampleSlot {
    IDirectSoundBuffer** m_ppBuffers;
    int m_nReserved;
    int m_nNumBuffers;
    unsigned char m_pad0C[0x31c];
};

struct SSoundStreamSlot {
    IDirectSoundBuffer** m_ppBuffers;
    int m_nReserved;
    int m_nNumBuffers;
    unsigned char m_pad0C[0x334];
};

extern int g_nAudioMode;
extern int g_bAudioInitialized;
extern CRITICAL_SECTION g_csAudioLock;
extern SSoundFadeNode* g_pFadeInList;
extern SSoundFadeNode* g_pFadeOutList;
extern SSoundSampleSlot g_aStaticSamples[256];
extern SSoundSampleSlot g_aDynamicSamples[256];
extern SSoundStreamSlot g_aStreamSamples[256];

static void RemoveSoundFadeNode(SSoundFadeNode*& pHead, SSoundFadeNode* pTarget) {
    SSoundFadeNode* pPrev = NULL;
    SSoundFadeNode* pCur = pHead;
    if (!pHead) return;
    while (pCur) {
        if (pCur == pTarget) {
            if (pPrev != NULL) {
                pPrev->m_pNext = pCur->m_pNext;
            }
            pHead = pTarget->m_pNext;
            free(pTarget);
            break;
        }
        pPrev = pCur;
        pCur = pCur->m_pNext;
    }
}

static __forceinline void StopSampleSlot(SSoundSampleSlot* pSlot, DWORD& dwStatus) {
    if (pSlot->m_ppBuffers != NULL) {
        for (int j = 0; j < pSlot->m_nNumBuffers; j++) {
            pSlot->m_ppBuffers[j]->GetStatus(&dwStatus);
            if (dwStatus & 5) {
                pSlot->m_ppBuffers[j]->Stop();
            }
        }
    }
}

static __forceinline void StopStreamSlot(SSoundStreamSlot* pSlot, DWORD& dwStatus) {
    if (pSlot->m_ppBuffers != NULL) {
        for (int j = 0; j < pSlot->m_nNumBuffers; j++) {
            pSlot->m_ppBuffers[j]->GetStatus(&dwStatus);
            if (dwStatus & 5) {
                pSlot->m_ppBuffers[j]->Stop();
            }
        }
    }
}

void SoundAPI_StopAllSounds() {
    if (g_nAudioMode != 1 && g_bAudioInitialized == 0) {
        return;
    }
    EnterCriticalSection(&g_csAudioLock);
    while (g_pFadeInList != NULL) {
        RemoveSoundFadeNode(g_pFadeInList, g_pFadeInList);
    }
    while (g_pFadeOutList != NULL) {
        RemoveSoundFadeNode(g_pFadeOutList, g_pFadeOutList);
    }
    if (g_nAudioMode != 1) {
        DWORD dwStatus;
        for (int i = 0; i < 256; i++) StopSampleSlot(&g_aStaticSamples[i], dwStatus);
        for (int i = 0; i < 256; i++) StopSampleSlot(&g_aDynamicSamples[i], dwStatus);
        for (int i = 0; i < 256; i++) StopStreamSlot(&g_aStreamSamples[i], dwStatus);
    }
    LeaveCriticalSection(&g_csAudioLock);
}
