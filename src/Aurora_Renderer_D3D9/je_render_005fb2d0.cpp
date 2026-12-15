// Function: je_render_005fb2d0
// Address:  0x005fb2d0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:32:53.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb2d0
/*
 * Notes:
 * Function Role & Subsystem:
 * Visibility/eligibility predicate in Aurora_Renderer_D3D9.cpp (CAuroraRenderNode::ShouldRenderEffect) that determines whether a render node should participate in an effect rendering pass based on a global toggle, node alpha threshold, mesh validity, and primitive count.
 * 
 * Parameters & Data Structures:
 * - this (CAuroraRenderNode*, ecx):
 *   - +0x04: CAuroraRenderMesh* m_pMesh (associated mesh object, with unsigned short m_nPrimitiveCount at +0xEC).
 *   - +0x6C: float m_fAlpha (node opacity / effect intensity).
 * - Global g_bEffectPassEnabled (int at 0x70D7C8): Master enable flag for this rendering pass.
 * 
 * Algorithm & Side Effects:
 * Read-only predicate returning 1 if and only if g_bEffectPassEnabled is non-zero, !(m_fAlpha <= 0.001f), m_pMesh->IsRenderable() (0x59DEA0) returns true, and m_pMesh->m_nPrimitiveCount is non-zero; otherwise returns 0.
 * 
 * Edge Cases & Codegen Notes:
 * Short-circuits before dereferencing m_pMesh when g_bEffectPassEnabled is 0. Compiled as __thiscall with /Oy; caching m_pMesh in a local inside the outer `if` allocates it to esi (interleaved after `fld DWORD PTR [ecx+0x6c]`), and expressing the threshold as `!(m_fAlpha <= 0.001f)` emits the exact `fcomp 0.001f; fnstsw ax; test ah, 0x41; jnp` sequence.
 */

extern int g_bEffectPassEnabled;

class CAuroraRenderMesh {
public:
    unsigned char m_pad000[0xEC];
    unsigned short m_nPrimitiveCount;

    bool IsRenderable();
};

class CAuroraRenderNode {
public:
    unsigned char m_pad000[0x4];
    CAuroraRenderMesh* m_pMesh;
    unsigned char m_pad008[0x64];
    float m_fAlpha;

    int ShouldRenderEffect();
};

int CAuroraRenderNode::ShouldRenderEffect() {
    if (g_bEffectPassEnabled) {
        CAuroraRenderMesh* pMesh = m_pMesh;
        if (!(m_fAlpha <= 0.001f) && pMesh->IsRenderable() && pMesh->m_nPrimitiveCount != 0) {
            return 1;
        }
    }
    return 0;
}
