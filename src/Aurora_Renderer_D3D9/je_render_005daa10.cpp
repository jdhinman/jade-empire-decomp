// Function: je_render_005daa10
// Address:  0x005daa10 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:01.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005daa10
/*
 * Notes:
 * FlushAllAsyncSlots (0x005daa10, 156 bytes) acquires the global async resource lock, iterates over every slot in g_pAsyncManager, flushes each slot, drains any active async worker tasks while pumping the queue, and releases the lock.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl void).
 * - g_AsyncLock (0x0079dfdc): Global synchronization lock initialized via InitAsyncLock (0x0065fbb0), entered via AcquireAsyncLock (0x0065fc10), and exited via ReleaseAsyncLock (0x0065fc20).
 * - g_pAsyncManager (0x0075ecf4): Global async resource manager holding m_nSlotCount at offset +0xc0 and exposing FlushSlot (0x00647840), FindSlot (0x00647ae0), and GetSlotHandle (0x00647b10).
 * - g_nAsyncWorkerCount (0x007ee658): Active async worker counter polled inside the drain loop.
 * - g_pfnSleepEx (IAT 0x006e1164): Win32 SleepEx(1, TRUE) called between PumpAsyncQueue() (0x00646c10) iterations.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes and acquires g_AsyncLock.
 * 2. For each slot index i from 0 to g_pAsyncManager->m_nSlotCount - 1:
 *    - Calls FlushSlot(i).
 *    - If FindSlot(i) returns non-null, queries GetSlotHandle(i) and FindSlot(i), then loops while g_nAsyncWorkerCount > 0, calling PumpAsyncQueue() and SleepEx(1, 1).
 * 3. Releases g_AsyncLock.
 * 
 * Compiler & Codegen Notes:
 * - Shrink-wraps push edi / pop edi around the slot loop to cache the SleepEx IAT function pointer across iterations.
 */

#include "je_common.h"

struct CAsyncLock {
    int m_nState;
};

class CAsyncResourceSlot;

class CAsyncResourceManager {
public:
    unsigned char m_pad00[0xC0];
    int m_nSlotCount;

    void FlushSlot(int nSlotIndex);
    CAsyncResourceSlot* FindSlot(int nSlotIndex);
    int GetSlotHandle(int nSlotIndex);
};

extern CAsyncLock g_AsyncLock;
extern CAsyncResourceManager* g_pAsyncManager;
extern int g_nAsyncWorkerCount;

extern void __cdecl InitAsyncLock(CAsyncLock* pLock);
extern void __cdecl AcquireAsyncLock(CAsyncLock* pLock);
extern void __cdecl ReleaseAsyncLock(CAsyncLock* pLock);
extern void __cdecl PumpAsyncQueue();
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long dwMilliseconds, int bAlertable);

void __cdecl FlushAllAsyncSlots() {
    InitAsyncLock(&g_AsyncLock);
    AcquireAsyncLock(&g_AsyncLock);

    for (int i = 0; i < g_pAsyncManager->m_nSlotCount; i++) {
        g_pAsyncManager->FlushSlot(i);
        if (g_pAsyncManager->FindSlot(i) != 0) {
            g_pAsyncManager->GetSlotHandle(i);
            g_pAsyncManager->FindSlot(i);
            while (g_nAsyncWorkerCount > 0) {
                PumpAsyncQueue();
                SleepEx(1, 1);
            }
        }
    }

    ReleaseAsyncLock(&g_AsyncLock);
}
