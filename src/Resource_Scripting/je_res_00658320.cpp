// Function: je_res_00658320
// Address:  0x00658320 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:05:25.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658320
/*
 * Notes:
 * C2DA::GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, CExoString* psValue) is the label-keyed string lookup method of the BioWare Aurora Engine 2D array (2DA) resource loader in Resource_Scripting.cpp.
 * 
 * Parameters & Layout:
 * - this (ECX): C2DA instance. Offset +0x20 holds CExoString m_sDefaultValue (12-byte string object with buffer pointer, buffer capacity, and string length).
 * - sRowLabel ([esp+0x4]): const CExoString& identifying the target row by label.
 * - sColumnLabel ([esp+0x8]): const CExoString& identifying the target column by label.
 * - psValue ([esp+0xc]): CExoString* output parameter receiving either the cell string or m_sDefaultValue.
 * 
 * Algorithm & Side Effects:
 * 1. Calls GetRowIndex(sRowLabel) and stores the returned row index in a local variable (updating the C2DA last-row cache on miss).
 * 2. Calls GetColumnIndex(sColumnLabel) unconditionally before testing the row index, so the last-column cache is updated even if the row lookup returned -1.
 * 3. If both indices are not -1, delegates directly to the indexed overload GetCExoStringEntry(nRow, nColumn, psValue) and returns its boolean result (1 if the retrieved string has non-zero length, 0 otherwise).
 * 4. If either index is -1, copies this->m_sDefaultValue into *psValue via CExoString::operator= and returns 0.
 * 
 * Edge Cases & Codegen:
 * psValue must be a valid non-null CExoString pointer on both paths. Under MSVC 7.1 /O2 /Oy, this __thiscall method cleans 12 bytes of stack arguments (ret 0xc), keeps this in esi and nRow in edi while leaving nColumn in eax across the two -1 checks, and emits an early return epilogue on the valid-index branch followed by the fallback m_sDefaultValue assignment block.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString& operator=(const CExoString& sOther);
};

class C2DA {
public:
    unsigned char m_pad00[0x20];
    CExoString m_sDefaultValue;

    int GetRowIndex(const CExoString& sRowLabel);
    int GetColumnIndex(const CExoString& sColumnLabel);
    int GetCExoStringEntry(int nRow, int nColumn, CExoString* psValue);
    int GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, CExoString* psValue);
};

int C2DA::GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, CExoString* psValue)
{
    int nRow = GetRowIndex(sRowLabel);
    int nColumn = GetColumnIndex(sColumnLabel);
    if (nRow != -1 && nColumn != -1) {
        return GetCExoStringEntry(nRow, nColumn, psValue);
    }
    *psValue = m_sDefaultValue;
    return 0;
}
