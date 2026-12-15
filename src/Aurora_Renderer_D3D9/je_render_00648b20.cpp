// Function: je_render_00648b20
// Address:  0x00648b20 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:44.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648b20
/*
 * Notes:
 * Reads a normalized 0..1 floating-point intensity scale from an indexed render layer descriptor and returns it scaled to a 0..100 percentage.
 * 
 * Role and subsystem: Part of the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Companion getter to the percentage-based layer setters (such as SetLayerAlphaPercent at 0x00648b60) used by UI or scene inspection paths to read a layer parameter as a percentage.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX and a 32-bit layer index nLayerIndex at [esp+0x4], returning a 32-bit float on x87 ST(0) with callee cleanup (ret 0x4). Dereferences m_ppLayers at this+0x24, indexes element nLayerIndex, and reads m_fIntensityScale (float) at offset 0x14 of the layer object.
 * 
 * Algorithm and invariants: Returns m_ppLayers[nLayerIndex]->m_fIntensityScale * 100.0f using the 32-bit float constant 100.0f (0x42c80000 at VA 0x006e3e28). Performs no bounds checking or null-pointer validation; callers must supply a valid layer index.
 * 
 * Compiler codegen: Multiplying by the float literal 100.0f (rather than an extern float variable) causes MSVC 7.1 /O2 to load the indexed struct field first via fld DWORD PTR [edx+0x14] and multiply by the constant via fmul DWORD PTR ds:[const] (6 instructions, 22 bytes).
 */

struct CAuroraRenderLayer {
    unsigned char m_pad00[0x14];
    float m_fIntensityScale;
};

class CAuroraSceneRenderer {
public:
    unsigned char m_pad00[0x24];
    CAuroraRenderLayer** m_ppLayers;

    float GetLayerIntensityPercent(int32_t nLayerIndex);
};

float CAuroraSceneRenderer::GetLayerIntensityPercent(int32_t nLayerIndex) {
    return m_ppLayers[nLayerIndex]->m_fIntensityScale * 100.0f;
}
