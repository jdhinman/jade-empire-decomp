// Function: je_render_005e9950
// Address:  0x005e9950 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:31:38.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9950
/*
 * Notes:
 * CAurSceneRenderer::RenderActiveNodes iterates over the global renderable node queue (g_ppRenderNodes[0 .. g_nRenderNodeCount - 1]) in the Aurora D3D9 renderer and drives per-node animation, transform updates, shader constant uploads, and draw dispatch.
 * 
 * First, it queries the virtual method IsAnimating() (vtable offset +0x5C on CAurSceneRenderer). Inside the loop over i from 0 to g_nRenderNodeCount - 1, if animations are active and the renderer freeze flag m_bFreezeTransforms (offset +0x3AD) is zero, it inspects the node's model metadata pointer m_pMeta (offset +0x38 on CAurRenderNode) and compares m_pMeta->m_fDistSq (offset +0x1F8) against g_fLodThreshold. Nodes closer than the threshold invoke UpdateLOD(g_fLodStep); otherwise a local zero position SVector3 and identity quaternion SQuaternion (w=1, x=y=z=0) are populated via ComputeTransform(&vPos, &qOri) and committed with ApplyTransform(&vPos, &qOri).
 * 
 * Next, if m_pMeta is non-null, the function packs two RGB color triplets from offsets +0x250..+0x258 and +0x25C..+0x264 into 4-component float vectors with w=1.0f and uploads them to Direct3D9 vertex shader constant registers c6 and c7 via g_pD3DDevice->SetVertexShaderConstantF (vtable offset +0x178). Finally, it calls RenderNode(0) on each entry. Under MSVC 7.1 /O2, checking m_fDistSq < g_fLodThreshold emits fcomp/fnstsw/test ah, 5/jp, and initializing qOri components from z down to w matches the exact descending stack-store order.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SVector4 {
    float x;
    float y;
    float z;
    float w;
};

struct SQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class IDirect3DDevice9 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174();
    virtual long __stdcall SetVertexShaderConstantF(unsigned int nStartRegister, const float* pConstantData, unsigned int nVector4fCount);
};

struct CAurModelMeta {
    int m_nPad0[126];
    float m_fDistSq;
    int m_nPad1FC[21];
    float m_fColorA0;
    float m_fColorA1;
    float m_fColorA2;
    float m_fColorB0;
    float m_fColorB1;
    float m_fColorB2;
};

class CAurRenderNode {
public:
    int m_nPad0[14];
    CAurModelMeta* m_pMeta;

    void UpdateLOD(float fStep);
    void ComputeTransform(SVector3* pOutPos, SQuaternion* pOutOri);
    void ApplyTransform(SVector3* pPos, SQuaternion* pOri);
    void RenderNode(int nFlags);
};

extern CAurRenderNode** g_ppRenderNodes;
extern int g_nRenderNodeCount;
extern float g_fLodThreshold;
extern float g_fLodStep;
extern IDirect3DDevice9* g_pD3DDevice;

class CAurSceneRenderer {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58();
    virtual bool IsAnimating();

    int m_nPad4[234];
    unsigned char m_nPad3AC;
    unsigned char m_bFreezeTransforms;

    void RenderActiveNodes();
};

void CAurSceneRenderer::RenderActiveNodes() {
    bool bAnimating = IsAnimating();
    for (int i = 0; i < g_nRenderNodeCount; ++i) {
        if (bAnimating && m_bFreezeTransforms == 0) {
            if (g_ppRenderNodes[i]->m_pMeta->m_fDistSq < g_fLodThreshold) {
                g_ppRenderNodes[i]->UpdateLOD(g_fLodStep);
            } else {
                SVector3 vPos;
                vPos.x = 0.0f;
                vPos.y = 0.0f;
                vPos.z = 0.0f;
                SQuaternion qOri;
                qOri.z = 0.0f;
                qOri.y = 0.0f;
                qOri.x = 0.0f;
                qOri.w = 1.0f;
                g_ppRenderNodes[i]->ComputeTransform(&vPos, &qOri);
                g_ppRenderNodes[i]->ApplyTransform(&vPos, &qOri);
            }
        }
        CAurModelMeta* pMeta = g_ppRenderNodes[i]->m_pMeta;
        if (pMeta != 0) {
            SVector4 vColorA;
            vColorA.x = pMeta->m_fColorA0;
            vColorA.y = pMeta->m_fColorA1;
            vColorA.z = pMeta->m_fColorA2;
            vColorA.w = 1.0f;
            g_pD3DDevice->SetVertexShaderConstantF(6, &vColorA.x, 1);

            SVector4 vColorB;
            vColorB.x = pMeta->m_fColorB0;
            vColorB.y = pMeta->m_fColorB1;
            vColorB.z = pMeta->m_fColorB2;
            vColorB.w = 1.0f;
            g_pD3DDevice->SetVertexShaderConstantF(7, &vColorB.x, 1);
        }
        g_ppRenderNodes[i]->RenderNode(0);
    }
}
