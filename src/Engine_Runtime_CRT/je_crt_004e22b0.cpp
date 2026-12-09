// Function: je_crt_004e22b0
// Address:  0x004e22b0 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:14:24.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e22b0
/*
 * Notes:
 * CInventoryList::AddOrStackEntry inserts an inventory entry into an internal CExoArrayList<SInventoryEntry>, stacking its byte count onto an existing entry if a matching 16-bit item ID is already present.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 1 stack arg `ret 0x4`): `CInventoryList*` with a 4-byte header/vtable at `+0x0` followed by `CExoArrayList<SInventoryEntry> m_aEntries` (`m_nCount` at `+0x4`, `m_nCapacity` at `+0x8`, `m_pElements` at `+0xC`).
 * - `pEntry` (`[esp+0x4]`): pointer to an 8-byte `SInventoryEntry` containing `unsigned short m_nItemId` at `+0x0` and `unsigned char m_nCount` at `+0x3`.
 * 
 * Algorithm and Side Effects:
 * 1. Iterates `i` from `0` to `m_aEntries.m_nCount - 1`, indexing through the bounds-checked `CExoArrayList::operator[]` (which asserts via `g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` on out-of-range indices).
 * 2. If `m_aEntries[i].m_nItemId == pEntry->m_nItemId`, reads both `nExisting = m_aEntries[i].m_nCount` and `nIncoming = pEntry->m_nCount`, stores their 8-bit sum back into `m_aEntries[i].m_nCount`, and returns immediately.
 * 3. If no matching item ID is found, appends the entry via `AddRawEntry(pEntry)`.
 * 
 * Edge Cases and Compiler Details:
 * - Binding `nExisting` and `nIncoming` into separate byte locals before the final bounds-checked store causes MSVC 7.1 to load both bytes before the third bounds check, spilling `dl` into the dead stack parameter slot `[esp+0x10]` and overwriting `ebx` with `bl`, then computing `add bl, BYTE PTR [esp+0x10]` before writing back.
 */

struct CDebugService {
    void Assert(int nLine, const char* szFile, int nExtra);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SInventoryEntry {
    unsigned short m_nItemId;
    unsigned char m_nFlags;
    unsigned char m_nCount;
    unsigned int m_nReserved;
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CInventoryList {
public:
    unsigned char m_pad00[0x4];
    CExoArrayList<SInventoryEntry> m_aEntries;

    void AddRawEntry(SInventoryEntry* pEntry);
    void AddOrStackEntry(SInventoryEntry* pEntry);
};

void CInventoryList::AddOrStackEntry(SInventoryEntry* pEntry) {
    for (int i = 0; i < m_aEntries.m_nCount; i++) {
        if (m_aEntries[i].m_nItemId == pEntry->m_nItemId) {
            unsigned char nExisting = m_aEntries[i].m_nCount;
            unsigned char nIncoming = pEntry->m_nCount;
            m_aEntries[i].m_nCount = nExisting + nIncoming;
            return;
        }
    }
    AddRawEntry(pEntry);
}
