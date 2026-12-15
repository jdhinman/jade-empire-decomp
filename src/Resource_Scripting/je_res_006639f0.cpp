// Function: je_res_006639f0
// Address:  0x006639f0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:05:19.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006639f0
/*
 * Notes:
 * Retrieves the first column string of a 0-based data row from a 1-based table of `CExoArrayList<CExoString>` rows (`CExoScriptTable::GetRowEntry`, VA `0x006639f0`, 77 bytes, `Resource_Scripting.cpp`).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CExoScriptTable*` in `ECX`, 2 stack arguments `int nRow` and `CExoStringEx* pOutString`, `ret 0x8`).
 * - `this+0x4970`: `CExoArrayList<CExoArrayList<CExoString>> m_aRows` (`m_pElement` at `+0x4970`, `m_nNum` at `+0x4974`, `m_nArraySize` at `+0x4978`). Each row element is a 12-byte (`0xc`) `CExoArrayList<CExoString>`.
 * - `CExoStringEx::operator=(const char*)` (`0x6537b0`): copies a C-string into `*pOutString`.
 * 
 * Algorithm & Side Effects:
 * 1. Converts 0-based `nRow` to 1-based table index via `nRow++` (skipping row 0).
 * 2. Validates `nRow >= 1 && nRow < m_aRows.m_nNum`.
 * 3. Indexes `pRow = &m_aRows.m_pElement[nRow]` (stride 12 via `lea eax, [eax+eax*2]; lea eax, [ecx+eax*4]`) and checks `pRow->m_nNum > 0`.
 * 4. Checks that the first cell's string buffer `pRow->m_pElement[0].m_sString` is non-null; if so, assigns `*pOutString = pRow->m_pElement[0].m_sString` via `0x6537b0` and returns.
 * 5. On any bounds failure, empty row, or null string pointer, assigns `*pOutString = ""` (`0x6e1635`) via `0x6537b0` and returns.
 * 
 * Codegen Notes:
 * - Writing `nRow++` before `if (nRow >= 1 && nRow < m_aRows.m_nNum)` reproduces MSVC 7.1's `add eax, 0x1; cmp eax, 0x1; jl` sequence verbatim, and returning directly from the valid branch emits the two separate `call 0x6537b0; ret 0x8` exits without saving any callee-saved registers.
 */

#include "je_common.h"

class CExoStringEx {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringEx& operator=(const char* szText);
};

struct CExoStringArray {
    CExoStringEx* m_pElement;
    int m_nNum;
    int m_nArraySize;
};

struct CExoStringTable {
    CExoStringArray* m_pElement;
    int m_nNum;
    int m_nArraySize;
};

class CExoScriptTable {
public:
    unsigned char m_pad00[0x4970];
    CExoStringTable m_aRows;

    void GetRowEntry(int nRow, CExoStringEx* pOutString);
};

void CExoScriptTable::GetRowEntry(int nRow, CExoStringEx* pOutString) {
    nRow++;
    if (nRow >= 1 && nRow < m_aRows.m_nNum) {
        CExoStringArray* pRow = &m_aRows.m_pElement[nRow];
        if (pRow->m_nNum > 0 && pRow->m_pElement[0].m_sString) {
            *pOutString = pRow->m_pElement[0].m_sString;
            return;
        }
    }
    *pOutString = "";
}
