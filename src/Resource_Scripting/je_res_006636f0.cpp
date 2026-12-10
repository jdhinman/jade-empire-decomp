// Function: je_res_006636f0
// Address:  0x006636f0 (397 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:28:48.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006636f0
/*
 * Notes:
 * Subsystem: Resource & Scripting / Embedded Excel BIFF8 Workbook Reader (Resource_Scripting.cpp).
 * Role: CExcelWorkbookReader::DecodeBiffString(char* pOutBuf, int* pOutLen, int* pOutConsumed, const unsigned char* pSrc) parses a BIFF8 Excel string record (supporting 1-byte or 2-byte length headers, compressed 8-bit vs uncompressed 16-bit character runs, CONTINUE-record encoding transitions, and trailing rich-text formatting runs) and decodes it into an ASCII output buffer.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CExcelWorkbookReader*; offset +0x48d4 stores char m_szSingleCharBuf[4], used as a 1-character NUL-terminated scratch buffer by inline ConvertCodePageChar().
 * - pOutBuf (char*): optional destination string buffer (may be NULL to measure decoded length only).
 * - pOutLen (int*): optional output receiving the decoded ASCII character count (excluding NUL).
 * - pOutConsumed (int*): optional output receiving total source bytes consumed (header + character payload + trailing 4-byte rich-text run entries).
 * - pSrc (const unsigned char*): raw BIFF8 string record bytes.
 * 
 * Algorithm & Side Effects:
 * 1. Detects 2-byte vs 1-byte character count header by inspecting pSrc[2] < 16 && !(pSrc[2] & 2); extracts nCharCount and nFlags, setting nCharSize = (nFlags & 1) ? 2 : 1.
 * 2. Checks (nFlags & 0x12) == 0x08 (preserving the original bitmask idiom in the binary) to optionally parse a 16-bit rich-text run count multiplied by 4 bytes and adjust the header offset from +2 to +4.
 * 3. Iterates nCharCount characters from pSrc + nHeaderBytes, reading 1 or 2 bytes per step. Handles inline encoding-switch sentinel bytes (0 or 1, with second byte != 4 in 2-byte mode) by updating nCharSize and decrementing the loop counter; skips remaining 2-byte characters and converts 1-byte characters via m_szSingleCharBuf + inline strlen/copy into pOutBuf.
 * 4. Writes *pOutConsumed, *pOutLen, and NUL-terminates pOutBuf when non-NULL.
 * 
 * Modding & Codegen Notes:
 * - Relevant when modding or tooling around embedded Excel-based string/2DA tables loaded through BioWare's workbook parser; note the original (nFlags & 0x12) == 0x08 check never triggers rich-text run skipping for standard BIFF8 flag 0x08.
 * - Compiler codegen: using signed int nFlags, a 2-byte stack array unsigned char aChar[2] (causing aChar[1] to alias [esp+0x31]), and a merged if-condition for the 1-byte/2-byte encoding switch reproduces all 137 instructions with zero stack delta.
 */

#include <string.h>

class CExcelWorkbookReader {
public:
    unsigned char m_pad00[0x48d4];
    char m_szSingleCharBuf[4];

    const char* ConvertCodePageChar(unsigned char c) {
        m_szSingleCharBuf[0] = (char)c;
        m_szSingleCharBuf[1] = 0;
        return m_szSingleCharBuf;
    }

    void DecodeBiffString(char* pOutBuf, int* pOutLen, int* pOutConsumed, const unsigned char* pSrc);
};

void CExcelWorkbookReader::DecodeBiffString(char* pOutBuf, int* pOutLen, int* pOutConsumed, const unsigned char* pSrc) {
    int nOutLen = 0;
    int nCharCount;
    int nFlags = pSrc[2];
    int nLenExtra;

    if (nFlags < 16 && !(nFlags & 2)) {
        nCharCount = pSrc[0] | (pSrc[1] << 8);
        nLenExtra = 1;
    } else {
        nCharCount = pSrc[0];
        nFlags = pSrc[1];
        nLenExtra = 0;
    }

    int nCharSize = ((nFlags & 1) ? 2 : 1);
    int nRichBytes;
    int nHeaderBytes;
    if ((nFlags & 0x12) != 0x08) {
        nRichBytes = 0;
        nHeaderBytes = nLenExtra + 2;
    } else {
        nRichBytes = (pSrc[nLenExtra + 2] | (pSrc[nLenExtra + 3] << 8)) * 4;
        nHeaderBytes = nLenExtra + 4;
    }

    const unsigned char* pCur = pSrc + nHeaderBytes;
    int nOutPos = 0;
    for (int i = 0; i < nCharCount; ++i) {
        unsigned char aChar[2];
        aChar[0] = pCur[0];
        if (nCharSize == 2) {
            aChar[1] = pCur[1];
        }
        pCur += nCharSize;

        if ((nCharSize == 1 && (aChar[0] == 0 || aChar[0] == 1)) ||
            (nCharSize == 2 && (aChar[0] == 0 || aChar[0] == 1) && aChar[1] != 4)) {
            nCharSize = ((aChar[0] & 1) ? 2 : 1);
            --i;
            continue;
        }
        if (nCharSize == 2) {
            continue;
        }

        const char* pConverted = ConvertCodePageChar(aChar[0]);
        if (pConverted != 0) {
            int nLen = (int)strlen(pConverted);
            nOutLen += nLen;
            if (pOutBuf != 0) {
                for (int j = 0; j < nLen; ++j) {
                    pOutBuf[nOutPos++] = pConverted[j];
                }
            }
        }
    }

    if (pOutConsumed != 0) {
        *pOutConsumed = (int)(pCur - pSrc) + nRichBytes;
    }
    if (pOutLen != 0) {
        *pOutLen = nOutLen;
    }
    if (pOutBuf != 0) {
        pOutBuf[nOutPos] = 0;
    }
}
