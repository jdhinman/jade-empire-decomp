// Function: je_render_005ab080
// Address:  0x005ab080 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:38:04.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab080
/*
 * Notes:
 * SetChildrenRenderAlpha is a __cdecl scene-graph helper in Aurora_Renderer_D3D9.cpp (69 bytes, VA 0x005ab080) that updates the opacity/alpha scalar on every child render mesh attached to a CAuroraSceneNode.
 * 
 * Parameters and struct layout:
 * - pNode ([esp+0x4]): pointer to a CAuroraSceneNode containing a CExoArrayList-style child array with CAuroraSceneNode** m_pChildren at +0x5c and int32_t m_nNumChildren at +0x60.
 * - bVisible ([esp+0x8]): boolean visibility flag converted to float fAlpha = bVisible ? 1.0f : 0.0f (IEEE-754 0x3f800000 or 0x00000000).
 * 
 * Execution flow:
 * - Evaluates `bVisible ? 1.0f : 0.0f` before saving callee-saved registers.
 * - Loops i from 0 while i < pNode->m_nNumChildren; if m_nNumChildren <= 0, exits immediately.
 * - For each child node pNode->m_pChildren[i], invokes virtual slot 22 (vtable offset +0x58, GetRenderMesh) to obtain a CAuroraRenderMesh*.
 * - If non-null, writes fAlpha to offset +0x24 (m_fAlpha) using a 32-bit integer move.
 * 
 * MSVC 7.1 (/O2 /G7) codegen: Using the ternary expression `bVisible ? 1.0f : 0.0f` lets bVisible's live range end before fAlpha is defined, so MSVC coalesces fAlpha directly into the dead argument stack slot [esp+0x8] (`cmp BYTE PTR [esp+0x8], 0; mov DWORD PTR [esp+0x8], 0x3f800000; jne ...; mov DWORD PTR [esp+0x8], 0`), eliminating any local stack frame allocation.
 */

#include "je_common.h"

struct CAuroraRenderMesh {
    uint8_t m_pad00[0x24];
    float m_fAlpha;
};

class CAuroraSceneNode {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual CAuroraRenderMesh* GetRenderMesh();

    uint8_t m_pad04[0x58];
    CAuroraSceneNode** m_pChildren;
    int32_t m_nNumChildren;
};

void __cdecl SetChildrenRenderAlpha(CAuroraSceneNode* pNode, bool bVisible) {
    float fAlpha = bVisible ? 1.0f : 0.0f;

    for (int32_t i = 0; i < pNode->m_nNumChildren; ++i) {
        CAuroraRenderMesh* pMesh = pNode->m_pChildren[i]->GetRenderMesh();
        if (pMesh) {
            pMesh->m_fAlpha = fAlpha;
        }
    }
}
