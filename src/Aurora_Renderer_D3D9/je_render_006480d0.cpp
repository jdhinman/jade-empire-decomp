// Function: je_render_006480d0
// Address:  0x006480d0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:37:31.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006480d0
/*
 * Notes:
 * CAurString::AppendChars reallocates a null-terminated character buffer on an Aurora string wrapper to append a raw byte/character slice of explicit length.
 * 
 * Parameters: const char* szData (source characters to append), int nLength (number of bytes to append).
 * 
 * Key fields: CAurString::m_pBuffer (+0x04, heap-allocated null-terminated string managed by ExoMalloc/ExoFree).
 * 
 * Algorithm: Saves the existing pointer pOld = m_pBuffer and computes its length nOldLen via inline strlen(pOld). Allocates a new buffer of nOldLen + nLength + 1 bytes with ExoMalloc, stores it in m_pBuffer, and writes the terminating null byte at m_pBuffer[nOldLen + nLength]. Copies the original nOldLen bytes from pOld into m_pBuffer, appends nLength bytes from szData at m_pBuffer + nOldLen via CopyMemBytes, and frees pOld with ExoFree if non-null.
 * 
 * Compiler codegen details: Under /O2 /Oi, MSVC 7.1 expands strlen inline as a tight byte-scanning loop with lea edx,[eax+1] and shrinks the push/pop of ebx and esi around the allocation/copy region while keeping ebp (pOld) live for the post-copy null check and free.
 */

#include <string.h>

extern "C" void* ExoMalloc(unsigned int nSize);
extern "C" void ExoFree(void* pMem);
extern "C" void* CopyMemBytes(void* pDst, const void* pSrc, unsigned int nCount);

class CAurString {
public:
    int m_nPad0;
    char* m_pBuffer;

    void AppendChars(const char* szData, int nLength);
};

void CAurString::AppendChars(const char* szData, int nLength) {
    char* pOld = m_pBuffer;
    int nOldLen = (int)strlen(pOld);
    m_pBuffer = (char*)ExoMalloc(nOldLen + nLength + 1);
    m_pBuffer[nOldLen + nLength] = 0;
    CopyMemBytes(m_pBuffer, pOld, nOldLen);
    CopyMemBytes(m_pBuffer + nOldLen, szData, nLength);
    if (pOld != 0) {
        ExoFree(pOld);
    }
}
