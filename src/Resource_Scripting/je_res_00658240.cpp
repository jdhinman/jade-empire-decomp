// Function: je_res_00658240
// Address:  0x00658240 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:01:14.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658240
/*
 * Notes:
 * C2DA::GetCExoStringEntry (Resource_Scripting.cpp, 0x00658240, 98 bytes) retrieves a string cell from a loaded 2DA table (supporting both packed binary 2DA offset tables and unpacked CExoString arrays) and reports whether the cell is non-empty.
 * 
 * Parameters (thiscall, ret 0xC):
 * - nRow (int): Zero-based row index.
 * - nColumn (int): Zero-based column index.
 * - pOutValue (CExoString*): Output string populated with the cell text.
 * 
 * Key struct layout (C2DA):
 * - m_nNumColumns (+0x30): Column stride used to compute linear index nRow * m_nNumColumns + nColumn.
 * - m_pArrayData (+0x44): Array of 12-byte CExoString entries used when m_bLoadedBinary == 0.
 * - m_bLoadedBinary (+0x48): Non-zero when the 2DA uses compact uint16_t string offsets.
 * - m_pOffsetTable (+0x58): Array of uint16_t offsets into m_pStringData.
 * - m_pStringData (+0x5C): Contiguous null-terminated string pool.
 * 
 * Algorithm and side effects:
 * Computes nIndex = nRow * m_nNumColumns + nColumn. In binary mode, assigns *pOutValue = m_pStringData + m_pOffsetTable[nIndex] via CExoString::operator=(const char*) (0x6537b0); in unpacked mode, assigns *pOutValue = m_pArrayData[nIndex] via CExoString::operator=(const CExoString&) (0x653700). Returns (pOutValue->GetLength() > 0) (1 if non-empty, 0 otherwise).
 * 
 * Compiler codegen notes:
 * Returning pOutValue->GetLength() > 0 inside both branches reproduces the duplicated call 0x6540a0 / xor edx, edx / test eax, eax / setg dl / ret 0xc epilogue without tail merging.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* szText);
    int GetLength();
};

class C2DA {
public:
    uint32_t m_pad00[0x30 / 4];
    int m_nNumColumns;          // +0x30
    uint32_t m_pad34[4];
    CExoString* m_pArrayData;   // +0x44
    int m_bLoadedBinary;        // +0x48
    uint32_t m_pad4C[3];
    uint16_t* m_pOffsetTable;   // +0x58
    char* m_pStringData;        // +0x5C

    int GetCExoStringEntry(int nRow, int nColumn, CExoString* pOutValue);
};

int C2DA::GetCExoStringEntry(int nRow, int nColumn, CExoString* pOutValue)
{
    int nIndex = nRow * m_nNumColumns + nColumn;
    if (m_bLoadedBinary != 0) {
        *pOutValue = m_pStringData + m_pOffsetTable[nIndex];
    } else {
        *pOutValue = m_pArrayData[nIndex];
    }
    return pOutValue->GetLength() > 0;
}
