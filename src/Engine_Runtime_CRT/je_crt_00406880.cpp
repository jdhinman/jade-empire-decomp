// Function: je_crt_00406880
// Address:  0x00406880 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:11:11.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406880
/*
 * Notes:
 * CEntryTable::FindOrInsertEntry performs a sorted binary search over the global CExoArrayList<CEntry*> table (`g_arrEntries`) for a 4-byte `CKey` and inserts a newly allocated 20-byte `CEntry` at the sorted insertion index if no matching entry exists.
 * 
 * Parameters & Key Layouts:
 * - `CKey key` (4 bytes, passed by value on stack, cleaned via `ret 4`): wraps `int m_nId` with a self-assignment-checked copy constructor and `operator=` (`if (this != &rOther) m_nId = rOther.m_nId;`) and default constructor initializing from `CKey::g_InvalidKey`.
 * - `CExoArrayList<T>` (12 bytes): `int m_nNum` (`+0x00`), `int m_nAlloc` (`+0x04`), `T* m_pData` (`+0x08`). `operator[]` asserts `0 <= nIdx < m_nNum` via `g_pGlobals->m_pAssert->Report(0x72b, "../commoninclude\\exobase.h", 0)`. `Insert(const T&, int)` takes the item by const reference.
 * - `CEntry` (20 bytes / `0x14`): `CKey m_key` at `+0x00`, `CExoArrayList<void*> m_arr` at `+0x04..+0x0c`, and `int m_n10` at `+0x10`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `BinarySearchEntries(key, 0, g_arrEntries.m_nNum - 1)` (copy-constructing `key` onto the call stack) to obtain insertion/match index `nIdx`.
 * 2. If `nIdx < g_arrEntries.m_nNum`, fetches `g_arrEntries[nIdx]` (with lower-bound assert `nIdx >= 0`) and returns `nIdx` if `m_key == key`.
 * 3. Otherwise allocates `new CEntry()` (`0x14` bytes), assigns `key.m_nId`, inserts the pointer into `g_arrEntries` at `nIdx`, and returns `nIdx`.
 * 
 * Compiler Codegen Notes:
 * `CExoArrayList(int nSize = 0)` contains `if (nSize > 0) m_pData = new T[nSize]`, which causes MSVC 7.1 `/EHsc` to retain the `new CEntry()` SEH frame (unwind action `operator delete`) and `eh_state = -1` store even after `nSize == 0` constant-folds away the allocation branch.
 */

class CAssertHandler {
public:
    void Report(int nLine, const char* sFile, int nFlag);
};

class CGlobalState {
public:
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pAssert;
};

extern CGlobalState* g_pGlobals;

class CKey {
public:
    int m_nId;
    CKey() { *this = g_InvalidKey; }
    CKey(const CKey& rOther) { if (this != &rOther) m_nId = rOther.m_nId; }
    CKey& operator=(const CKey& rOther) { if (this != &rOther) m_nId = rOther.m_nId; return *this; }
    int operator==(const CKey& rOther) const { return m_nId == rOther.m_nId; }
    static CKey g_InvalidKey;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pData;

    CExoArrayList(int nSize = 0) {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        if (nSize > 0) {
            m_nAlloc = nSize;
            m_pData = new T[nSize];
        }
    }

    T& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nNum) {
            g_pGlobals->m_pAssert->Report(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIdx];
    }

    void Insert(const T& item, int nIdx);
};

class CEntry {
public:
    CKey m_key;
    CExoArrayList<void*> m_arr;
    int m_n10;

    CEntry() : m_n10(0) {}
};

extern CExoArrayList<CEntry*> g_arrEntries;

class CEntryTable {
public:
    int BinarySearchEntries(CKey key, int nLow, int nHigh);
    int FindOrInsertEntry(CKey key);
    inline void InsertWithKey(CEntry* pEntry, int nId, int nIdx) {
        CEntry* pItem = pEntry;
        pEntry->m_key.m_nId = nId;
        g_arrEntries.Insert(pItem, nIdx);
    }
};

int CEntryTable::FindOrInsertEntry(CKey key) {
    int nIdx = BinarySearchEntries(key, 0, g_arrEntries.m_nNum - 1);
    if (nIdx < g_arrEntries.m_nNum) {
        if (g_arrEntries[nIdx]->m_key == key) {
            return nIdx;
        }
    }
    CEntry* pNew = new CEntry();
    InsertWithKey(pNew, key.m_nId, nIdx);
    return nIdx;
}
