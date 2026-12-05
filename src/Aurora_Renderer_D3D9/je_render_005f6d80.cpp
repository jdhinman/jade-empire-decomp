// Function: je_render_005f6d80
// Address:  0x005f6d80 (1454 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:27:34.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f6d80
/*
 * Notes:
 * RenderBumpedDecal (VA 0x005f6d80, 1,454 B, __cdecl) executes the D3D9 normal-mapped decal rendering pass for a CAuroraRenderMesh. Called from the material-pass dispatcher and multi-pass bumped decal pipeline (0x005f7330), it logs '  RenderBumpedDecal()\n' via 0x00596ce0 when g_bLogRenderCalls (0x0079e28c) is set and early-outs if g_pRenderer (0x0079e124) or g_pRenderer->m_pLightMgr (+0x440) is null.
 * 
 * Pass Pipeline:
 * 1. Light-space transform: calls pMesh->m_pLight->UpdateLightState() (vtable +0x240, float return discarded), resolves pMat from pMesh->m_pMaterial (+0x70) or pMesh->m_pNode->m_pMaterial (+0x04 -> +0xf4), queries pMesh->IsTwoPassShader() (vtable +0x6c), and when pMesh->m_pLight && g_bUseLocalLight (0x00769d38) transforms pMesh->m_pLight->m_vPos (+0x25c) into object space via QuatConjugate(g_pTransform->m_qRot).Rotate(vDelta) (0x005c1070) and uploads vertex-shader constant c7 via 0x005e51a0.
 * 2. Shader & Dx9_State.h bridge: selects either the two-pass high shader (0x0076f958, m_nField4BC=2, constants c14 and c17 via 0x005e51a0) or the fallback path (0x0076f9cc, m_nField4BC=1, direct IDirect3DDevice9::SetVertexShaderConstantF at vtable +0x178 for c14, c16=(0,2,3,1), c17=(0.5,0.5,0.5,0.5), guarded by SetGlState8(1)/(0) from Dx9_State.h:111 mapping g_aGlStateMap[8] at 0x00708cf4 with fallback flag 0x0076f788).
 * 3. Lighting & draw: sets m_nField4B8=0x13, binds texture stage 0x25 (0x005d2b70), computes diffuse+ambient+emissive light vectors via 0x0064c180 / 0x005c0bd0 / 0x0064c2a0 with a 3-element CInitVector array (0x004010d0), sets render pass mode (0x005c7a80), zeroes c6/c7 if unlit, draws geometry (0x005f5c20), unbinds stage 0x25, restores world-space c7, and clears GlState 8.
 * 
 * MSVC 7.1 Idiom:
 * BioWare's quaternion type is struct CQuat { float w; CVector vec; } with a user-defined non-POD constructor; returning CQuat by value from QuatConjugate and calling .Rotate(vDelta) avoids SROA copying, shares the 16-byte stack slot [esp+0x4c] across all temporaries (exact sub esp, 0x7c), and emits cmp [eax], 0x3f800000 plus fld [eax+4/8/c]; fmul [eax].
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    explicit CVector(int) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CInitVector {
    float x, y, z;
    CInitVector();
};

struct CQuat {
    float w;
    CVector vec;
    CQuat() : vec(0) {}
    __forceinline CVector Rotate(const CVector& v) const {
        if (w == 1.0f || w == -1.0f) return v;
        float xx = vec.x * vec.x;
        float yy = vec.y * vec.y;
        float zz = vec.z * vec.z;
        float xy = vec.y * vec.x;
        float xz = vec.z * vec.x;
        float xw = vec.x * w;
        float yz = vec.z * vec.y;
        float yw = vec.y * w;
        float zw = vec.z * w;
        return CVector(
            2.0f * ((xy - zw) * v.y - (zz + yy) * v.x + (yw + xz) * v.z) + v.x,
            2.0f * ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) + v.y,
            2.0f * ((yz + xw) * v.y - (yy + xx) * v.z + (xz - yw) * v.x) + v.z
        );
    }
};

// Verify slot offsets via explicit vtable struct
struct ID3D9DeviceVtbl {
    void* pad0[57];
    long (__stdcall *SetRenderState)(struct ID3D9Device* self, unsigned int state, unsigned int value);
    void* pad1[36];
    long (__stdcall *SetVertexShaderConstantF)(struct ID3D9Device* self, unsigned int startReg, const float* pData, unsigned int count);
};
struct ID3D9Device {
    ID3D9DeviceVtbl* lpVtbl;
};

struct CDx9Context {
    uint8_t pad00[0x5e8];
    ID3D9Device* m_pDevice;
};

// Use clean C++ virtual class for CLightObject (+0x240 = slot 144)
class CLightObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual float UpdateLightState(); // slot 144 = 0x240

    uint8_t m_pad04[0x258];
    CVector m_vPos; // +0x25c
};

struct CMaterial {
    uint8_t m_pad00[0x10];
    float m_fField10;
    uint32_t m_nField14;
    float m_fField18;
    uint8_t m_pad1c[0x14];
    CVector m_vDiffuse; // +0x30
    uint32_t m_nField3C;
    uint8_t m_pad40[0x0c];
    uint32_t m_nField4C;
};

struct CMeshNode {
    uint8_t m_pad00[0xf4];
    CMaterial* m_pMaterial;
};

class CAuroraRenderMesh {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual int32_t IsTwoPassShader(); // slot 27 = 0x6c

    CMeshNode* m_pNode;       // +0x04
    uint8_t m_pad08[0x30];
    CLightObject* m_pLight;   // +0x38
    uint8_t m_pad3c[0x20];
    CVector m_vEmissive;      // +0x5c
    uint8_t m_pad68[0x08];
    CMaterial* m_pMaterial;   // +0x70
};

struct CLightManager {
    void SetupPass(int32_t nPass, int32_t a, int32_t b);
    CVector ComputeLight(const CVector& vPos, int32_t nCount);
    void SetLightVectors(int32_t nCount, CInitVector* pVecs);
};

struct CAuroraRenderer {
    uint8_t m_pad00[0x440];
    CLightManager* m_pLightMgr; // +0x440
    uint8_t m_pad444[0x08];
    CVector m_vAmbient;         // +0x44c
    uint8_t m_pad458[0x1c];
    uint32_t m_nField474;       // +0x474
    uint8_t m_pad478[0x40];
    uint32_t m_nField4B8;       // +0x4b8
    uint32_t m_nField4BC;       // +0x4bc
};

struct CObjectTransform {
    uint8_t m_pad00[0x7c];
    CVector m_vPos;  // +0x7c
    CQuat m_qRot;    // +0x88
};

struct CShaderObject {
    void Bind();
};

struct CCamera {
    uint8_t m_pad00[0x30];
    CVector m_vPos;  // +0x30
};

extern uint8_t g_bLogRenderCalls;
extern CAuroraRenderer* g_pRenderer;
extern CObjectTransform* g_pTransform;
extern int32_t g_bUseLocalLight;
extern uint8_t g_bForceLowShader;
extern CShaderObject* g_pDecalShaderHi;
extern CShaderObject* g_pDecalShaderLo;
extern uint8_t g_bGlState8Fallback;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;

void __cdecl LogRenderCall(const char* szMsg);
void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
CQuat __cdecl QuatConjugate(const CQuat& q);
void __cdecl SetVertexShaderConst4f(int32_t nReg, float x, float y, float z, float w);
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
CCamera* __cdecl GetActiveCamera();
CVector __cdecl MulVec3(const CVector& a, const CVector& b);
void __cdecl SetRenderPassMode(int32_t a, int32_t b);
void __cdecl RenderMeshGeometry(CAuroraRenderMesh* pMesh);

static __forceinline void SetGlState8(uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[8];
    if (nState == 0x7fffffff) {
        g_bGlState8Fallback = (uint8_t)nValue;
    } else {
        long hr = g_pDx9Context->m_pDevice->lpVtbl->SetRenderState(g_pDx9Context->m_pDevice, nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

static __forceinline void SetDx9VSConst(unsigned int nReg, float x, float y, float z, float w) {
    float v[4];
    v[0] = x; v[1] = y; v[2] = z; v[3] = w;
    g_pD3DDevice->lpVtbl->SetVertexShaderConstantF(g_pD3DDevice, nReg, v, 1);
}

void __cdecl RenderBumpedDecal(CAuroraRenderMesh* pMesh) {
    if (g_bLogRenderCalls) {
        LogRenderCall("  RenderBumpedDecal()\n");
    }
    if (!g_pRenderer || !g_pRenderer->m_pLightMgr) {
        return;
    }
    if (pMesh->m_pLight) {
        pMesh->m_pLight->UpdateLightState();
    }
    CMaterial* pMat = pMesh->m_pMaterial;
    if (!pMat) {
        pMat = pMesh->m_pNode->m_pMaterial;
    }
    int32_t bTwoPass = pMesh->IsTwoPassShader();
    uint32_t nMat3C = pMat->m_nField3C;
    uint32_t nMat4C = pMat->m_nField4C;
    uint32_t nVal474 = g_pRenderer->m_nField474;

    CVector vLightPos(0.0f, 0.0f, 0.0f);
    if (pMesh->m_pLight && g_bUseLocalLight) {
        vLightPos = pMesh->m_pLight->m_vPos;
        CVector vDelta;
        vDelta.x = vLightPos.x - g_pTransform->m_vPos.x;
        vDelta.y = vLightPos.y - g_pTransform->m_vPos.y;
        vDelta.z = vLightPos.z - g_pTransform->m_vPos.z;
        CVector vLocal = QuatConjugate(g_pTransform->m_qRot).Rotate(vDelta);
        SetVertexShaderConst4f(7, vLocal.x, vLocal.y, vLocal.z, 1.0f);
    }

    if (bTwoPass && !g_bForceLowShader) {
        g_pDecalShaderHi->Bind();
        g_pRenderer->m_pLightMgr->SetupPass(3, 0, 1);
        SetVertexShaderConst4f(0xe, pMat->m_fField10, 1.0f, 1.0f, pMat->m_fField18);
        SetVertexShaderConst4f(0x11, 0.5f, 0.5f, 0.5f, 0.5f);
        g_pRenderer->m_nField4BC = 2;
    } else {
        SetGlState8(1);
        g_pDecalShaderLo->Bind();
        g_pRenderer->m_pLightMgr->SetupPass(3, 0, 1);
        SetDx9VSConst(0xe, pMat->m_fField10, 1.0f, 1.0f, pMat->m_fField18);
        SetDx9VSConst(0x10, 0.0f, 2.0f, 3.0f, 1.0f);
        SetDx9VSConst(0x11, 0.5f, 0.5f, 0.5f, 0.5f);
        g_pRenderer->m_nField4BC = 1;
    }

    g_pRenderer->m_nField4B8 = 0x13;
    SetupTextureStage(0x25, 1, nMat3C, nMat4C, 0, nVal474);

    CCamera* pCam = GetActiveCamera();
    CVector vCamPos(pCam->m_vPos.x, pCam->m_vPos.y, pCam->m_vPos.z);
    CVector vLightSum(0.0f, 0.0f, 0.0f);
    CInitVector aVecs[3];

    vLightSum = g_pRenderer->m_pLightMgr->ComputeLight(vCamPos, 3);
    vLightSum.x += g_pRenderer->m_vAmbient.x;
    vLightSum.y += g_pRenderer->m_vAmbient.y;
    vLightSum.z += g_pRenderer->m_vAmbient.z;
    vLightSum = MulVec3(vLightSum, pMat->m_vDiffuse);
    vLightSum.x += pMesh->m_vEmissive.x;
    vLightSum.y += pMesh->m_vEmissive.y;
    vLightSum.z += pMesh->m_vEmissive.z;

    g_pRenderer->m_pLightMgr->SetLightVectors(3, aVecs);
    SetRenderPassMode(0, 1);

    if (!pMesh->m_pLight) {
        SetVertexShaderConst4f(6, 0.0f, 0.0f, 0.0f, 0.0f);
        SetVertexShaderConst4f(7, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    RenderMeshGeometry(pMesh);
    SetupTextureStage(0x25, 0, 0, 0, 0, 0);

    if (pMesh->m_pLight && g_bUseLocalLight) {
        SetVertexShaderConst4f(7, vLightPos.x, vLightPos.y, vLightPos.z, 1.0f);
    }

    SetGlState8(0);
}
