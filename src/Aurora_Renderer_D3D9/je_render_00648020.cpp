// Function: je_render_00648020
// Address:  0x00648020 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:30:53.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648020
/*
 * Notes:
 * Role and Subsystem:
 * CAurFont::CAurFont is the default __thiscall constructor for the Aurora/LTI Direct3D 9 font rendering object (Aurora_Renderer_D3D9.cpp, adjacent to LOCALIZEDFONTS:%s / HD0:fonts\%s loading and ..\commoninclude\Lti\Dx9_State.h rendering code near 0x00647937–0x006484D8, called from 0x0064A9F0). It installs the class vtable (0x0070EEDC) and zero-initializes all 0x24 bytes of member state.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): uninitialized CAurFont object buffer (size >= 0x24 bytes):
 *   - +0x00: vtable pointer (set to 0x0070EEDC)
 *   - +0x04: m_nFlags (uint32_t, zero-initialized in initializer list)
 *   - +0x08: m_pTexture (void*, zeroed in body)
 *   - +0x0C: m_pGlyphTable (void*, zeroed in body)
 *   - +0x10: m_nGlyphCount (uint16_t, zeroed as 16-bit store)
 *   - +0x12: m_nLineHeight (uint16_t, zeroed as 16-bit store)
 *   - +0x14: m_nTextureWidth (uint32_t, zeroed in body)
 *   - +0x18: m_nTextureHeight (uint32_t, zeroed in body)
 *   - +0x1C: m_pVertexBuffer (void*, zeroed in body)
 *   - +0x20: m_pFontData (void*, zero-initialized in initializer list)
 * 
 * Algorithm and Side Effects:
 * Installs the vtable pointer at +0x00, initializes m_nFlags (+0x04) and m_pFontData (+0x20) to zero, then clears the remaining resource pointers and glyph metrics (+0x08 through +0x1C) to zero and returns `this` in EAX.
 * 
 * Edge Cases and Compiler Codegen:
 * No allocations or external calls occur; construction cannot fail. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), `this` is moved to EAX so ECX can be zeroed once (`xor ecx, ecx`) and reused across all nine 32-bit and 16-bit (`cx`) stores without spilling or a stack frame.
 */

#include "je_common.h"

class CAurFont {
public:
    virtual ~CAurFont();

    uint32_t m_nFlags;
    void* m_pTexture;
    void* m_pGlyphTable;
    uint16_t m_nGlyphCount;
    uint16_t m_nLineHeight;
    uint32_t m_nTextureWidth;
    uint32_t m_nTextureHeight;
    void* m_pVertexBuffer;
    void* m_pFontData;

    CAurFont();
};

CAurFont::CAurFont()
    : m_nFlags(0)
    , m_pFontData(0)
{
    m_pTexture = 0;
    m_pGlyphTable = 0;
    m_nGlyphCount = 0;
    m_nLineHeight = 0;
    m_nTextureWidth = 0;
    m_nTextureHeight = 0;
    m_pVertexBuffer = 0;
}
