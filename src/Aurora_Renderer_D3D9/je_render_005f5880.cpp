// Function: je_render_005f5880
// Address:  0x005f5880 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:59:04.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5880
/*
 * Notes:
 * Conditional render-pass wrapper (CAuroraMeshNode::RenderTransparentPass) in the BioWare Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9). Temporarily switches the global render pass mode to 3 while rendering a node whose float weight/alpha at +0x7c is non-zero.
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 0 stack arguments, void return):
 * - 0x7c: float m_fAlpha - visibility/alpha weight; when equal to 0.0f, the render pass is skipped completely.
 * Globals & Callees:
 * - 0x006e1848: float constant 0.0f in .rdata.
 * - 0x0075d3c8: g_nRenderPassMode (int32_t, default 2) - global renderer pass mode selector.
 * - 0x005cbb20: CAuroraMeshNode::RenderGeometry() (__thiscall on this, reusing ECX untouched).
 * 
 * Algorithm & Side Effects:
 * Loads 0.0f and m_fAlpha onto the x87 FPU stack and compares them via fucompp + fnstsw ax + test ah, 0x44 + jnp. If equal (m_fAlpha == 0.0f), returns immediately with zero stack frame overhead. Otherwise saves g_nRenderPassMode into callee-saved ESI, sets g_nRenderPassMode = 3, invokes RenderGeometry() on this, and restores g_nRenderPassMode from ESI before returning.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, push esi / pop esi are shrink-wrapped inside the taken branch (after jnp), keeping the early-out fast path completely register-free, and ECX passes straight through to RenderGeometry() without reloading.
 */

extern int g_nRenderPassMode;

class CAuroraMeshNode {
public:
    uint8_t m_pad00[0x7c];
    float   m_fAlpha; // 0x7c

    void RenderGeometry();
    void RenderTransparentPass();
};

void CAuroraMeshNode::RenderTransparentPass() {
    if (m_fAlpha != 0.0f) {
        int nPrevMode = g_nRenderPassMode;
        g_nRenderPassMode = 3;
        RenderGeometry();
        g_nRenderPassMode = nPrevMode;
    }
}
