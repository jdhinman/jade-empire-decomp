// Function: je_crt_006705c0
// Address:  0x006705c0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:06:14.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006705c0
/*
 * Notes:
 * ExoReadFile(void* pBuffer, DWORD nElementSize, DWORD nElementCount, CExoFileHandle* pFile) is a 49-byte __cdecl Win32 I/O helper in Engine_Runtime_CRT.cpp providing an fread-compatible call signature over KERNEL32!ReadFile.
 * 
 * Parameters & Layout:
 * - pBuffer ([esp+0x4] on entry): destination memory buffer receiving file data.
 * - nElementSize ([esp+0x8] on entry): size in bytes of each element to read.
 * - nElementCount ([esp+0xc] on entry): number of elements to read.
 * - pFile ([esp+0x10] on entry): pointer to a file wrapper struct (CExoFileHandle) storing the Win32 HANDLE m_hFile at offset +0x0.
 * 
 * Algorithm & Edge Cases:
 * Initializes a local DWORD dwBytesRead to 0, computes total byte count as nElementSize * nElementCount, and invokes synchronous ReadFile(pFile->m_hFile, pBuffer, nElementSize * nElementCount, &dwBytesRead, NULL). Returns dwBytesRead (total bytes read, unlike ANSI fread which returns elements read; callers expecting element counts must pass nElementSize == 1 or divide). ReadFile's BOOL return value is ignored, relying on dwBytesRead remaining 0 on failure.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), the 4-byte local dwBytesRead is allocated with push ecx / pop ecx, its zero-initialization is scheduled right before the indirect __imp__ReadFile@20 call (mov DWORD PTR [esp+0x14], 0), and its value is loaded into EAX afterward.
 */

#include <windows.h>

struct CExoFileHandle {
    HANDLE m_hFile;
};

DWORD ExoReadFile(void* pBuffer, DWORD nElementSize, DWORD nElementCount, CExoFileHandle* pFile) {
    DWORD dwBytesRead = 0;
    ReadFile(pFile->m_hFile, pBuffer, nElementSize * nElementCount, &dwBytesRead, NULL);
    return dwBytesRead;
}
