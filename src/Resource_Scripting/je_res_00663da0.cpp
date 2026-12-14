// Function: je_res_00663da0
// Address:  0x00663da0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:10:32.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663da0
/*
 * Notes:
 * Formats a tokenized source string into an internal growable scratch buffer owned by CTalkTableFormatter (Resource_Scripting.cpp) and returns the resulting NUL-terminated char*.
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (const char* pSrc), returning char* (ret 0x4).
 * - CCharArray m_aScratchBuffer at +0x48c8 (char* m_pData at +0x48c8, int m_nCount at +0x48cc).
 * 
 * Algorithm & Side Effects:
 * 1. Performs a dry-run call to FormatTokenizedString(NULL, &nLen, 0, pSrc) to measure the required formatted string length in nLen.
 * 2. Ensures m_aScratchBuffer has at least 32 bytes by calling SetSize(32) if m_nCount < 32.
 * 3. Doubles nCurSize in a do-while loop until nCurSize >= nLen + 1, then calls SetSize(nCurSize) if growth was needed.
 * 4. Calls FormatTokenizedString(m_aScratchBuffer.m_pData, NULL, 0, pSrc) to populate the buffer and returns m_aScratchBuffer.m_pData.
 * 
 * Compiler Codegen Notes:
 * - Because pSrc is cached in ebp immediately on entry and never referenced via its stack slot again, MSVC 7.1 overlays local int nLen onto the dead pSrc parameter stack slot ([esp+0x14]/[esp+0x1c]), requiring zero local stack allocation.
 * - Inline SetSize(nSize) keeps the target size in ebx/edi across Allocate() and updates m_nCount directly via [edi+4] / [ebx+4].
 */

#include "je_common.h"

struct CCharArray {
    char* m_pData;
    int m_nCount;

    void Allocate(int nSize);
    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

class CTalkTableFormatter {
public:
    unsigned char m_pad00[0x48c8];
    CCharArray m_aScratchBuffer;

    void FormatTokenizedString(char* pOutBuf, int* pOutLen, int nReserved, const char* pSrc);
    char* GetFormattedString(const char* pSrc);
};

char* CTalkTableFormatter::GetFormattedString(const char* pSrc) {
    int nLen;
    FormatTokenizedString(NULL, &nLen, 0, pSrc);
    if (m_aScratchBuffer.m_nCount < 32) {
        m_aScratchBuffer.SetSize(32);
    }
    int nRequired = nLen + 1;
    int nCurSize = m_aScratchBuffer.m_nCount;
    if (nCurSize < nRequired) {
        do {
            nCurSize *= 2;
        } while (nCurSize < nRequired);
        m_aScratchBuffer.SetSize(nCurSize);
    }
    FormatTokenizedString(m_aScratchBuffer.m_pData, NULL, 0, pSrc);
    return m_aScratchBuffer.m_pData;
}
