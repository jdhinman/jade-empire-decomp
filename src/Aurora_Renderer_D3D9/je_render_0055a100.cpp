// Function: je_render_0055a100
// Address:  0x0055a100 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:30:46.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a100
/*
 * Notes:
 * CRenderPanelController::SetElementTexture (Aurora_Renderer_D3D9.cpp) constructs a temporary 16-byte Aurora resource reference (CExoResRef) from a texture name string and assigns it to the embedded texture slot of a managed UI/render panel element.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CRenderPanelController instance holding m_pElement (CGuiPanelElement*) at byte offset +0x60.
 * - szTextureName (const char*, stack arg [esp+0x4]): null-terminated texture resource name passed to the CExoResRef constructor.
 * - CGuiPanelElement::m_textureSlot (+0x58): embedded CGuiTextureSlot subobject exposing SetTextureResRef(const CExoResRef& resRef, int bForceReload).
 * 
 * Algorithm and edge cases:
 * - Allocates a 16-byte CExoResRef on the stack and initializes it via CExoResRef::CExoResRef(szTextureName).
 * - Dereferences m_pElement (+0x60), computes the address of m_textureSlot (+0x58), and calls SetTextureResRef(resRef, 0) (bForceReload = 0, so identical ResRefs are skipped unless forced).
 * - Assumes m_pElement is non-NULL; no null guard is present.
 * 
 * Codegen notes:
 * - Compiled under MSVC 7.1 (/O2 /Oy /GS), with a 0x10-byte local stack frame and no /GS security cookie (CExoResRef has no local char-array buffer triggering /GS 1.0). Preserves this in ESI across both __thiscall invocations and releases the 0x10-byte frame before "ret 4", matching all 16 instructions exactly.
 */

#include "je_common.h"

struct CExoResRef {
    uint32_t m_nWords[4];
    CExoResRef(const char* szName);
};

class CGuiTextureSlot {
public:
    void SetTextureResRef(const CExoResRef& resRef, int bForceReload);
};

class CGuiPanelElement {
public:
    unsigned char m_pad0[0x58];
    CGuiTextureSlot m_textureSlot;
};

class CRenderPanelController {
public:
    unsigned char m_pad0[0x60];
    CGuiPanelElement* m_pElement;

    void SetElementTexture(const char* szTextureName);
};

void CRenderPanelController::SetElementTexture(const char* szTextureName) {
    CExoResRef resRef(szTextureName);
    m_pElement->m_textureSlot.SetTextureResRef(resRef, 0);
}
