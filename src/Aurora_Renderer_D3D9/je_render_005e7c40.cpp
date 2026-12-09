// Function: je_render_005e7c40
// Address:  0x005e7c40 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:27:38.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7c40
/*
 * Notes:
 * Deactivates any currently active shader resource streams associated with a render node, checking either the node's override resource set or its template's default resource set, followed by the node's auxiliary stream. Called during render-node teardown/unbinding (0x005f2d30) in the Aurora D3D9 renderer.
 * 
 * Parameters and layout:
 * - `pNode` (`__cdecl` stack argument): pointer to `CRenderNode`.
 *   - `+0x04`: `CMeshTemplate* m_pTemplate`, which holds `CMeshResourceSet* m_pDefaultResources` at `+0xf4`.
 *   - `+0x70`: `CMeshResourceSet* m_pOverrideResources` (takes priority over template default if non-null).
 *   - `+0x78`: `CShaderResource* m_pAuxStream`.
 * - `CMeshResourceSet` contains four `CShaderResource*` pointers at offsets `+0x3c`, `+0x40`, `+0x44`, and `+0x48` (vertex, index, bone, and morph streams).
 * - `CShaderResource` exposes `virtual bool IsActive()` at vtable `+0x48` and `virtual void SetActive(int bActive)` at vtable `+0x4c`.
 * 
 * Algorithm and side effects:
 * - Resolves `pRes = pNode->m_pOverrideResources`; if null, falls back to `pNode->m_pTemplate->m_pDefaultResources`.
 * - When `pRes` is non-null, checks each of the four stream pointers (`+0x3c`, `+0x40`, `+0x44`, `+0x48`): if non-null and `IsActive()` returns true (`al != 0`), calls `SetActive(0)`.
 * - Independently checks `pNode->m_pAuxStream` (`+0x78`) and calls `SetActive(0)` if non-null and active.
 * 
 * Compiler codegen notes:
 * - Re-reads each stream pointer field between the `IsActive()` virtual call and the `SetActive(0)` virtual call because the virtual dispatch could theoretically alias the struct; `pNode` and `pRes` remain in `edi` and `esi` across all calls with zero local stack frame.
 */

struct CShaderResource {
    virtual void Destroy();
    virtual void Init();
    virtual void Shutdown();
    virtual void Load();
    virtual void Unload();
    virtual void Bind();
    virtual void Unbind();
    virtual void Lock();
    virtual void Unlock();
    virtual void Update();
    virtual void Reset();
    virtual void Validate();
    virtual void Flush();
    virtual void Acquire();
    virtual void Release();
    virtual void Refresh();
    virtual void Clear();
    virtual void Prepare();
    virtual bool IsActive();
    virtual void SetActive(int bActive);
};

struct CMeshResourceSet {
    unsigned char m_pad00[0x3c];
    CShaderResource* m_pVertexStream;
    CShaderResource* m_pIndexStream;
    CShaderResource* m_pBoneStream;
    CShaderResource* m_pMorphStream;
};

struct CMeshTemplate {
    unsigned char m_pad00[0xf4];
    CMeshResourceSet* m_pDefaultResources;
};

struct CRenderNode {
    unsigned char m_pad00[0x4];
    CMeshTemplate* m_pTemplate;
    unsigned char m_pad08[0x68];
    CMeshResourceSet* m_pOverrideResources;
    unsigned char m_pad74[0x4];
    CShaderResource* m_pAuxStream;
};

void DeactivateNodeResources(CRenderNode* pNode) {
    CMeshResourceSet* pRes = pNode->m_pOverrideResources;
    if (!pRes) {
        pRes = pNode->m_pTemplate->m_pDefaultResources;
    }
    if (pRes) {
        if (pRes->m_pVertexStream && pRes->m_pVertexStream->IsActive()) {
            pRes->m_pVertexStream->SetActive(0);
        }
        if (pRes->m_pIndexStream && pRes->m_pIndexStream->IsActive()) {
            pRes->m_pIndexStream->SetActive(0);
        }
        if (pRes->m_pBoneStream && pRes->m_pBoneStream->IsActive()) {
            pRes->m_pBoneStream->SetActive(0);
        }
        if (pRes->m_pMorphStream && pRes->m_pMorphStream->IsActive()) {
            pRes->m_pMorphStream->SetActive(0);
        }
    }
    if (pNode->m_pAuxStream && pNode->m_pAuxStream->IsActive()) {
        pNode->m_pAuxStream->SetActive(0);
    }
}
