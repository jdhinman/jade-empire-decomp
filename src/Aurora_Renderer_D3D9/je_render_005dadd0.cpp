// Function: je_render_005dadd0
// Address:  0x005dadd0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:25:02.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dadd0
/*
 * Notes:
 * CAsyncTextureHandle::WaitForLoad (0x005dadd0, 147 bytes) synchronizes on the global async resource lock, looks up the texture handle's streaming slot, pumps the async resource queue until the pending request completes, and releases the lock.
 * 
 * Parameters & Key Fields:
 * - this (CAsyncTextureHandle*): Async resource handle with m_nRequestId (+0x18) and m_nSlotId (+0x1c).
 * - g_AsyncLock (0x0079dfdc): Global synchronization lock initialized via InitAsyncLock (0x0065fbb0), entered via AcquireAsyncLock (0x0065fc10), and exited via ReleaseAsyncLock (0x0065fc20).
 * - g_pAsyncManager (0x0075ecf4): Global async resource manager providing FindSlot (0x00647ae0) and GetSlotHandle (0x00647b10).
 * - g_nAsyncWorkerCount (0x007ee658): Active worker thread count; when > 0, yields via SleepEx(1, TRUE) (IAT 0x006e1164) between queue pumps.
 * 
 * Algorithm & Side Effects:
 * 1. Calls InitAsyncLock(&g_AsyncLock) and AcquireAsyncLock(&g_AsyncLock).
 * 2. Looks up pSlot = g_pAsyncManager->FindSlot(m_nSlotId).
 * 3. If pSlot is non-null, sets bFound = true, retrieves nHandle = g_pAsyncManager->GetSlotHandle(m_nSlotId), and loops while pSlot->IsRequestPending(m_nRequestId, nHandle) (0x00647060) returns non-zero: calling PumpAsyncQueue() (0x00646c10) and yielding with SleepEx(1, 1) if g_nAsyncWorkerCount > 0.
 * 4. Calls ReleaseAsyncLock(&g_AsyncLock) and returns bFound.
 * 
 * Compiler & Codegen Notes:
 * - Shrink-wraps push ebp / pop ebp inside the non-null pSlot branch and duplicates the while-loop condition check before and at the bottom of the loop.
 */

#include "je_common.h"

struct CAsyncLock {
    int m_nState;
};

class CAsyncResourceSlot {
public:
    int IsRequestPending(int nRequestId, int nHandle);
};

class CAsyncResourceManager {
public:
    CAsyncResourceSlot* FindSlot(int nSlotId);
    int GetSlotHandle(int nSlotId);
};

extern CAsyncLock g_AsyncLock;
extern CAsyncResourceManager* g_pAsyncManager;
extern int g_nAsyncWorkerCount;

extern void __cdecl InitAsyncLock(CAsyncLock* pLock);
extern void __cdecl AcquireAsyncLock(CAsyncLock* pLock);
extern void __cdecl ReleaseAsyncLock(CAsyncLock* pLock);
extern void __cdecl PumpAsyncQueue();
extern unsigned long (__stdcall *g_pfnSleepEx)(unsigned long dwMilliseconds, int bAlertable);

class CAsyncTextureHandle {
public:
    unsigned char m_pad00[0x18];
    int m_nRequestId;
    int m_nSlotId;

    bool WaitForLoad();
};

bool CAsyncTextureHandle::WaitForLoad() {
    InitAsyncLock(&g_AsyncLock);
    bool bFound = false;
    AcquireAsyncLock(&g_AsyncLock);

    CAsyncResourceSlot* pSlot = g_pAsyncManager->FindSlot(m_nSlotId);
    if (pSlot != 0) {
        bFound = true;
        int nHandle = g_pAsyncManager->GetSlotHandle(m_nSlotId);
        while (pSlot->IsRequestPending(m_nRequestId, nHandle)) {
            PumpAsyncQueue();
            if (g_nAsyncWorkerCount > 0) {
                g_pfnSleepEx(1, 1);
            }
        }
    }

    ReleaseAsyncLock(&g_AsyncLock);
    return bFound;
}
