// Function: je_render_005a0a10
// Address:  0x005a0a10 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:25:00.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0a10
/*
 * Notes:
 * Field copy helper for an Aurora D3D9 renderer node data object (`CAuroraRenderNodeData::CopyMaterialStateFrom` in `Aurora_Renderer_D3D9.cpp`) that copies two adjacent 32-bit fields at offsets +0x230 and +0x234 from a source instance into `this`.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: destination `this` pointer passed in ECX, single source pointer `pSource` passed on the stack at `[esp+0x4]`, cleaned up by callee (`ret 0x4`). Returns `void`.
 * 
 * Algorithm and side effects:
 * 1. Loads `pSource` from `[esp+0x4]` into EAX.
 * 2. Reads `pSource->m_nTextureFlags` from `[eax+0x230]` into EDX and stores it into `this->m_nTextureFlags` at `[ecx+0x230]`.
 * 3. Reads `pSource->m_nMaterialId` from `[eax+0x234]` into EAX (clobbering the source pointer on its final use) and stores it into `this->m_nMaterialId` at `[ecx+0x234]`.
 * 4. Returns and cleans the 4-byte stack argument (`ret 0x4`).
 * 
 * Edge cases and codegen notes:
 * - Performs no null check on `this` or `pSource`; callers must supply valid object pointers.
 * - Exact 31-byte, 6-instruction leaf function with zero stack frame (`stack_delta=0`) under MSVC 7.1 `/O2`.
 */

class CAuroraRenderNodeData {
public:
    unsigned char m_pad00[0x230];
    int m_nTextureFlags;
    int m_nMaterialId;

    void CopyMaterialStateFrom(const CAuroraRenderNodeData* pSource);
};

void CAuroraRenderNodeData::CopyMaterialStateFrom(const CAuroraRenderNodeData* pSource) {
    m_nTextureFlags = pSource->m_nTextureFlags;
    m_nMaterialId = pSource->m_nMaterialId;
}
