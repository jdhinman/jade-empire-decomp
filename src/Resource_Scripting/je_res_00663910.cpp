// Function: je_res_00663910
// Address:  0x00663910 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:54.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663910
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (VA 0x00663910, 141 bytes, ret 0xc) that reads a string cell from a 2D table (such as a BioWare 2DA scripting resource) into an output CExoString-compatible string object. Struct layout: at this+0x4970 sits a pointer to a contiguous array of 12-byte row descriptors (CExoArrayList<const char*>: m_pElements at +0x00, m_nCount at +0x04, m_nCapacity at +0x08), and this+0x4974 stores the total row count. ABI and codegen rationale: the method takes 0-based signed 32-bit row and column indices plus an output string pointer; both indices are incremented by 1 to skip row 0 / column 0 headers, then bounds-checked against [1, m_nRowCount) and [1, m_pRows[row].m_nCount) using signed comparisons (jl/jge). Multiplying row by 12 via lea eax,[eax+eax*2] and scaling by 4 accesses each row descriptor. MSVC .NET 2003 (/O2 /Oi /Oy) shrink-wraps the callee-saved pushes (ebx, esi, edi) into the non-null cell branch so all five failure paths jump directly to the shared tail that assigns an empty string (je_crt_006537b0) and returns 0. When the cell pointer is non-null, it copies the string via je_crt_006537b0, retrieves the C-string buffer via je_crt_00653f10, and compares it against the 4-character BioWare empty-cell sentinel "****" using the inline 5-byte repz cmpsb strcmp intrinsic; if equal, it clears the output string to "" while still returning 1. Edge cases: negative indices, out-of-range row/col, INT_MAX overflow on +1, or a null cell entry all reset outValue to "" and return 0.
 */

#include "je_common.h"
#include <string.h>

struct ScriptString {
    char* m_sString;
    uint32_t m_nBufferLength;
    void Set(const char* text);
    const char* CStr();
};

struct StringRow {
    const char** m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;
};

struct Table2DA {
    uint8_t m_pad00[0x4970];
    StringRow* m_pRows;
    int32_t m_nRowCount;
    int32_t m_nRowCapacity;

    int32_t sub_00663910(int32_t row, int32_t col, ScriptString* outValue);
};

int32_t Table2DA::sub_00663910(int32_t row, int32_t col, ScriptString* outValue) {
    row++;
    col++;
    if (row >= 1 && row < m_nRowCount && col >= 1 && col < m_pRows[row].m_nCount) {
        const char* cell = m_pRows[row].m_pElements[col];
        if (cell != 0) {
            outValue->Set(cell);
            if (strcmp(outValue->CStr(), "****") == 0) {
                outValue->Set("");
            }
            return 1;
        }
    }
    outValue->Set("");
    return 0;
}
