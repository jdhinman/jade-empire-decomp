// Function: je_render_00618c60
// Address:  0x00618c60 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:45:58.744Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00618c60
/*
 * Notes:
 * AdjustShaderResourceLimits() is a zero-argument `__cdecl` initialization routine in the Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`, called from `0x596190`) that caps global shader resource budgets based on detected GPU/device capability flags.
 * 
 * Globals and struct offsets:
 * - `g_bAllowShaderQualityLimits` (`0x75d044`, `bool`, default `1`): master enable flag; if zero, the function returns immediately without modifying any limits.
 * - `g_pRenderContext` (`0x76ea40`, `CD3DRenderContext*`): active renderer context pointer; capability bitfield byte `m_nCapsFlags` resides at offset `+0x568`.
 * - `g_nMaxPointLights` (`0x75f318`, `int`, default `8`): reduced to `4` when `(m_nCapsFlags & 0x05) != 0`.
 * - `g_nMaxSkinBones` (`0x75f314`, `int`, default `16`): reduced to `8` when `(m_nCapsFlags & 0x0A) != 0`.
 * - `g_nMaxVertexConstants` (`0x75f300`, `int`, default `36` / `0x24`): reduced to `24` (`0x18`) when `(m_nCapsFlags & 0x0A) != 0`.
 * 
 * Algorithm and codegen notes:
 * The two capability mask checks are independent (`0x05` vs `0x0A`), so both limit reductions can apply when bits from both masks are set. Under MSVC .NET 2003 (`/O2`), `g_pRenderContext` is loaded once into `EAX` and reused across both `test BYTE PTR [eax+0x568], imm8` checks, emitting direct memory immediate stores (`mov DWORD PTR ds:<addr>, imm32`) with no stack frame or callee-saved registers.
 */

struct CD3DRenderContext
{
    unsigned char m_pad000[0x568];
    unsigned char m_nCapsFlags;
};

extern bool g_bAllowShaderQualityLimits;
extern CD3DRenderContext* g_pRenderContext;
extern int g_nMaxPointLights;
extern int g_nMaxSkinBones;
extern int g_nMaxVertexConstants;

void AdjustShaderResourceLimits()
{
    if (!g_bAllowShaderQualityLimits)
    {
        return;
    }

    CD3DRenderContext* pCtx = g_pRenderContext;
    if ((pCtx->m_nCapsFlags & 0x05) != 0)
    {
        g_nMaxPointLights = 4;
    }

    if ((pCtx->m_nCapsFlags & 0x0A) != 0)
    {
        g_nMaxSkinBones = 8;
        g_nMaxVertexConstants = 24;
    }
}
