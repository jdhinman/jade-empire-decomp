// Function: je_render_00648080
// Address:  0x00648080 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:00:46.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648080
/*
 * Notes:
 * Subsystem: Direct3D 9 Renderer / String Buffer Wrapper (Aurora_Renderer_D3D9.cpp).
 * Role: CD3D9RenderString::Assign replaces the owned heap-allocated NUL-terminated character buffer with a copy of nLength bytes from pszSource, safely freeing the previous buffer afterward (allowing self-assignment or overlapping source substrings).
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x8):
 * - this (ECX -> ESI): CD3D9RenderString
 *   +0x00: m_nHeader (uint32_t)
 *   +0x04: m_pszBuffer (char*) — heap-allocated NUL-terminated string buffer (NULL when empty).
 * - pszSource (const char*): source character buffer to copy from.
 * - nLength (uint32_t -> EDI): number of characters to copy; allocates nLength + 1 bytes.
 * 
 * Algorithm & Codegen:
 * Saves the existing m_pszBuffer (+0x04) in EBX before allocating a fresh buffer via operator new[](nLength + 1) (0x006B423F). Assigns the new pointer to m_pszBuffer, writes the trailing NUL byte at m_pszBuffer[nLength], and calls CRT strncpy (0x006B2DB0) to copy nLength characters from pszSource. Because the byte store through EAX can alias ESI under MSVC 7.1 (/O2), m_pszBuffer is reloaded from [ESI+0x4] before strncpy, and stack cleanup for operator new[] + strncpy is merged into a single add esp, 0x10. Finally deletes pOldBuffer (0x006B423A) if non-NULL.
 */

#include "je_common.h"
#include <string.h>

class CD3D9RenderString {
public:
    uint32_t m_nHeader;
    char* m_pszBuffer;

    void Assign(const char* pszSource, uint32_t nLength);
};

void CD3D9RenderString::Assign(const char* pszSource, uint32_t nLength) {
    char* pOldBuffer = m_pszBuffer;
    m_pszBuffer = new char[nLength + 1];
    m_pszBuffer[nLength] = '\0';
    strncpy(m_pszBuffer, pszSource, nLength);
    if (pOldBuffer != 0) {
        delete[] pOldBuffer;
    }
}
