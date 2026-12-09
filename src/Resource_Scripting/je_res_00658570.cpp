// Function: je_res_00658570
// Address:  0x00658570 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:42:18.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658570
/*
 * Notes:
 * Reads and parses an integer entry from a BioWare 2DA (Two-Dimensional Array) table (`C2DA::GetINTEntry`) given a row key and column key, supporting both binary (`2DA V2.b`) and text-loaded 2DA representations.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `C2DA`.
 *   - `+0x20`: `CExoString m_sDefaultValue` (fallback value parsed via `CExoString::AsInt()` at 0x00653ed0 when row or column is not found).
 *   - `+0x30`: `int m_nNumColumns` (column stride).
 *   - `+0x44`: `CExoString* m_pCells` (12-byte `CExoString` array used when `m_bBinaryFormat == 0`, read via `CExoString::CStr()` at 0x00653f10).
 *   - `+0x48`: `int m_bBinaryFormat` (non-zero for binary 2DA layout).
 *   - `+0x58`: `unsigned short* m_pBinaryOffsets` (16-bit string-table offsets indexed by `nRow * m_nNumColumns + nCol`).
 *   - `+0x5c`: `const char* m_pBinaryStringData` (packed NUL-terminated string blob for binary 2DA).
 * - `sRow`, `sColumn`: lookup keys passed to `GetRowIndex` (0x00657f90) and `GetColumnIndex` (0x00658040).
 * - `pValue`: output `int*` receiving the parsed integer (or default/zero on failure).
 * 
 * Algorithm and edge cases:
 * - Resolves `nRow` and `nCol`; if either equals `-1`, writes `m_sDefaultValue.AsInt()` to `*pValue` and returns `0`.
 * - Fetches the cell C-string from either `m_pBinaryStringData + m_pBinaryOffsets[idx]` or `m_pCells[idx].CStr()`.
 * - If the cell string is empty (`sEntry[0] == '\0'`), sets `*pValue = 0` and returns `0`.
 * - Parses with `sscanf(sEntry, "%i", pValue)` (0x006b29db, supporting decimal, hex `0x`, and octal); if `sscanf` does not return `1`, zeroes `*pValue`, and returns `1`.
 * 
 * Compiler codegen notes:
 * - Uses `lea ecx, [ecx+ecx*2]; lea ecx, [edx+ecx*4]` for 12-byte `CExoString` cell indexing and zero-extends the 16-bit binary offset via `movzx eax, WORD PTR [eax+edx*2]` with zero local stack frame.
 */

extern "C" int sscanf(const char* buffer, const char* format, ...);

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;

    int AsInt() const;
    const char* CStr() const;
};

class C2DA {
public:
    unsigned char m_pad00[0x20];
    CExoString m_sDefaultValue;
    unsigned char m_pad2c[0x4];
    int m_nNumColumns;
    unsigned char m_pad34[0x10];
    CExoString* m_pCells;
    int m_bBinaryFormat;
    unsigned char m_pad4c[0xc];
    unsigned short* m_pBinaryOffsets;
    const char* m_pBinaryStringData;

    int GetRowIndex(const CExoString& sRow);
    int GetColumnIndex(const CExoString& sColumn);
    int GetINTEntry(const CExoString& sRow, const CExoString& sColumn, int* pValue);
};

int C2DA::GetINTEntry(const CExoString& sRow, const CExoString& sColumn, int* pValue) {
    int nRow = GetRowIndex(sRow);
    int nCol = GetColumnIndex(sColumn);
    if (nRow == -1 || nCol == -1) {
        *pValue = m_sDefaultValue.AsInt();
        return 0;
    }

    const char* sEntry;
    if (m_bBinaryFormat) {
        sEntry = m_pBinaryStringData + m_pBinaryOffsets[nRow * m_nNumColumns + nCol];
    } else {
        sEntry = m_pCells[nRow * m_nNumColumns + nCol].CStr();
    }

    if (sEntry[0] == '\0') {
        *pValue = 0;
        return 0;
    }

    if (sscanf(sEntry, "%i", pValue) != 1) {
        *pValue = 0;
    }
    return 1;
}
