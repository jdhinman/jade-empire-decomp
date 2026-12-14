// Function: je_crt_006705a0
// Address:  0x006705a0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:46.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006705a0
/*
 * Notes:
 * Subsystem & Role:
 * Ogg Vorbis ov_callbacks tell callback TellOggStreamOffset in the audio streaming subsystem. Queries the current Win32 file pointer position via KERNEL32.dll!SetFilePointer(hFile, 0, NULL, FILE_CURRENT) and subtracts the stream's base offset (+0x04) to return the relative byte offset within an embedded audio archive.
 * 
 * Parameters & Key Offsets:
 * - pStream ([esp+0x08] after save): COggFileStream* containing:
 *   - +0x00: HANDLE m_hFile (open Win32 file handle).
 *   - +0x04: uint32_t m_nStartOffset (byte offset where the Ogg substream begins).
 * 
 * Algorithm & Side Effects:
 * 1. Loads pStream into ESI and calls SetFilePointer(pStream->m_hFile, 0, NULL, FILE_CURRENT) (FILE_CURRENT = 1).
 * 2. Subtracts pStream->m_nStartOffset (+0x04) from the returned position in EAX and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 11-instruction __cdecl Win32 callback with ESI holding pStream across the __stdcall SetFilePointer import call.
 */

#include <windows.h>

struct COggFileStream {
    HANDLE m_hFile;
    uint32_t m_nStartOffset;
};

uint32_t __cdecl TellOggStreamOffset(COggFileStream* pStream) {
    return SetFilePointer(pStream->m_hFile, 0, 0, FILE_CURRENT) - pStream->m_nStartOffset;
}
