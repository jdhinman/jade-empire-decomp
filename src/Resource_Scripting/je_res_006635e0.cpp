// Function: je_res_006635e0
// Address:  0x006635e0 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:51:54.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006635e0
/*
 * Notes:
 * CBiffSpreadsheetReader::DecodeRKNumber (VA 0x006635e0, 182 bytes, Resource_Scripting.cpp) decodes a 4-byte Microsoft Excel BIFF RK numeric cell record from an embedded workbook stream into a formatted ASCII string, immediately preceding the sibling IEEE-754 double formatter CBiffSpreadsheetReader::FormatNumberRecord (0x006636a0) and called by the BIFF worksheet parser (0x00664180).
 * 
 * Calling Convention & Registers: Standard x86 __thiscall (this in ECX, two 32-bit stack parameters cleaned via ret 0x8): nOffset ([esp+0x10] after local frame) is the byte offset of the 4-byte RK value within m_aRecordData, and nReserved is an unused second parameter retained to match the uniform cell-decoder signature shared with FormatNumberRecord. Returns char* (EAX) pointing to this->m_szNumberText. Allocates a 0xC-byte local frame (8-byte union buffer plus 4-byte /GS security cookie) and preserves ESI.
 * 
 * Struct Layout & Offsets:
 * - CBiffSpreadsheetReader: m_padA (+0x00..+0x277), unsigned char m_aRecordData[0x465e] (+0x278..+0x48d5, raw BIFF record payload), and char m_szNumberText[64] (+0x48d6, formatted ASCII numeric string buffer).
 * - Callees: je_crt_006b2f2b (sprintf with "%.10g") and je_crt_006b2a40 (__security_check_cookie).
 * 
 * Algorithm, Edge Cases & Quirks:
 * 1. Inspects bit 1 (0x02) of pRec[0] (m_aRecordData[nOffset]) to distinguish 30-bit integer RK records from truncated IEEE-754 double RK records.
 * 2. Integer path (nFlags & 0x02): note a notable original-binary quirk/bug where the 30-bit unsigned integer is assembled from fixed m_aRecordData[0..3] (offsets +0x278..+0x27b) rather than pRec[0..3], shifting the upper three bytes left by 6 and ORing in m_aRecordData[0] >> 2, then converting the unsigned 32-bit value to x87 double via fild + conditional unsigned wrap adjustment (fadd 2^32).
 * 3. Double path (!(nFlags & 0x02)): zero-fills an 8-byte union buffer, copies the 4 bytes from pRec into bytes [4..7], clears the two RK flag bits via u.bytes[4] &= 0xfc, and loads u.dVal onto ST(0).
 * 4. If bit 0 (0x01) of nFlags is set, multiplies dValue by 0.01 (fixed-point cent/hundredth scaling), formats into m_szNumberText with sprintf("%.10g"), and returns m_szNumberText.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Declaring the 8-byte union { unsigned char bytes[8]; double dVal; } u at function scope triggers the VC7.1 /GS stack cookie (array >= 5 bytes) and exact 0xC-byte frame. Initializing u.bytes[0..7] with an explicit 8-iteration byte loop and copying pRec[0..3] into u.bytes[4..7] with a 4-iteration loop causes MSVC 7.1 to keep the hoisted lea eax, [eax+ecx*1+0x278] before the je branch and emit mov eax, DWORD PTR [eax] in the double path rather than folding the indexed address mode into the mov, matching all 49/49 instructions at 100%.
 */

#include "je_common.h"
#include <stdio.h>
#include <string.h>

class CBiffSpreadsheetReader {
public:
    char* DecodeRKNumber(int nOffset, int nReserved);

    unsigned char m_padA[0x278];
    unsigned char m_aRecordData[0x465e];
    char m_szNumberText[64];
};

char* CBiffSpreadsheetReader::DecodeRKNumber(int nOffset, int nReserved) {
    
    union {
        unsigned char bytes[8];
        double dVal;
    } u;
    unsigned char* pRec = &m_aRecordData[nOffset];
    unsigned char nFlags = *pRec;
    double dValue;
    if (nFlags & 0x2) {
        unsigned int nHi = (((unsigned int)m_aRecordData[2] << 8) | m_aRecordData[1]) & 0xffffff;
        unsigned int nIntVal = (((nHi | ((unsigned int)m_aRecordData[3] << 16)) << 6) | (m_aRecordData[0] >> 2));
        dValue = (double)nIntVal;
    } else {
        for (int i = 0; i < 8; ++i) {
            u.bytes[i] = 0;
        }
        for (int j = 0; j < 4; ++j) {
            u.bytes[j + 4] = pRec[j];
        }
        u.bytes[4] &= 0xfc;
        dValue = u.dVal;
    }
    if (nFlags & 0x1) {
        dValue *= 0.01;
    }
    sprintf(m_szNumberText, "%.10g", dValue);
    return m_szNumberText;

}
