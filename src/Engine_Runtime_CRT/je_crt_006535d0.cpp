// Function: je_crt_006535d0
// Address:  0x006535d0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:43.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006535d0
/*
 * Notes:
 * CExoString::CExoString (VA 0x006535d0, Engine_Runtime_CRT.cpp) is the length-bounded __thiscall (2 stack args, ret 0x8) constructor of BioWare's CExoString class, copying up to nLength characters from pSource into a newly allocated null-terminated buffer while enforcing a global 19.66 MB (0x12c0000) string memory budget.
 * 
 * Struct Layout (CExoString):
 * - +0x00: char* m_sString (heap buffer or NULL).
 * - +0x04: int m_nBufferLength (allocated size including null terminator, or 0).
 * - +0x08: int m_nAllocTag (memory tracking tag, -1 unless g_bUseStringAllocTag == 1).
 * 
 * Parameters & Return Value:
 * - pSource (esp+0x4): const char* source buffer.
 * - nLength (esp+0x8): int number of characters to copy.
 * - Returns this in eax.
 * 
 * Algorithm & Side Effects:
 * 1. Acquires m_nAllocTag via AcquireStringAllocTag(): if g_bUseStringAllocTag (0x007ee6bc) == 1, clears it to 0 and returns g_nStringAllocTag (0x00769d5c); otherwise returns -1.
 * 2. If pSource != NULL, nLength > 0, and (0x12c0000 - g_nTotalStringMemory) >= nLength + 1 (0x007ee6b4), allocates nLength + 1 bytes via new char[] (VA 0x006b27aa), copies nLength bytes via strncpy (VA 0x006b2db0), and writes m_sString[nLength] = '\0'.
 * 3. Otherwise initializes m_sString = NULL and m_nBufferLength = 0.
 * 
 * Codegen Notes:
 * Using inline AcquireStringAllocTag() merges the m_nAllocTag store into a single mov [esi+0x8], eax after the branch, matching all 45 instructions (stack_delta=0) under MSVC 7.1 (/O2).
 */

#include <string.h>

extern int g_bUseStringAllocTag;
extern int g_nStringAllocTag;
extern int g_nTotalStringMemory;

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* pSource, int nLength);
};

static inline int AcquireStringAllocTag() {
    if (g_bUseStringAllocTag == 1) {
        g_bUseStringAllocTag = 0;
        return g_nStringAllocTag;
    }
    return -1;
}

CExoString::CExoString(const char* pSource, int nLength) {
    m_nAllocTag = AcquireStringAllocTag();

    if (pSource != 0 && nLength > 0 && (0x12c0000 - g_nTotalStringMemory) >= nLength + 1) {
        m_nBufferLength = nLength + 1;
        m_sString = new char[nLength + 1];
        strncpy(m_sString, pSource, nLength);
        m_sString[nLength] = '\0';
    } else {
        m_sString = 0;
        m_nBufferLength = 0;
    }
}
