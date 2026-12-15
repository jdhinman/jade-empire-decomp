// Function: je_render_00648b60
// Address:  0x00648b60 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:59.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648b60
/*
 * Notes:
 * Converts a percentage value (0..100) to a normalized 0..1 floating-point scale factor and writes it into the indexed render layer descriptor.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Provides a compact setter for adjusting a per-layer normalized floating-point parameter (such as opacity, intensity, or weight) from a percentage input.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX, a 32-bit signed/unsigned index nLayerIndex at [esp+0x4], and a 32-bit IEEE-754 float fPercent at [esp+0x8], returning void with callee cleanup (ret 0x8). Dereferences the pointer array m_ppLayers at this+0x24, indexes element nLayerIndex (scaled by 4), and writes the resulting float to offset 0x18 of the target layer object.
 * 
 * Algorithm and invariants: Computes fPercent * 0.01f (using the 32-bit float constant 0x3c23d70a at VA 0x006e2d84) and stores the product at m_ppLayers[nLayerIndex]->m_fAlphaScale. No bounds checking or null-pointer validation is performed; callers must ensure m_ppLayers and m_ppLayers[nLayerIndex] are valid.
 * 
 * Compiler codegen: Under MSVC 7.1 /O2 /Oy, compiles to 7 instructions in 26 bytes: loads m_ppLayers into eax, loads fPercent onto x87 ST(0), multiplies by 0.01f via fmul DWORD PTR ds:[const], indexes m_ppLayers[nLayerIndex] into edx, stores ST(0) via fstp [edx+0x18], and returns with ret 8.
 */

struct CAuroraRenderLayer {
    unsigned char m_pad00[0x18];
    float m_fAlphaScale;
};

class CAuroraSceneRenderer {
public:
    unsigned char m_pad00[0x24];
    CAuroraRenderLayer** m_ppLayers;

    void SetLayerAlphaPercent(int32_t nLayerIndex, float fPercent);
};

void CAuroraSceneRenderer::SetLayerAlphaPercent(int32_t nLayerIndex, float fPercent) {
    m_ppLayers[nLayerIndex]->m_fAlphaScale = fPercent * 0.01f;
}
