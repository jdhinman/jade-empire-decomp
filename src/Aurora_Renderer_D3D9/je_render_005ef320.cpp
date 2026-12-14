// Function: je_render_005ef320
// Address:  0x005ef320 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:19:40.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef320
/*
 * Notes:
 * CAuroraRendererD3D9::GetMaterialEmissiveColor (0x005ef320, 51 bytes, Aurora_Renderer_D3D9.cpp) is a virtual __thiscall getter on the Direct3D 9 renderer interface that retrieves the fourth 16-byte four-component color block stored on the renderer state object.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAuroraRendererD3D9` instance holding cached D3D9 material/color state blocks across offsets `0x330..0x36c` (four consecutive 16-byte RGBA quadruples at `0x330`, `0x340`, `0x350`, and `0x360`, matching diffuse, ambient, specular, and emissive color channels).
 * - `pRed` (`[esp+0x4]`), `pGreen` (`[esp+0x8]`), `pBlue` (`[esp+0xc]`), `pAlpha` (`[esp+0x10]`): non-null output pointers receiving the four 32-bit float components from `[this+0x360]`, `[this+0x364]`, `[this+0x368]`, and `[this+0x36c]`.
 * 
 * Algorithm & Edge Cases:
 * - Copies each of the four member floats directly to its corresponding output pointer in order without null-pointer guards, clamping, or D3D9 device calls, returning via `ret 0x10` (callee cleans 16 bytes of stack arguments).
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), direct float-to-float memory copies with no arithmetic bypass the x87 FPU and emit four `mov eax, [ecx+disp]; mov reg, [esp+off]; mov [reg], eax` triplets, reusing `edx` for the first three destination pointers and `ecx` for the fourth once `this` is no longer live.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    unsigned char m_pad000[0x360];
    float m_fEmissiveR;
    float m_fEmissiveG;
    float m_fEmissiveB;
    float m_fEmissiveA;

    void GetMaterialEmissiveColor(float* pRed, float* pGreen, float* pBlue, float* pAlpha) const;
};

void CAuroraRendererD3D9::GetMaterialEmissiveColor(float* pRed, float* pGreen, float* pBlue, float* pAlpha) const {
    *pRed = m_fEmissiveR;
    *pGreen = m_fEmissiveG;
    *pBlue = m_fEmissiveB;
    *pAlpha = m_fEmissiveA;
}
