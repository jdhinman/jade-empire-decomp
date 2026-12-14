// Function: je_game_00669360
// Address:  0x00669360 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:13:55.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669360
/*
 * Notes:
 * Subsystem: Game Area / Trigger Table Lookup (`CAreaEntryTable::FindEntryByName`).
 * 
 * Role:
 * Performs a case-insensitive binary search over a sorted contiguous table of 60-byte (`0x3c`) area/trigger entries keyed by a `CExoString` name field at offset `+0x28`, returning a pointer to the matching entry or `NULL` if the table is unloaded, the query string is empty, or no match exists.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EBP`, `CAreaEntryTable*`):
 *   - `+0x260`: `int m_bLoaded` — table-ready flag; returns `0` immediately when unset.
 *   - `+0x2b0`: `CAreaTriggerEntry* m_pEntries` — base pointer to sorted array of 60-byte entries.
 *   - `+0x2b4`: `int m_nCount` — number of entries in `m_pEntries`.
 * - `const CExoString& rName` (`[esp+0x8]`): query key; `+0x00` is `char* m_sString`.
 * - `CAreaTriggerEntry` (size `0x3c` = 60 bytes):
 *   - `+0x28`: `CExoString m_sName` — entry sort key compared via `CExoString::CStr()`.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against `!m_bLoaded`, `rName.m_sString == 0`, or `rName.m_sString[0] == 0`, returning `0` via an early inline epilogue before saving `ebx/esi/edi`.
 * 2. Runs a half-open binary search with `nLow = 0` (`ebx`) and `nHigh = m_nCount` (`edi`) while `nHigh > nLow`:
 *    - Computes `nMid = (nHigh + nLow) >> 1` (`lea esi, [edi+ebx]; sar esi, 1`).
 *    - Calls `CompareStringNoCase(m_pEntries[nMid].m_sName.CStr(), rName.CStr())`.
 *    - Returns `&m_pEntries[nMid]` on `0`, advances `nLow = nMid + 1` on `< 0`, or narrows `nHigh = nMid` on `> 0`.
 * 3. Returns `0` if the search interval becomes empty. No state is mutated.
 * 
 * Edge Cases & Codegen:
 * - Handles `m_nCount <= 0` safely without dereferencing `m_pEntries`.
 * - Splitting the three early-return guards preserves MSVC 7.1's inline `xor eax, eax; pop ebp; ret 4` before the callee-save pushes, and `nHigh > nLow` emits `cmp edi, ebx; jg`.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr() const;
};

extern "C" int __cdecl CompareStringNoCase(const char* szA, const char* szB);

struct CAreaTriggerEntry {
    unsigned char m_pad00[0x28];
    CExoString m_sName;
    unsigned char m_pad30[0x0c];
};

class CAreaEntryTable {
public:
    unsigned char m_pad00[0x260];
    int m_bLoaded;
    unsigned char m_pad264[0x4c];
    CAreaTriggerEntry* m_pEntries;
    int m_nCount;

    CAreaTriggerEntry* FindEntryByName(const CExoString& rName);
};

CAreaTriggerEntry* CAreaEntryTable::FindEntryByName(const CExoString& rName) {
    if (!this->m_bLoaded) {
        return 0;
    }
    if (rName.m_sString == 0) {
        return 0;
    }
    if (rName.m_sString[0] == 0) {
        return 0;
    }

    int nLow = 0;
    int nHigh = this->m_nCount;
    while (nHigh > nLow) {
        int nMid = (nHigh + nLow) >> 1;
        int nCmp = CompareStringNoCase(this->m_pEntries[nMid].m_sName.CStr(), rName.CStr());
        if (nCmp == 0) {
            return &this->m_pEntries[nMid];
        }
        if (nCmp < 0) {
            nLow = nMid + 1;
        } else {
            nHigh = nMid;
        }
    }

    return 0;
}
