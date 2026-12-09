// Function: je_crt_0058b7d0
// Address:  0x0058b7d0 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:52:27.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b7d0
/*
 * Notes:
 * Iterates a `CExoArrayList<CTimedEntry*>` container and deletes/removes entries whose world-timer expiration timestamp has passed (`CTimedEntryList::RemoveExpiredEntries`, `Engine_Runtime_CRT.cpp`, `__thiscall`, 0 stack args, called by `0x004cd9c0`).
 * 
 * Key structs & globals:
 * - `g_pAppManager` (`0x0076c924`): holds `CWorldTimer* m_pWorldTimer` at `+0xcc` (`GetWorldTime` at `0x004a5b40`, `CompareTime` at `0x004a5940`).
 * - `CTimedEntryList`: embeds `CExoArrayList<CTimedEntry*> m_aEntries` at `+0x00` (`m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, `m_pElement` at `+0x08`, `DelIndex` at `0x0057ebe0`; `operator[]` asserts `../commoninclude\exobase.h` line `0x72b`).
 * - `CTimedEntry`: holds `uint32_t m_nExpireDay` (`+0x10`) and `uint32_t m_nExpireTime` (`+0x14`).
 * 
 * Algorithm & side effects:
 * 1. Fetches `pTimer = g_pAppManager->m_pWorldTimer`; returns immediately if null.
 * 2. Initializes `nCurrentDay = 0` and `nCurrentTime = 0` and populates them via `pTimer->GetWorldTime(&nCurrentDay, &nCurrentTime)`.
 * 3. Loops `for (int i = 0; i < m_aEntries.m_nNum; i++)`:
 *    - Fetches `pEntry = GetEntry(i)` (returning `NULL` if `i >= m_aEntries.m_nNum`, otherwise indexing `m_aEntries[i]` with bounds assertion).
 *    - Reads `nExpDay = pEntry->m_nExpireDay` and `nExpTime = pEntry->m_nExpireTime` and checks `pTimer->CompareTime(nCurrentDay, nCurrentTime, nExpDay, nExpTime) == 1`.
 *    - When expired and `i < m_aEntries.m_nNum`, frees `m_aEntries[i]` (`operator delete`, `0x006b2306`) and removes index `i` via `m_aEntries.DelIndex(i)`.
 * 
 * Compiler codegen notes:
 * - Caching `nExpDay` and `nExpTime` in locals before `CompareTime` enforces loading `+0x10` before `+0x14` and selects the exact `ECX`/`EAX` register coloring across the entire loop (`73/73` instructions).
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CTimedEntry {
    uint8_t m_aPad00[0x10];
    uint32_t m_nExpireDay;  // +0x10
    uint32_t m_nExpireTime; // +0x14
};

struct CWorldTimer {
    void GetWorldTime(uint32_t* pDay, uint32_t* pTime);
    int CompareTime(uint32_t nDay1, uint32_t nTime1, uint32_t nDay2, uint32_t nTime2);
};

struct CExoApp {
    uint8_t m_aPad00[0xcc];
    CWorldTimer* m_pWorldTimer; // +0xcc
};

extern CExoApp* g_pAppManager;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
};

struct CTimedEntryList {
    CExoArrayList<CTimedEntry*> m_aEntries;

    CTimedEntry* GetEntry(int nIndex) {
        CTimedEntry* pEntry = 0;
        if (nIndex < m_aEntries.m_nNum) {
            pEntry = m_aEntries[nIndex];
        }
        return pEntry;
    }

    void RemoveExpiredEntries();
};

void CTimedEntryList::RemoveExpiredEntries()
{
    CWorldTimer* pTimer = g_pAppManager->m_pWorldTimer;
    if (!pTimer) {
        return;
    }

    uint32_t nCurrentDay = 0;
    uint32_t nCurrentTime = 0;
    pTimer->GetWorldTime(&nCurrentDay, &nCurrentTime);

    for (int i = 0; i < m_aEntries.m_nNum; i++) {
        CTimedEntry* pEntry = GetEntry(i);
        uint32_t nExpDay = pEntry->m_nExpireDay;
        uint32_t nExpTime = pEntry->m_nExpireTime;
        if (pTimer->CompareTime(nCurrentDay, nCurrentTime, nExpDay, nExpTime) == 1) {
            if (i < m_aEntries.m_nNum) {
                delete m_aEntries[i];
                m_aEntries.DelIndex(i);
            }
        }
    }
}
