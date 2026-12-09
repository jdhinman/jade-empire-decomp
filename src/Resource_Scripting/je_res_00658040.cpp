// Function: je_res_00658040
// Address:  0x00658040 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:52:55.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658040
/*
 * Notes:
 * Resolves a column name to its zero-based column index in a BioWare 2DA table (`C2DA::GetColumnIndex`), using a single-entry MRU cache (`m_sLastColumn` / `m_nLastColumnIndex`) and handling both binary (`2DA V2.b`) and text-loaded column name tables.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `C2DA`.
 *   - `+0x30`: `int m_nNumColumns`.
 *   - `+0x40`: `CExoString* m_pColumnNames` (12-byte `CExoString` array used in text mode).
 *   - `+0x48`: `int m_bBinaryFormat`.
 *   - `+0x54`: `const char** m_pBinaryColumnNames` (C-string array used in binary mode).
 *   - `+0x70`: `CExoString m_sLastColumn` (cached last looked-up column name).
 *   - `+0x80`: `int m_nLastColumnIndex` (cached column index or `-1`).
 * - `sColumn`: `const CExoString&` column name to search for (case-insensitive).
 * 
 * Algorithm and side effects:
 * - Fast path: compares `m_sLastColumn.CStr()` against `sColumn.CStr()` with `_stricmp` (0x006b56cc); on match returns `m_nLastColumnIndex` immediately.
 * - Otherwise scans `i = 0..m_nNumColumns - 1` using `_stricmp(m_pBinaryColumnNames[i], sColumn.CStr()) == 0` when `m_bBinaryFormat` is non-zero, or `m_pColumnNames[i].CompareNoCase(sColumn)` (0x00654780) in text mode.
 * - Sets `i = -1` if no column matched (`i >= m_nNumColumns`), updates `m_sLastColumn = sColumn` (0x00653700) and `m_nLastColumnIndex = i`, and returns `i`.
 * 
 * Compiler codegen notes:
 * - Declaring `int i;` uninitialized before `if (m_bBinaryFormat)` and initializing `i = 0` inside each `for` loop assigns `this` to `edi` and `i` to `esi` while hoisting `xor esi, esi` above the branch and shrink-wrapping `push ebx` inside the text-mode loop.
 */

extern "C" int _stricmp(const char* a, const char* b);

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;

    const char* CStr() const;
    int CompareNoCase(const CExoString& sOther) const;
    CExoString& operator=(const CExoString& sOther);
};

class C2DA {
public:
    unsigned char m_pad00[0x30];
    int m_nNumColumns;
    unsigned char m_pad34[0xc];
    CExoString* m_pColumnNames;
    unsigned char m_pad44[0x4];
    int m_bBinaryFormat;
    unsigned char m_pad4c[0x8];
    const char** m_pBinaryColumnNames;
    unsigned char m_pad58[0x18];
    CExoString m_sLastColumn;
    unsigned char m_pad7c[0x4];
    int m_nLastColumnIndex;

    int GetColumnIndex(const CExoString& sColumn);
};

int C2DA::GetColumnIndex(const CExoString& sColumn) {
    if (_stricmp(m_sLastColumn.CStr(), sColumn.CStr()) == 0) {
        return m_nLastColumnIndex;
    }

    int i;
    if (m_bBinaryFormat) {
        for (i = 0; i < m_nNumColumns; ++i) {
            if (_stricmp(m_pBinaryColumnNames[i], sColumn.CStr()) == 0) {
                break;
            }
        }
    } else {
        for (i = 0; i < m_nNumColumns; ++i) {
            if (m_pColumnNames[i].CompareNoCase(sColumn)) {
                break;
            }
        }
    }

    if (i >= m_nNumColumns) {
        i = -1;
    }

    m_sLastColumn = sColumn;
    m_nLastColumnIndex = i;
    return i;
}
