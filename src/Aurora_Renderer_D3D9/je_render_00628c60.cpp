// Function: je_render_00628c60
// Address:  0x00628c60 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:46:57.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628c60
/*
 * Notes:
 * CRenderModelFactory::FinalizeLoadedModel (0x00628c60, 195 bytes) binds optional shader metadata, prepares geometry, registers all submesh and root nodes with the renderer, updates memory accounting, and returns the finalized model pointer.
 * 
 * Parameters:
 * - this (ecx): CRenderModelFactory instance.
 * - CRenderModel* pModel ([esp+0x4]): Newly loaded model (m_pRootNode +0x28, m_ppSubMeshes +0x58, m_nSubMeshCount +0x5c, m_pShaderBinding +0x64, m_szShaderName +0x8c).
 * - int nFlags ([esp+0x8]): Registration flags forwarded to RegisterMeshNode (0x00628370).
 * - int nReserved ([esp+0xc]): Unused parameter (stack-cleaned via ret 0xc).
 * 
 * Algorithm and side effects:
 * 1. If g_bEnableShaderBinding (0x007073f8) is non-zero, looks up pModel->m_pShaderBinding via FindShaderBinding(pModel->m_szShaderName) (0x005bffd0) and calls BindModel(pModel) (0x0059d000) if found; otherwise nulls m_pShaderBinding.
 * 2. Calls pModel->PrepareGeometry() (0x005ab450).
 * 3. Iterates i from 0 to pModel->m_nSubMeshCount - 1: for each submesh pSubMesh = pModel->m_ppSubMeshes[i], registers pSubMesh->m_pNode (+0x28) via RegisterMeshNode, commits it via CommitCompiledNode(pSubMesh->m_pNode->GetCompiledNodeHandle(), 1) (0x0059d190 -> 0x0061d660), and adds 0x90 + pSubMesh->m_nVertexCount (+0x80) * 40 bytes to g_nAllocatedRenderMemory (0x007ed6b0).
 * 4. Registers pModel->m_pRootNode, calls FinalizeRegisteredModel(pModel) (0x005bedd0), and returns pModel.
 * 
 * Compiler notes:
 * Matches all 68 instructions on the first compile with zero stack delta, including the nested CommitCompiledNode(GetCompiledNodeHandle(), 1) argument evaluation order and 40-byte vertex scaling (lea ecx,[edi+edi*4]; lea edx,[eax+ecx*8]).
 */

class CRenderShaderBinding {
public:
    void BindModel(class CRenderModel* pModel);
};

class CRenderMeshNode {
public:
    int GetCompiledNodeHandle();
};

struct CRenderSubMesh {
    unsigned char m_pad00[0x28];
    CRenderMeshNode* m_pNode;
    unsigned char m_pad2C[0x54];
    int m_nVertexCount;
};

class CRenderModel {
public:
    unsigned char m_pad00[0x28];
    CRenderMeshNode* m_pRootNode;
    unsigned char m_pad2C[0x2c];
    CRenderSubMesh** m_ppSubMeshes;
    int m_nSubMeshCount;
    unsigned char m_pad60[0x04];
    CRenderShaderBinding* m_pShaderBinding;
    unsigned char m_pad68[0x24];
    char m_szShaderName[64];

    void PrepareGeometry();
};

extern int g_bEnableShaderBinding;
extern int g_nAllocatedRenderMemory;

extern CRenderShaderBinding* __cdecl FindShaderBinding(const char* szName);
extern void __cdecl CommitCompiledNode(int nNodeHandle, int bFlag);
extern void __cdecl FinalizeRegisteredModel(CRenderModel* pModel);

class CRenderModelFactory {
public:
    void RegisterMeshNode(CRenderMeshNode* pNode, CRenderModel* pModel, int nFlags);
    CRenderModel* FinalizeLoadedModel(CRenderModel* pModel, int nFlags, int nReserved);
};

CRenderModel* CRenderModelFactory::FinalizeLoadedModel(CRenderModel* pModel, int nFlags, int nReserved) {
    if (g_bEnableShaderBinding) {
        pModel->m_pShaderBinding = FindShaderBinding(pModel->m_szShaderName);
        if (pModel->m_pShaderBinding) {
            pModel->m_pShaderBinding->BindModel(pModel);
        }
    } else {
        pModel->m_pShaderBinding = 0;
    }

    pModel->PrepareGeometry();

    for (int i = 0; i < pModel->m_nSubMeshCount; ++i) {
        CRenderSubMesh* pSubMesh = pModel->m_ppSubMeshes[i];
        RegisterMeshNode(pSubMesh->m_pNode, pModel, nFlags);
        CommitCompiledNode(pSubMesh->m_pNode->GetCompiledNodeHandle(), 1);
        g_nAllocatedRenderMemory += 0x90;
        g_nAllocatedRenderMemory += pSubMesh->m_nVertexCount * 40;
    }

    RegisterMeshNode(pModel->m_pRootNode, pModel, nFlags);
    FinalizeRegisteredModel(pModel);
    return pModel;
}
