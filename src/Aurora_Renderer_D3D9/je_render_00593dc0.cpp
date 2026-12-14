// Function: je_render_00593dc0
// Address:  0x00593dc0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:31:21.576Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593dc0
/*
 * Notes:
 * CAuroraRendererD3D9::SetVertexData2f writes a two-component floating-point vertex attribute (texture coordinates U and V) into the active Direct3D 9 vertex stream entry in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): Renderer vertex-stream object with `D3D9StreamVertex* m_pCurrentVertex` at offset `+0x8`.
 * - `nStreamMode` (`[esp+0x4]`): Stream attribute selector; only mode `1` (2D texture coordinate slot) is accepted.
 * - `fU` (`[esp+0x8]`), `fV` (`[esp+0xC]`): Two 32-bit floats written to `m_pCurrentVertex + 0x10` (`m_fTexU`) and `m_pCurrentVertex + 0x14` (`m_fTexV`), following a 16-byte prefix (XYZ position and 32-bit diffuse color).
 * 
 * Behavior & Invariants:
 * - Dispatches on `nStreamMode` via a `switch`. For `case 1`, caches `m_pCurrentVertex` and stores `fU` and `fV` directly into the vertex element without advancing the write pointer.
 * - For any other mode, logs `"SetVertexData2f(): Unexpected stream mode!\n"` through the renderer's cdecl logging helper and returns without modifying vertex memory. Caller must ensure `m_pCurrentVertex` is non-null for mode `1`.
 * 
 * Codegen Notes:
 * - `switch (nStreamMode)` with a single `case 1` produces `sub eax, 1; je` rather than `cmp`.
 * - Caching `m_pCurrentVertex` in a local pointer avoids an aliasing reload of `[ecx+0x8]` between the two stores, emitting integer register copies into `ecx`/`edx` and `ret 0xC`.
 */

#include "je_common.h"

extern "C" void RendererLogError(const char* szFormat, ...);

struct D3D9StreamVertex {
    float m_fPosX;
    float m_fPosY;
    float m_fPosZ;
    uint32_t m_nColor;
    float m_fTexU;
    float m_fTexV;
};

class CAuroraRendererD3D9 {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    D3D9StreamVertex* m_pCurrentVertex;

    void SetVertexData2f(int nStreamMode, float fU, float fV);
};

void CAuroraRendererD3D9::SetVertexData2f(int nStreamMode, float fU, float fV) {
    switch (nStreamMode) {
    case 1:
        {
            D3D9StreamVertex* pVertex = m_pCurrentVertex;
            pVertex->m_fTexU = fU;
            pVertex->m_fTexV = fV;
        }
        break;
    default:
        RendererLogError("SetVertexData2f(): Unexpected stream mode!\n");
        break;
    }
}
