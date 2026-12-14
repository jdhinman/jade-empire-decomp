// Function: je_render_005fb250
// Address:  0x005fb250 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:00:26.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb250
/*
 * Notes:
 * CAurMeshPartInstance::ShouldRender (0x005FB250, Aurora_Renderer_D3D9.cpp) is a read-only __thiscall visibility predicate on an Aurora mesh part instance that determines whether the part should be submitted for rendering.
 * 
 * Layout & Parameters:
 * - ECX: CAurMeshPartInstance* this (0 stack arguments, plain ret).
 * - CAurMeshPartInstance: +0x04 m_pPart (CAurMeshPart*), +0x6C m_fAlpha (float).
 * - CAurMeshPart: +0x74 flag byte (bit 4 tested by CAurMeshPart::IsRenderable at 0x0059DEA0), +0xEC m_nFaceCount (uint16_t).
 * - Return: bool in AL (true if visible and non-empty, false otherwise).
 * 
 * Behavior & Edge Cases:
 * 1. Caches m_pPart into a local pointer and checks whether m_fAlpha <= 0.001f (effectively transparent); returns false if so.
 * 2. Calls m_pPart->IsRenderable() (0x0059DEA0); returns false if the renderable bit is cleared.
 * 3. Returns true iff m_pPart->m_nFaceCount != 0.
 * - Assumes m_pPart is non-null whenever m_fAlpha > 0.001f. Pure query with no side effects.
 * 
 * Codegen Notes:
 * - Under MSVC 7.1 /O2, the if/else-if/else chain places the early 'xor al, al; pop esi; ret' inline right after 'fcomp 0.001f; fnstsw ax; test ah, 0x41; jp', and casting the final comparison to (bool) emits 'cmp word ptr [esi+0xEC], 0; pop esi; setne al; ret' without zeroing EAX.
 */

class CAurMeshPart {
public:
    uint8_t m_pad000[0xEC];
    uint16_t m_nFaceCount;

    bool IsRenderable();
};

class CAurMeshPartInstance {
public:
    uint8_t m_pad000[0x04];
    CAurMeshPart* m_pPart;
    uint8_t m_pad008[0x64];
    float m_fAlpha;

    bool ShouldRender();
};

bool CAurMeshPartInstance::ShouldRender() {
    CAurMeshPart* pPart = m_pPart;
    if (m_fAlpha <= 0.001f) {
        return false;
    } else if (!pPart->IsRenderable()) {
        return false;
    } else {
        return (bool)(pPart->m_nFaceCount != 0);
    }
}
