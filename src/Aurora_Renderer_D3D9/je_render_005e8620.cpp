// Function: je_render_005e8620
// Address:  0x005e8620 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:55:09.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8620
/*
 * Notes:
 * Renders all visible alpha-tested / translucent meshes queued in the global `g_aAlphaMeshes` list during the Aurora D3D9 scene pass.
 * 
 * Parameters & Key State:
 * - `this` (`CAuroraScene*`, `__thiscall` in `ECX`): Active scene passed through to each mesh's `Render()` method.
 * - `g_aAlphaMeshes` (`CAlphaMeshList`): Global array (`m_pElements` at `0x79e8ac`, `m_nCount` at `0x79e8b0`) of `CAlphaMesh*` entries, each holding `m_pNode` at `+0x10`.
 * - `g_pAuroraRenderer` (`CAuroraRenderer*`): Global renderer providing camera world position `m_vCamPos` at `+0x7c`.
 * - `g_fDefaultAlphaRef` (`float`): Saved alpha-test reference value restored after the pass.
 * 
 * Algorithm & Side Effects:
 * 1. Configures blend mode `(2, 3)` and alpha-test reference `(4, 0.4f)`, then begins the alpha mesh render pass (`BeginAlphaMeshPass()`).
 * 2. Iterates `i = 0 .. g_aAlphaMeshes.m_nCount - 1`, caching `pNode = pMesh->m_pNode`. If `IsAlphaMeshVisible(pNode)` returns true, invokes `pMesh->Render(&g_pAuroraRenderer->m_vCamPos, this)`.
 * 3. Ends the alpha mesh pass (`EndAlphaMeshPass()`) and restores the alpha-test parameter `(4, g_fDefaultAlphaRef)`.
 * 
 * Compiler Codegen:
 * Caching `CAuroraMeshNode* pNode = pMesh->m_pNode;` before `IsAlphaMeshVisible(pNode)` shifts MSVC 7.1's scratch register round-robin phase (`eax/ecx/edx`) by one slot, producing an exact 100% instruction match.
 */

struct Vector {
    float x, y, z;
};

struct CAuroraRenderer {
    unsigned char m_pad00[0x7c];
    Vector m_vCamPos;
};

struct CAuroraScene;
struct CAuroraMeshNode;

struct CAlphaMesh {
    unsigned char m_pad00[0x10];
    CAuroraMeshNode* m_pNode;

    void Render(Vector* pCamPos, CAuroraScene* pScene);
};

struct CAlphaMeshList {
    CAlphaMesh** m_pElements;
    int m_nCount;
};

extern CAuroraRenderer* g_pAuroraRenderer;
extern CAlphaMeshList g_aAlphaMeshes;
extern float g_fDefaultAlphaRef;

void SetBlendMode(int nSrc, int nDst);
void SetAlphaTestParam(int nMode, float fRef);
void BeginAlphaMeshPass();
void EndAlphaMeshPass();
bool IsAlphaMeshVisible(CAuroraMeshNode* pNode);

struct CAuroraScene {
    void RenderAlphaMeshes();
};

void CAuroraScene::RenderAlphaMeshes() {
    SetBlendMode(2, 3);
    SetAlphaTestParam(4, 0.4f);
    BeginAlphaMeshPass();

    for (int i = 0; i < g_aAlphaMeshes.m_nCount; i++) {
        CAlphaMesh* pMesh = g_aAlphaMeshes.m_pElements[i];
        CAuroraMeshNode* pNode = pMesh->m_pNode;
        if (IsAlphaMeshVisible(pNode)) {
            pMesh->Render(&g_pAuroraRenderer->m_vCamPos, this);
        }
    }

    EndAlphaMeshPass();
    SetAlphaTestParam(4, g_fDefaultAlphaRef);
}
