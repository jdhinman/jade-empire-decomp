// Function: je_crt_004660c0
// Address:  0x004660c0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:11:18.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004660c0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine runtime statistics / telemetry tracker (`CStatTracker::RecordEntryHit` in `Engine_Runtime_CRT.cpp`). Increments the tracker's global update counter and scans an owned `CExoArrayList` of tracked entries to increment the hit counter on every entry matching `nEntryId`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CStatTracker*` in `ecx` (preserved in `edi`); `nEntryId` (`int`) on stack (`ret 0x4`).
 * - `+0x00` (`m_nTotalUpdates`, `int`): cumulative call counter incremented unconditionally on every invocation.
 * - `+0x04` (`m_aEntries`, `CExoArrayList<CTrackedStatEntry*>`): `+0x04` = `m_nNum`, `+0x08` = `m_nArraySize`, `+0x0c` = `m_pElements`.
 * - `CTrackedStatEntry`: `+0x00` = `m_nEntryId` (`int`), `+0x04` = `m_nHitCount` (`int`).
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pDebug`): invoked by `CExoArrayList::operator[]` on out-of-range index (`../commoninclude\exobase.h:1835`).
 * 
 * Algorithm & Side Effects:
 * 1. Increments `m_nTotalUpdates`.
 * 2. Loops `i` from `0` while `i < m_aEntries.m_nNum`:
 *    - Reads `m_aEntries[i]->m_nEntryId` via bounds-checked `operator[]`.
 *    - If it equals `nEntryId`, performs a second `m_aEntries[i]` lookup and increments `m_nHitCount` (`+0x04`).
 * 
 * Modding & Codegen Notes:
 * Because `m_aEntries[i]` is evaluated twice inside the loop (once for the ID comparison and once for the counter increment), MSVC 7.1 inlines two full `exobase.h:1835` bounds checks per iteration and shrink-wraps `push ebp` inside the `m_nNum > 0` check.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CTrackedStatEntry {
    int m_nEntryId;
    int m_nHitCount;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CStatTracker {
public:
    int m_nTotalUpdates;
    CExoArrayList<CTrackedStatEntry*> m_aEntries;

    void RecordEntryHit(int nEntryId);
};

void CStatTracker::RecordEntryHit(int nEntryId) {
    m_nTotalUpdates++;
    for (int i = 0; i < m_aEntries.m_nNum; ++i) {
        if (m_aEntries[i]->m_nEntryId == nEntryId) {
            m_aEntries[i]->m_nHitCount++;
        }
    }
}
