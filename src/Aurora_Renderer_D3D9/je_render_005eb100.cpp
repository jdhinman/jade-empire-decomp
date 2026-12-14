// Function: je_render_005eb100
// Address:  0x005eb100 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:11.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb100
/*
 * Notes:
 * Role & Subsystem:
 * Bounds-checked render-entry array accessor (CAuroraSceneRenderer::GetRenderEntry) in the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Safely indexes into an internal CExoArrayList-style pointer array embedded in the scene renderer at offsets +0x48c (element buffer) and +0x490 (element count).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CAuroraSceneRenderer instance.
 *   - Offset +0x48c (m_ppRenderEntries): Pointer to the dynamically allocated array of render entry pointers.
 *   - Offset +0x490 (m_nRenderEntryCount): Signed 32-bit count of valid entries in the array.
 * - nIndex ([esp+0x4]): Signed 32-bit zero-based element index.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor with no side effects. Validates that nIndex >= 0 and nIndex < m_nRenderEntryCount. If in bounds, loads m_ppRenderEntries from [this + 0x48c] and returns m_ppRenderEntries[nIndex] in EAX. If out of range (negative or >= count), returns NULL (0).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) loads nIndex into EAX, checks negative via test eax,eax / jl null_ret, checks upper bound via cmp eax,[ecx+0x490] / jge null_ret, then indexes via mov ecx,[ecx+0x48c] / mov eax,[ecx+eax*4] / ret 0x4. The out-of-bounds path clears EAX with xor eax,eax / ret 0x4.
 */

class CAuroraSceneRenderer {
public:
    unsigned char m_pad00[0x48c];
    void** m_ppRenderEntries;
    int m_nRenderEntryCount;

    void* GetRenderEntry(int nIndex);
};

void* CAuroraSceneRenderer::GetRenderEntry(int nIndex) {
    if (nIndex >= 0 && nIndex < m_nRenderEntryCount) {
        return m_ppRenderEntries[nIndex];
    }
    return 0;
}
