// Function: je_res_00658370
// Address:  0x00658370 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:27:31.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658370
/*
 * Notes:
 * C2DA::GetCExoStringEntry (VA 0x00658370, 68 B, Resource_Scripting.cpp) looks up a string cell in an Aurora 2DA table by numeric row index and column name, falling back to the table's default string value when either the row or column is out of bounds.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 12 bytes via `ret 0xc`): `C2DA*` two-dimensional array table instance.
 * - `nRow` (`[esp+0x8]` after `push esi`): signed 0-based row index.
 * - `sColumn` (`[esp+0x8]` at entry): `const CExoString&` column header name passed to `GetColumnIndex`.
 * - `pOutValue` (`[esp+0x10]` after `push esi`): `CExoString*` destination receiving the cell value (or default string on failure).
 * - `this+0x20` (`m_sDefaultValue`): `CExoString` default/empty value assigned on out-of-range lookup.
 * - `this+0x2c` (`m_nNumRows`): signed 32-bit row count of the loaded 2DA table.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `nColumn = GetColumnIndex(sColumn)` (VA `0x658040`, returns `-1` if column name is not found).
 * 2. Validates `nRow >= 0 && nRow < m_nNumRows && nColumn != -1`. If valid, delegates to `GetCExoStringEntry(nRow, nColumn, pOutValue)` (VA `0x658240`) and returns its status code.
 * 3. Otherwise assigns `*pOutValue = m_sDefaultValue` via `CExoString::operator=` (VA `0x653700`) and returns `0` (failure). Widely called across game, AI, and CRT subsystems (`0x40a160`, `0x42ba90`, `0x441050`, etc.).
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` saves `this` in `esi`, checks all three bounds predicates sequentially against the fallback block, emits an inline `pop esi; ret 0xc` for the success path, and adjusts `esi` in place with `add esi, 0x20` to push `&m_sDefaultValue` on the failure path.
 */

#include "je_common.h"

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CAuroraString& operator=(const CAuroraString& other);
};

class C2DA {
public:
    unsigned char m_pad00[0x20];
    CAuroraString m_sDefaultValue; // 0x20
    unsigned char m_pad28[0x4];
    int m_nNumRows;                // 0x2c

    int GetColumnIndex(const CAuroraString& sColumn);
    int GetCExoStringEntry(int nRow, int nColumn, CAuroraString* pOutValue);
    int GetCExoStringEntry(int nRow, const CAuroraString& sColumn, CAuroraString* pOutValue);
};

int C2DA::GetCExoStringEntry(int nRow, const CAuroraString& sColumn, CAuroraString* pOutValue) {
    int nColumn = GetColumnIndex(sColumn);
    if (nRow >= 0 && nRow < m_nNumRows && nColumn != -1) {
        return GetCExoStringEntry(nRow, nColumn, pOutValue);
    }
    *pOutValue = m_sDefaultValue;
    return 0;
}
