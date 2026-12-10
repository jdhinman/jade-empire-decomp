// Function: je_render_00627f90
// Address:  0x00627f90 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:21:17.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627f90
/*
 * Notes:
 * Subsystem: Binary MDL Model Tree Finalization (Aurora_Renderer_D3D9.cpp).
 * Role: Post-order finalizes a deserialized binary model node hierarchy by recursing into all child nodes, resolving every texture name in the node's texture table into a renderer texture pointer, and finalizing the node itself.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CModelLoader*` in `ecx`): loader instance whose `FinalizeChildNode(pChild, nArg1, nArg2)` (`0x628370`) is invoked for each child.
 * - `pNode` (`CModelNode*`, `[esp+0x4]`):
 *   - `+0x2c`: `CModelNode** m_ppChildren` (array of child node pointers).
 *   - `+0x30`: `int m_nChildCount` (number of children; loop skipped when `<= 0`, shrink-wrapping `ebp`).
 *   - `+0x40`: `void** m_ppTextures` (destination array of resolved texture handles).
 *   - `+0x70`: `const char** m_ppTextureNames` (source array of texture name strings).
 *   - `+0x74`: `int m_nTextureCount` (count of textures resolved in reverse index order).
 * - `nArg1`, `nArg2`: context parameters forwarded unchanged to `FinalizeChildNode`.
 * 
 * Algorithm & Side Effects:
 * If `pNode->m_nChildCount != 0`, loops `i = 0 .. m_nChildCount - 1` calling `FinalizeChildNode(pNode->m_ppChildren[i], nArg1, nArg2)`. Next walks `nCount` downward from `pNode->m_nTextureCount` to `0`, looking up each `pNode->m_ppTextureNames[nCount]` via `__cdecl LookupRenderTexture` (`0x59cd00`) and writing the resolved pointer to `pNode->m_ppTextures[nCount]`. Finally calls `pNode->FinalizeSelf(pNode)` (`0x5ab7b0`). Modders overriding model textures at load time can hook `LookupRenderTexture` or inspect `+0x70`/`+0x40`.
 */

extern "C" void* __cdecl LookupRenderTexture(const char* szName);

class CModelNode {
public:
    unsigned char m_pad00[0x2c];
    CModelNode** m_ppChildren;        // +0x2c
    int m_nChildCount;                // +0x30
    unsigned char m_pad34[0xc];
    void** m_ppTextures;              // +0x40
    unsigned char m_pad44[0x2c];
    const char** m_ppTextureNames;    // +0x70
    int m_nTextureCount;              // +0x74

    void FinalizeSelf(CModelNode* pSelf);
};

class CModelLoader {
public:
    void FinalizeChildNode(CModelNode* pChild, int nArg1, int nArg2);
    void FinalizeNodeTree(CModelNode* pNode, int nArg1, int nArg2);
};

void CModelLoader::FinalizeNodeTree(CModelNode* pNode, int nArg1, int nArg2) {
    if (pNode->m_nChildCount != 0) {
        for (int i = 0; i < pNode->m_nChildCount; i++) {
            FinalizeChildNode(pNode->m_ppChildren[i], nArg1, nArg2);
        }
    }
    unsigned int nCount = pNode->m_nTextureCount;
    while (nCount != 0) {
        nCount--;
        void*& pSlot = pNode->m_ppTextures[nCount];
        pSlot = LookupRenderTexture(pNode->m_ppTextureNames[nCount]);
    }
    pNode->FinalizeSelf(pNode);
}
