// Function: je_render_006278d0
// Address:  0x006278d0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:56:49.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006278d0
/*
 * Notes:
 * Relocates three embedded offset-based array pointers inside a binary model chunk header during Jade Empire's model deserialization pass (CModelLoader::RelocateModelChunkPointers in Aurora_Renderer_D3D9.cpp), then delegates to CModelLoader::RelocateModelSubData (0x00628490).
 * 
 * Parameters & Key Struct Layout (__thiscall, this in ECX, ret 0xC):
 * - pChunk (CModelChunk*, [esp+0x04]): deserialized model chunk containing three (offset, count) pairs:
 *   - +0x40 m_nOffset40 / +0x44 m_nCount44
 *   - +0x4C m_nOffset4C / +0x50 m_nCount50
 *   - +0x54 m_nOffset54 / +0x58 m_nCount58
 * - nBaseOffset (unsigned int, [esp+0x08]): base address added to each non-empty relative offset to convert it to an in-memory pointer.
 * - nDataBase (unsigned int, [esp+0x0C]): secondary base address forwarded to RelocateModelSubData.
 * 
 * Algorithm & Edge Cases:
 * For each of the three (offset, count) pairs, if count != 0 it adds nBaseOffset to the offset in place; otherwise it clears the offset to 0 to avoid dangling base pointers on empty arrays. Finally calls this->RelocateModelSubData(pChunk, nBaseOffset, nDataBase).
 * 
 * Compiler Notes:
 * Although RelocateModelChunkPointers never dereferences this directly, its callee RelocateModelSubData (0x00628490) is a __thiscall method reading ECX. Preserving ECX across the function forces MSVC 7.1 (/O2) to allocate ESI for zero (push esi; xor esi, esi), prevents __stdcall tail-call optimization into jmp, and tail-duplicates the RelocateModelSubData call into both branches of the third if/else.
 */

struct CModelChunk {
    unsigned char m_pad00[0x40];
    unsigned int m_nOffset40; // +0x40
    unsigned int m_nCount44;  // +0x44
    unsigned int m_nField48;  // +0x48
    unsigned int m_nOffset4C; // +0x4C
    unsigned int m_nCount50;  // +0x50
    unsigned int m_nOffset54; // +0x54
    unsigned int m_nCount58;  // +0x58
};

class CModelLoader {
public:
    void RelocateModelSubData(CModelChunk* pChunk, unsigned int nBaseOffset, unsigned int nDataBase);
    void RelocateModelChunkPointers(CModelChunk* pChunk, unsigned int nBaseOffset, unsigned int nDataBase);
};

void CModelLoader::RelocateModelChunkPointers(CModelChunk* pChunk, unsigned int nBaseOffset, unsigned int nDataBase)
{
    if (pChunk->m_nCount44 != 0)
    {
        pChunk->m_nOffset40 += nBaseOffset;
    }
    else
    {
        pChunk->m_nOffset40 = 0;
    }

    if (pChunk->m_nCount50 != 0)
    {
        pChunk->m_nOffset4C += nBaseOffset;
    }
    else
    {
        pChunk->m_nOffset4C = 0;
    }

    if (pChunk->m_nCount58 != 0)
    {
        pChunk->m_nOffset54 += nBaseOffset;
    }
    else
    {
        pChunk->m_nOffset54 = 0;
    }

    RelocateModelSubData(pChunk, nBaseOffset, nDataBase);
}
