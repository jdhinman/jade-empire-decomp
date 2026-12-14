// Function: je_render_005d5000
// Address:  0x005d5000 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:05:27.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5000
/*
 * Notes:
 * Subsystem & Role:
 * SafeCopyString() is a bounded, guaranteed-null-terminated string copy utility in Aurora_Renderer_D3D9.cpp. It wraps CRT strncpy (0x006b2db0) to ensure destination fixed-size character buffers (such as shader, texture, or material names) are always null-terminated even when the source string length meets or exceeds the buffer capacity.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: __cdecl (caller cleans 12 bytes of stack arguments, plain ret, void return).
 * - Parameters:
 *   - pDst ([esp+0x4] on entry): char* destination buffer.
 *   - pSrc ([esp+0x8] on entry): const char* source string.
 *   - nMaxLen ([esp+0xc] on entry): int maximum byte capacity of pDst (including the trailing null terminator).
 * 
 * Algorithm & Side Effects:
 * If nMaxLen <= 0, returns immediately without touching pDst or pSrc. Otherwise calls strncpy(pDst, pSrc, nMaxLen) and explicitly writes '\0' to pDst[nMaxLen - 1]. Assumes pDst and pSrc are valid pointers whenever nMaxLen > 0.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) preserves ESI on entry for nMaxLen, tests test esi, esi; jle to skip directly to pop esi; ret, and only pushes EDI inside the taken branch to hold pDst across the __cdecl strncpy call, cleaning the 3 arguments with add esp, 0xc and writing the terminator via mov byte ptr [edi+esi-1], 0.
 */

extern "C" char* __cdecl CopyStringBounded(char* pDst, const char* pSrc, int nCount);

void __cdecl SafeCopyString(char* pDst, const char* pSrc, int nMaxLen) {
    if (nMaxLen > 0) {
        CopyStringBounded(pDst, pSrc, nMaxLen);
        pDst[nMaxLen - 1] = '\0';
    }
}
