// Function: je_render_005d99c0
// Address:  0x005d99c0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:48:15.703Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d99c0
/*
 * Notes:
 * Subsystem: Rendering / Async Resource Streaming (`FlushAllAsyncResources`).
 * 
 * Role:
 * Synchronously cancels and drains all active asynchronous resource-streaming slots under a global mutex before shutdown or level teardown. Iterates over all slots in `g_AsyncResourceQueue`, marks each for flush, cancels active slots, and pumps the async I/O queue with alertable 1ms `SleepEx` waits until all pending I/O operations complete.
 * 
 * Parameters & Key Offsets:
 * - Takes no arguments (`__cdecl void()`, plain `ret`).
 * - Globals:
 *   - `g_AsyncMutex` (`0x79dfdc`): mutex initialized (`0x65fbb0`), locked (`0x65fc10`), and unlocked (`0x65fc20`).
 *   - `g_nResourceSlotCount` (`0x79bf20`): total slot count in `g_AsyncResourceQueue`.
 *   - `g_AsyncResourceQueue` (`0x79be60`): queue object (`MarkSlotForFlush` `0x647840`, `IsSlotActive` `0x647ae0`, `CancelSlot` `0x647b10`).
 *   - `g_nPendingIoCount` (`0x7ee658`): outstanding async I/O counter drained via `PumpAsyncIoQueue` (`0x646c10`).
 *   - Win32 `SleepEx` IAT (`0x6e1164`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes and locks `g_AsyncMutex`.
 * 2. Loops `i = 0 .. g_nResourceSlotCount - 1`: marks slot `i` for flush; if `IsSlotActive(i)` returns non-zero, cancels slot `i`, re-queries `IsSlotActive(i)`, and loops calling `PumpAsyncIoQueue()` + `SleepEx(1, 1)` while `g_nPendingIoCount > 0`.
 * 3. Unlocks `g_AsyncMutex` and returns.
 * 
 * Edge Cases & Codegen:
 * - Skips the entire loop and `EDI` save when `g_nResourceSlotCount <= 0`.
 * - Declaring `SleepEx` as `extern "C" __declspec(dllimport) unsigned long __stdcall` causes MSVC 7.1 `/O2` to hoist the IAT pointer into `EDI` before the outer loop.
 */

struct CAsyncMutex {
    int m_nData;
};

extern CAsyncMutex g_AsyncMutex;
extern int g_nResourceSlotCount;
extern int g_nPendingIoCount;

extern void __cdecl InitAsyncMutex(CAsyncMutex* pMutex);
extern void __cdecl LockAsyncMutex(CAsyncMutex* pMutex);
extern void __cdecl UnlockAsyncMutex(CAsyncMutex* pMutex);
extern void __cdecl PumpAsyncIoQueue();
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long dwMilliseconds, int bAlertable);

class CAsyncResourceQueue {
public:
    void MarkSlotForFlush(int nSlot);
    int IsSlotActive(int nSlot);
    void CancelSlot(int nSlot);
};

extern CAsyncResourceQueue g_AsyncResourceQueue;

void __cdecl FlushAllAsyncResources() {
    InitAsyncMutex(&g_AsyncMutex);
    LockAsyncMutex(&g_AsyncMutex);

    for (int i = 0; i < g_nResourceSlotCount; ++i) {
        g_AsyncResourceQueue.MarkSlotForFlush(i);
        if (g_AsyncResourceQueue.IsSlotActive(i)) {
            g_AsyncResourceQueue.CancelSlot(i);
            g_AsyncResourceQueue.IsSlotActive(i);
            while (g_nPendingIoCount > 0) {
                PumpAsyncIoQueue();
                SleepEx(1, 1);
            }
        }
    }

    UnlockAsyncMutex(&g_AsyncMutex);
}
