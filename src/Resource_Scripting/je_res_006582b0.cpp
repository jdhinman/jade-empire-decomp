// Function: je_res_006582b0
// Address:  0x006582b0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:59:33.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006582b0
/*
 * Notes:
 * C2DA::GetCellString (Resource_Scripting.cpp, 48 bytes, __thiscall) returns a C-string pointer for the cell at (nRow, nCol) in a BioWare 2DA (2-Dimensional Array) table, supporting both packed binary 2DA (2DA V2.b) and unpacked text-mode 2DA representations. Called by typed 2DA entry accessors (GetINTEntry, GetFLOATEntry, GetCExoStringEntry at 0x00658410..0x006586a0).
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a C2DA instance:
 *   - +0x30 (m_nNumColumns): Number of columns per row.
 *   - +0x44 (m_pCells): Flat array of 12-byte C2DAStringCell/CExoString entries (used when m_bBinaryMode == 0).
 *   - +0x48 (m_bBinaryMode): Non-zero when backed by a packed binary 2DA string pool.
 *   - +0x58 (m_pCellOffsets): Flat array of uint16_t byte offsets into m_pStringData.
 *   - +0x5c (m_pStringData): Base pointer to the null-terminated binary 2DA string pool.
 * - nRow ([esp+0x4]), nCol ([esp+0x8]): Zero-based row and column indices (caller bounds-checked).
 * 
 * Behavior & Invariants:
 * Computes flat cell index nRow * m_nNumColumns + nCol. In binary mode, returns m_pStringData + m_pCellOffsets[nIndex]. In text mode, invokes CStr() (0x00653f10) on the 12-byte cell entry at m_pCells[nIndex].
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 computes the 12-byte stride with lea eax, [eax+eax*2]; lea ecx, [ecx+eax*4] and zero-extends the 16-bit offset via movzx eax, WORD PTR [edx+eax*2] with tail-duplicated ret 0x8.
 */

#include "je_common.h"

struct C2DAStringCell {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    const char* CStr();
};

class C2DA {
public:
    uint8_t m_pad00[0x30];
    int32_t m_nNumColumns;
    uint8_t m_pad34[0x10];
    C2DAStringCell* m_pCells;
    int32_t m_bBinaryMode;
    uint8_t m_pad4c[0x0c];
    uint16_t* m_pCellOffsets;
    const char* m_pStringData;

    const char* GetCellString(int32_t nRow, int32_t nCol);
};

const char* C2DA::GetCellString(int32_t nRow, int32_t nCol) {
    int32_t nIndex = nRow * m_nNumColumns + nCol;
    if (m_bBinaryMode) {
        return m_pStringData + m_pCellOffsets[nIndex];
    }
    return m_pCells[nIndex].CStr();
}
