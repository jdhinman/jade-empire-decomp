// Function: je_crt_006704f0
// Address:  0x006704f0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:19.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006704f0
/*
 * Notes:
 * Purpose: sub_006704f0 (Engine_Runtime_CRT.cpp) is a __cdecl fread-style Win32 file stream read wrapper with signature (void* buffer, uint32_t size, uint32_t count, CRuntimeFileStream* file), returning the number of bytes actually read.
 * 
 * Struct Offsets (CRuntimeFileStream):
 * - +0x00: HANDLE hFile (Win32 file handle passed to KERNEL32.dll!ReadFile)
 * - +0x08: uint32_t m_nSize (logical byte limit / stream size)
 * - +0x10: uint32_t m_nOffset (current byte cursor, incremented by bytesRead after ReadFile)
 * 
 * ABI & Codegen Rationale:
 * - Calling convention is __cdecl (plain ret; prologue push ecx allocates 4 bytes for local DWORD bytesRead, not a __thiscall ECX parameter). The 4th argument file is loaded from [esp+0x18] into esi.
 * - Declaring and initializing DWORD bytesRead = 0 before uint32_t toRead = size * count is critical under /O2: when toRead is computed first, MSVC reuses the dead size argument slot ([esp+0xc]) for bytesRead instead of emitting push ecx / pop ecx. Placing bytesRead = 0 first prevents parameter-slot reuse while the instruction scheduler still emits mov DWORD PTR [esp+0x4], 0x0 right before the jb check.
 * - Unsigned comparisons on m_nOffset and m_nSize produce jb and lea edi, [edx+eax*1]; cmp edi, ecx; jbe.
 * 
 * Edge Cases:
 * - If m_nOffset >= m_nSize, returns 0 immediately without calling ReadFile.
 * - If m_nOffset + (size * count) > m_nSize, clamps the read length to m_nSize - m_nOffset (note 32-bit unsigned addition could wrap on huge size * count). If ReadFile fails, bytesRead remains 0 and m_nOffset is unchanged.
 */

#include "je_common.h"
#include <windows.h>

struct CRuntimeFileStream {
    HANDLE hFile;
    uint32_t unk04;
    uint32_t m_nSize;
    uint32_t unk0C;
    uint32_t m_nOffset;
};

uint32_t __cdecl sub_006704f0(void* buffer, uint32_t size, uint32_t count, CRuntimeFileStream* file) {
    DWORD bytesRead = 0;
    uint32_t toRead = size * count;
    if (file->m_nOffset >= file->m_nSize) {
        return 0;
    }
    if (file->m_nOffset + toRead > file->m_nSize) {
        toRead = file->m_nSize - file->m_nOffset;
    }
    ReadFile(file->hFile, buffer, toRead, &bytesRead, NULL);
    file->m_nOffset += bytesRead;
    return bytesRead;
}
