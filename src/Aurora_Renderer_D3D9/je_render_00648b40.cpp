// Function: je_render_00648b40
// Address:  0x00648b40 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:17:09.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648b40
/*
 * Notes:
 * Reads the normalized 0..1 alpha scale from an indexed render layer descriptor and returns it scaled to a 0..100 percentage.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Direct getter counterpart to SetLayerAlphaPercent (0x00648b60) and sibling to GetLayerIntensityPercent (0x00648b20), converting stored normalized layer parameters back into percentage units.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX and a 32-bit layer index nLayerIndex at [esp+0x4], returning a 32-bit float on x87 ST(0) with callee cleanup (ret 0x4). Dereferences m_ppLayers at this+0x24, indexes element nLayerIndex, and reads m_fAlphaScale (float) at offset 0x18 of the layer object.
 * 
 * Algorithm and invariants: Returns m_ppLayers[nLayerIndex]->m_fAlphaScale * 100.0f using the 32-bit float constant 100.0f (0x42c80000 at VA 0x006e3e28). Performs no bounds checking or null-pointer validation; callers must provide a valid index into m_ppLayers.
 * 
 * Compiler codegen: Multiplying by the float literal 100.0f causes MSVC 7.1 /O2 to emit fld DWORD PTR [edx+0x18] followed by fmul DWORD PTR ds:[const] (6 instructions, 22 bytes, zero stack frame).
 */

struct CAuroraRenderLayer {
    unsigned char m_pad00[0x18];
    float m_fAlphaScale;
};

class CAuroraSceneRenderer {
public:
    unsigned char m_pad00[0x24];
    CAuroraRenderLayer** m_ppLayers;

    float GetLayerAlphaPercent(int32_t nLayerIndex);
};

float CAuroraSceneRenderer::GetLayerAlphaPercent(int32_t nLayerIndex) {
    return m_ppLayers[nLayerIndex]->m_fAlphaScale * 100.0f;
}
