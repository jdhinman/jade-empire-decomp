// Function: je_render_005fa350
// Address:  0x005fa350 (350 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:37:54.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fa350
/*
 * Notes:
 * CShadowMeshNode::RenderStencilShadow (Aurora_Renderer_D3D9.cpp, 0x005fa350, 350 bytes) renders the two-pass stencil shadow volume geometry for a mesh node when stencil shadows are enabled and the mesh is visible.
 * 
 * Parameters (thiscall, ret 0x10):
 * - Takes four render-context arguments (unused in this pass) and operates on CShadowMeshNode::m_pMesh (+0x04).
 * 
 * Key struct fields and globals:
 * - CRenderMesh::m_nShadowEdgeCount (+0x76): uint16_t count of precomputed shadow silhouette edges; checked alongside CRenderMesh::HasDynamicShadowVolume().
 * - g_bEnableStencilShadows: Global toggle gating stencil shadow rendering.
 * - g_pShadowRenderer: Global shadow renderer instance whose BeginStencilPass() prepares the D3D9 pipeline.
 * 
 * Algorithm and side effects:
 * 1. Early-outs if m_pMesh->IsCulled() returns non-zero.
 * 2. Initializes five function-local static SVector3 temporaries on first invocation (guarded by bits 0x01..0x10 of the MSVC static-init guard bitmask).
 * 3. Verifies that either m_nShadowEdgeCount != 0 or HasDynamicShadowVolume() returns true, and that g_bEnableStencilShadows != 0.
 * 4. Calls BeginStencilPass(), ResetShadowShaderState(), and SetShadowDepthBiasMode(4).
 * 5. Executes the front-face stencil increment pass: SetRenderCullMode(22, 3), SetStencilFuncState(7, 127, -1), SetStencilOpState(0, 0, 3), DrawShadowVolumeGeometry(this).
 * 6. Executes the back-face stencil decrement pass: SetRenderCullMode(22, 2), SetStencilOpState(0, 0, 4), DrawShadowVolumeGeometry(this), then cleans up the combined 0x40 bytes of cdecl call arguments.
 * 
 * Compiler codegen notes:
 * Declaring CRenderMesh* pMesh = m_pMesh immediately before the five static SVector3 declarations causes MSVC 7.1 /O2 to hoist mov ecx, [esi+0x4] into the first static-init guard check, matching all 80 instructions identically.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CRenderMesh {
public:
    uint32_t m_pad00[0x74 / 4];
    uint16_t m_pad74;
    uint16_t m_nShadowEdgeCount; // +0x76

    int IsCulled();
    bool HasDynamicShadowVolume();
};

class CShadowRenderer {
public:
    void BeginStencilPass();
};

extern int g_bEnableStencilShadows;
extern CShadowRenderer* g_pShadowRenderer;

extern "C" {
void ResetShadowShaderState();
void SetShadowDepthBiasMode(int nMode);
void SetRenderCullMode(int nState, int nValue);
void SetStencilFuncState(int nFunc, int nRef, int nMask);
void SetStencilOpState(int nFail, int nZFail, int nPass);
void DrawShadowVolumeGeometry(class CShadowMeshNode* pNode);
}

class CShadowMeshNode {
public:
    uint32_t m_pad00;
    CRenderMesh* m_pMesh; // +0x04

    void RenderStencilShadow(int nArg0, int nArg1, int nArg2, int nArg3);
};

void CShadowMeshNode::RenderStencilShadow(int nArg0, int nArg1, int nArg2, int nArg3)
{
    if (m_pMesh->IsCulled() != 0) {
        return;
    }

    CRenderMesh* pMesh = m_pMesh;
    static SVector3 s_vCache0;
    static SVector3 s_vCache1;
    static SVector3 s_vCache2;
    static SVector3 s_vCache3;
    static SVector3 s_vCache4;

    if (pMesh->m_nShadowEdgeCount != 0 || pMesh->HasDynamicShadowVolume()) {
        if (g_bEnableStencilShadows != 0) {
            g_pShadowRenderer->BeginStencilPass();
            ResetShadowShaderState();
            SetShadowDepthBiasMode(4);
            SetRenderCullMode(22, 3);
            SetStencilFuncState(7, 127, -1);
            SetStencilOpState(0, 0, 3);
            DrawShadowVolumeGeometry(this);
            SetRenderCullMode(22, 2);
            SetStencilOpState(0, 0, 4);
            DrawShadowVolumeGeometry(this);
        }
    }
}
