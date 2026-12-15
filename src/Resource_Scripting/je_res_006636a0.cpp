// Function: je_res_006636a0
// Address:  0x006636a0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:51:41.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006636a0
/*
 * Notes:
 * BIFF Excel spreadsheet numeric-cell formatter (`CBiffSpreadsheetReader::FormatNumberRecord`) in `Resource_Scripting.cpp`, adjacent to the BIFF RK-number decoder, used to format an IEEE-754 64-bit floating-point cell value into a printable string.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CBiffSpreadsheetReader*`, holding the raw record byte buffer `m_aRecordBuffer` at `+0x278` (size `0x465e`) and the output string buffer `m_szValueBuffer` at `+0x48d6`.
 * - `nOffset` (`[esp+4]`): byte offset into `m_aRecordBuffer` pointing to the 8-byte little-endian `double`.
 * - `nReserved` (`[esp+8]`): unused second parameter retained for uniform record-decoder signature (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * Copies 8 bytes from `&m_aRecordBuffer[nOffset]` into a local `union { unsigned char bytes[8]; double dVal; }` via an 8-iteration byte loop, formats `u.dVal` into `m_szValueBuffer` using `sprintf(m_szValueBuffer, "%.10g", u.dVal)`, and returns `m_szValueBuffer`.
 * 
 * Compiler Codegen:
 * Because the local union contains an 8-byte `unsigned char` array (>= 5 bytes), MSVC 7.1 `/GS` inserts a 4-byte security cookie (`push ecx`) and `__security_check_cookie` epilogue. The optimizer folds the 8-byte loop directly into `fld QWORD PTR [eax+ecx*1+0x278]` while eliminating the union's stack storage and leaving the dead `lea eax, [eax+ecx*1+0x278]` for `pSrc`.
 */

#include "je_common.h"
#include <stdio.h>

class CBiffSpreadsheetReader {
public:
    unsigned char m_pad00[0x278];
    unsigned char m_aRecordBuffer[0x465e];
    char m_szValueBuffer[64];

    char* FormatNumberRecord(int nOffset, int nReserved);
};

char* CBiffSpreadsheetReader::FormatNumberRecord(int nOffset, int nReserved) {
    union {
        unsigned char bytes[8];
        double dVal;
    } u;
    unsigned char* pSrc = &m_aRecordBuffer[nOffset];
    for (int i = 0; i < 8; ++i) {
        u.bytes[i] = pSrc[i];
    }
    sprintf(m_szValueBuffer, "%.10g", u.dVal);
    return m_szValueBuffer;
}
