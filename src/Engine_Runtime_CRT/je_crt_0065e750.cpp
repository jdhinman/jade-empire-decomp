// Function: je_crt_0065e750
// Address:  0x0065e750 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:22:32.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e750
/*
 * Notes:
 * Subsystem: In-memory text buffer line reader (Engine_Runtime_CRT / text resource parser).
 * Role: ReadLineFromBuffer(const char** ppLinePtr, char* pOutBuf, int nMaxLen) extracts a single CR/LF-terminated line from a memory buffer up to nMaxLen - 1 characters, null-terminates pOutBuf, skips trailing CR/LF characters, and advances *ppLinePtr past the line break.
 * Parameters and struct layout:
 * - ppLinePtr ([esp+0x04]): pointer to the caller's read pointer into the source text buffer; updated on non-empty lines.
 * - pOutBuf ([esp+0x08]): destination line buffer sized at least nMaxLen bytes.
 * - nMaxLen (ecx, internal static register ABI): maximum destination buffer size including the NUL terminator (callers pass 0x200 = 512).
 * Algorithm and edge cases:
 * Computes nLimit = nMaxLen - 1 and copies bytes from *ppLinePtr into pOutBuf while nLen < nLimit and the current byte is none of '\0', '\r' (0x0D), or '\n' (0x0A). Writes '\0' at pOutBuf[nLen]. If zero characters were copied, returns 0 without advancing *ppLinePtr. Otherwise advances past all consecutive '\r' and '\n' bytes, stores the updated pointer back into *ppLinePtr, and returns 1.
 * Modding hooks and codegen details:
 * Used by the text/2DA/INI line parsers in the same translation unit. Because ReadLineFromBuffer is a file-local static helper, MSVC 7.1 (/O2) assigns nMaxLen to ecx while passing ppLinePtr and pOutBuf on the stack with caller-cleaned plain ret.
 */

#include "je_common.h"

static __declspec(noinline) int ReadLineFromBuffer(const char** ppLinePtr, char* pOutBuf, int nMaxLen) {
    const char* pCur = *ppLinePtr;
    int nLen = 0;
    while (nLen < nMaxLen - 1 && pCur[nLen] != '\0' && pCur[nLen] != '\r' && pCur[nLen] != '\n') {
        pOutBuf[nLen] = pCur[nLen];
        ++nLen;
    }
    pOutBuf[nLen] = '\0';
    if (nLen != 0) {
        pCur += nLen;
        while (*pCur == '\r' || *pCur == '\n') {
            ++pCur;
        }
        *ppLinePtr = pCur;
        return 1;
    }
    return 0;
}

int __cdecl ParseBufferLine(const char** ppLinePtr, char* pOutBuf) {
    return ReadLineFromBuffer(ppLinePtr, pOutBuf, 512);
}
