// Function: je_res_006583c0
// Address:  0x006583c0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:27:50.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006583c0
/*
 * Notes:
 * Role and subsystem:
 * String-column lookup overload `C2DA::GetCExoStringEntry` (Resource_Scripting.cpp) for BioWare's 2D Array (.2da) table reader. Resolves a column label to its numeric index and retrieves the corresponding `CExoString` cell entry for a given row.
 * 
 * Struct layout and offsets (`C2DA`):
 * - +0x20 (8 bytes): `CExoString m_sDefaultValue` — fallback default string assigned to `*pOutValue` when the column or row lookup fails.
 * - +0x30 (4 bytes): `int m_nNumRows` — total row count in the loaded 2DA table.
 * 
 * Parameters and return value (`__thiscall`, `ret 0xC`):
 * - `sColumnLabel` (esp+0x04, `const CExoString&`): Column header name to search via `GetColumnIndex` (0x00657f90).
 * - `nRowIndex` (esp+0x08, `int`): Zero-based row index, validated against `0 <= nRowIndex < m_nNumRows`.
 * - `pOutValue` (esp+0x0C, `CExoString*`): Output string pointer receiving either the table cell or `m_sDefaultValue`.
 * - Returns non-zero from the indexed overload `GetCExoStringEntry(int, int, CExoString*)` (0x00658240) on valid lookup, or 0 on invalid column (`-1`) or out-of-range row.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) preserves `this` in `esi`, checks `nColumnIndex != -1`, `nRowIndex >= 0`, and `nRowIndex < m_nNumRows` with three consecutive branches targeting the fallback block, and invokes `CExoString::operator=` (0x00653700) on `pOutValue` with `esi + 0x20` (`&m_sDefaultValue`) before returning 0 via `xor eax, eax; pop esi; ret 0xc`.
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString& operator=(const CExoString& sOther);
};

class C2DA
{
public:
    unsigned char m_pad00[0x20];
    CExoString m_sDefaultValue;
    unsigned char m_pad28[0x08];
    int m_nNumRows;

    int GetColumnIndex(const CExoString& sColumnLabel);
    int GetCExoStringEntry(int nColumnIndex, int nRowIndex, CExoString* pOutValue);
    int GetCExoStringEntry(const CExoString& sColumnLabel, int nRowIndex, CExoString* pOutValue);
};

int C2DA::GetCExoStringEntry(const CExoString& sColumnLabel, int nRowIndex, CExoString* pOutValue)
{
    int nColumnIndex = GetColumnIndex(sColumnLabel);
    if (nColumnIndex != -1 && nRowIndex >= 0 && nRowIndex < m_nNumRows)
    {
        return GetCExoStringEntry(nColumnIndex, nRowIndex, pOutValue);
    }
    *pOutValue = m_sDefaultValue;
    return 0;
}
