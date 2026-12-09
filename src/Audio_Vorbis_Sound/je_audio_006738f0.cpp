// Function: je_audio_006738f0
// Address:  0x006738f0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:23:05.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006738f0
/*
 * Notes:
 * DequeueAudioEvent(uint32_t* pOutParam1, uint32_t* pOutParam2, uint32_t* pOutParam3) (0x006738f0, 239 bytes) pops the next queued audio callback event from the global singly linked audio event queue under a Win32 critical section in Audio_Vorbis_Sound.cpp.
 * 
 * Parameters & Globals:
 * - pOutParam1 (cdecl +0x4, required), pOutParam2 (+0x8, optional), pOutParam3 (+0xc, optional): out-pointers receiving event payload dwords (m_nParam1 at +0x08, m_nParam2 at +0x0c, m_nParam3 at +0x10).
 * - g_nAudioInitState (0x0088836c) and g_nAudioActive (0x00888370): subsystem readiness flags; returns -1 immediately if g_nAudioInitState != 1 && g_nAudioActive == 0.
 * - g_csAudioQueue (0x007ef2a8): Win32 CRITICAL_SECTION entered via EnterCriticalSection and released via LeaveCriticalSection.
 * - g_pAudioEventHead (0x00821b64): head pointer of CAudioEvent nodes (m_nEventType at +0x00, m_pNext at +0x14).
 * - RemoveAudioEvent (0x006734f0): static same-TU helper unlinking and deleting a CAudioEvent node.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots g_pAudioEventHead and returns -1 if the audio subsystem is inactive.
 * 2. Enters g_csAudioQueue. If the head node is null, leaves the critical section, zeroes *pOutParam1 (and optional pOutParam2/pOutParam3), and returns -1.
 * 3. If pHead->m_nEventType is -1 or 0xfeeefeee (freed-heap sentinel), leaves the critical section, zeroes outputs, clears g_pAudioEventHead = 0, and returns -1.
 * 4. Otherwise copies m_nParam1..3 into the output pointers, removes and frees pHead via RemoveAudioEvent(pHead), leaves the critical section, and returns nEventType.
 * 
 * Codegen Notes:
 * Defining RemoveAudioEvent as static __declspec(noinline) in the same TU and caching g_pAudioEventHead in a local keeps eax/ecx/edx live across the traversal loop, causing MSVC 7.1 (/O2) to synthesize the exact custom register-ABI call passing pTarget in esi with zero stack arguments.
 */

#include <windows.h>

struct CAudioEvent {
    int32_t      m_nEventType;
    uint32_t     m_nReserved;
    uint32_t     m_nParam1;
    uint32_t     m_nParam2;
    uint32_t     m_nParam3;
    CAudioEvent* m_pNext;
};

extern int32_t g_nAudioInitState;
extern int32_t g_nAudioActive;
extern CRITICAL_SECTION g_csAudioQueue;
extern CAudioEvent* g_pAudioEventHead;

static __declspec(noinline) void RemoveAudioEvent(CAudioEvent* pTarget) {
    CAudioEvent* pHead = g_pAudioEventHead;
    CAudioEvent* pPrev = 0;
    CAudioEvent* pCur = pHead;
    while (pCur != 0) {
        if (pCur == pTarget) {
            if (pPrev != 0) {
                pPrev->m_pNext = pCur->m_pNext;
            }
            if (pTarget == pHead) {
                g_pAudioEventHead = pTarget->m_pNext;
            }
            delete pTarget;
            return;
        }
        pPrev = pCur;
        pCur = pCur->m_pNext;
    }
}

int32_t DequeueAudioEvent(uint32_t* pOutParam1, uint32_t* pOutParam2, uint32_t* pOutParam3) {
    CAudioEvent* pHead = g_pAudioEventHead;
    if (g_nAudioInitState != 1 && g_nAudioActive == 0) {
        return -1;
    }

    EnterCriticalSection(&g_csAudioQueue);
    if (pHead != 0) {
        int32_t nEventType = pHead->m_nEventType;
        if (nEventType == -1 || nEventType == (int32_t)0xfeeefeee) {
            LeaveCriticalSection(&g_csAudioQueue);
            if (pOutParam2 != 0) {
                *pOutParam2 = 0;
            }
            if (pOutParam3 != 0) {
                *pOutParam3 = 0;
            }
            *pOutParam1 = 0;
            g_pAudioEventHead = 0;
            return -1;
        }

        *pOutParam1 = pHead->m_nParam1;
        if (pOutParam2 != 0) {
            *pOutParam2 = pHead->m_nParam2;
        }
        if (pOutParam3 != 0) {
            *pOutParam3 = pHead->m_nParam3;
        }
        RemoveAudioEvent(pHead);
        LeaveCriticalSection(&g_csAudioQueue);
        return nEventType;
    }

    LeaveCriticalSection(&g_csAudioQueue);
    *pOutParam1 = 0;
    if (pOutParam2 != 0) {
        *pOutParam2 = 0;
    }
    if (pOutParam3 != 0) {
        *pOutParam3 = 0;
    }
    return -1;
}
