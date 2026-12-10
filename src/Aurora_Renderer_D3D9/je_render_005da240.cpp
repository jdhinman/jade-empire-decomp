// Function: je_render_005da240
// Address:  0x005da240 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:53:21.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da240
/*
 * Notes:
 * InitializeRenderViewportState queries the current D3D viewport rectangle and resets global Aurora renderer viewport bounds and pass state before rendering. Parameters: none (__cdecl). It allocates a 16-byte SViewportRect on the stack and calls QueryActiveViewport(&cViewport). The four 32-bit viewport coordinates (left, top, width, height) are narrowed to 16-bit signed shorts and written into global g_cActiveScreenBounds (offsets 0x79df68..0x79df6e), followed by clearing the trailing 16-bit flag/padding field at 0x79df70 to zero. It then sign-extends the global 16-bit g_nActiveRenderPass index (0x79bf60) and writes 1.0f (0x3f800000) into g_aPassDepthScale[g_nActiveRenderPass] (base 0x79bf28). Finally, it invokes SetRenderPassMode(0) and ResetRenderPipelineState(). MSVC 7.1 /O2 defers stack cleanup for both QueryActiveViewport and SetRenderPassMode into a single add esp, 0x18 at function exit.
 */

struct SViewportRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SScreenBounds {
    short m_nLeft;
    short m_nTop;
    short m_nWidth;
    short m_nHeight;
    short m_nPadding;
};

extern SScreenBounds g_cActiveScreenBounds;
extern short g_nActiveRenderPass;
extern float g_aPassDepthScale[16];

void __cdecl QueryActiveViewport(SViewportRect* pOutViewport);
void __cdecl SetRenderPassMode(int nMode);
void __cdecl ResetRenderPipelineState();

void __cdecl InitializeRenderViewportState() {
    SViewportRect cViewport;
    QueryActiveViewport(&cViewport);
    g_cActiveScreenBounds.m_nLeft = (short)cViewport.m_nLeft;
    g_cActiveScreenBounds.m_nTop = (short)cViewport.m_nTop;
    g_cActiveScreenBounds.m_nWidth = (short)cViewport.m_nWidth;
    g_cActiveScreenBounds.m_nHeight = (short)cViewport.m_nHeight;
    g_cActiveScreenBounds.m_nPadding = 0;
    g_aPassDepthScale[g_nActiveRenderPass] = 1.0f;
    SetRenderPassMode(0);
    ResetRenderPipelineState();
}
