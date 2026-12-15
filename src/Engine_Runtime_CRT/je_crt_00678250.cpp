// Function: je_crt_00678250
// Address:  0x00678250 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:53:18.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00678250
/*
 * Notes:
 * Subsystem / Role:
 * Resource handle release helper (`CExoResourceManager::ReleaseResource`) in `Engine_Runtime_CRT.cpp`. Decrements the reference count of a cached resource entry, stamps its last-released timestamp using the engine's high-resolution timer for LRU/cache eviction tracking, and nulls out the caller's pointer slot.
 * 
 * Parameters & Key Struct Offsets:
 * - `ppEntry` (`[esp+0x4]`, callee-cleaned `ret 0x4`): pointer to the caller's `CExoResourceEntry*` handle slot.
 * - `CExoResourceEntry` layout:
 *   - `+0x08`: `unsigned int m_nRefCount` — active reference count.
 *   - `+0x10`: `unsigned __int64 m_nLastReleaseTime` (low 32 bits at `+0x10`, high 32 bits at `+0x14`) — 64-bit timestamp of most recent release.
 * - Global `g_pExoBase` (`0x0076c588`): singleton pointer to `CExoBase`, whose `+0x04` field holds `CExoTimers* m_pExoTimers`.
 * 
 * Algorithm & Side Effects:
 * 1. If `ppEntry == NULL`, returns immediately without dereferencing.
 * 2. Loads `pEntry = *ppEntry`. If `pEntry->m_nRefCount != 0`, decrements `m_nRefCount` by 1 and stores `g_pExoBase->m_pExoTimers->GetHighResolutionTimer()` (`EDX:EAX`) into `pEntry->m_nLastReleaseTime`.
 * 3. Clears `*ppEntry = NULL` to prevent dangling handle reuse.
 * 
 * Edge Cases & Codegen Notes:
 * - Safely handles a null `ppEntry`, and guards against underflowing `m_nRefCount` when already zero; assumes `*ppEntry` is non-null whenever `ppEntry` is non-null.
 * - MSVC 7.1 `/O2 /G7` emits `add eax, 0xffffffff` for the decrement and saves `ESI` lazily inside the `ppEntry != NULL` branch.
 */

class CExoTimers {
public:
    unsigned __int64 GetHighResolutionTimer();
};

class CExoBase {
public:
    unsigned char m_pad00[4];
    CExoTimers* m_pExoTimers;
};

extern CExoBase* g_pExoBase;

struct CExoResourceEntry {
    unsigned char m_pad00[8];
    unsigned int m_nRefCount;
    unsigned int m_nReserved0C;
    unsigned __int64 m_nLastReleaseTime;
};

class CExoResourceManager {
public:
    void ReleaseResource(CExoResourceEntry** ppEntry);
};

void CExoResourceManager::ReleaseResource(CExoResourceEntry** ppEntry) {
    if (ppEntry != 0) {
        CExoResourceEntry* pEntry = *ppEntry;
        if (pEntry->m_nRefCount != 0) {
            pEntry->m_nRefCount--;
            pEntry->m_nLastReleaseTime = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
        }
        *ppEntry = 0;
    }
}
