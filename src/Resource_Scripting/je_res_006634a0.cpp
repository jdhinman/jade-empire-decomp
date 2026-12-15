// Function: je_res_006634a0
// Address:  0x006634a0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:01:21.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006634a0
/*
 * Notes:
 * CExcelReader::ClearTables (Resource_Scripting.cpp / CExcelReader.cpp, VA 0x006634a0, 71 bytes) releases the dynamically allocated row and column index tables owned by a CExcelReader instance and resets its dimension counters.
 * 
 * Parameters and key fields (this in ECX):
 * - +0x4958 (uint32_t m_nNumColumns): number of parsed columns; reset to 0 before releasing the column buffer.
 * - +0x495c (uint32_t* m_pRowOffsets): heap-allocated row offset table; freed via operator delete[] and nulled if non-null.
 * - +0x4960 (uint32_t* m_pColumnOffsets): heap-allocated column offset table; freed via operator delete[] and nulled if non-null.
 * - +0x4968 (uint32_t m_nNumRows): number of parsed rows; reset to 0 before releasing the row buffer.
 * 
 * Algorithm and side effects:
 * Clears m_nNumRows to zero, checks m_pRowOffsets for non-null and frees it with delete[] before setting it to NULL, then clears m_nNumColumns to zero and conditionally frees and nulls m_pColumnOffsets. Called during spreadsheet cleanup or reload (caller at 0x00664840).
 * 
 * Edge cases and codegen notes:
 * Safe to invoke repeatedly or on an uninitialized/already-cleared reader because both pointers are null-checked and zeroed after deallocation. Under MSVC 7.1 /O2, EDI is zeroed once (xor edi, edi) and reused for all four zero stores and both null comparisons, while ESI preserves the this pointer across both cdecl operator delete[] calls.
 */

#include "je_common.h"

class CExcelReader {
public:
    unsigned char m_pad0000[0x4958];
    uint32_t m_nNumColumns;
    uint32_t* m_pRowOffsets;
    uint32_t* m_pColumnOffsets;
    uint32_t m_nReserved4964;
    uint32_t m_nNumRows;

    void ClearTables();
};

void CExcelReader::ClearTables() {
    m_nNumRows = 0;
    if (m_pRowOffsets != 0) {
        delete[] m_pRowOffsets;
        m_pRowOffsets = 0;
    }
    m_nNumColumns = 0;
    if (m_pColumnOffsets != 0) {
        delete[] m_pColumnOffsets;
        m_pColumnOffsets = 0;
    }
}
