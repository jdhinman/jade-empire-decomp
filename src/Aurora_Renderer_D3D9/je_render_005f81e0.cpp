// Function: je_render_005f81e0
// Address:  0x005f81e0 (995 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:47:49.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f81e0
/*
 * Notes:
 * RenderBumpedEnvMapMesh (0x005f81e0) is the Direct3D 9 bumped environment-map mesh rendering pass in Aurora_Renderer_D3D9.cpp. It resolves the effective material from the render mesh override or the owning scene node (pNode->m_pMaterial at +0xf4) and selects either the high-detail two-pass shader path (when IsTwoPassShader() returns non-zero and g_bForceLowShader is clear) or the single-pass low-shader fallback (which enables D3D render state slot 8 via Dx9_State.h line 111 and uploads vertex shader constants c16=(0,2,3,1) and c17=(0,0,0,0.5)). Both paths branch on node flag bit 0x800 (m_nFlags at +0xb8) to distinguish skinned/special meshes from standard meshes, selecting texture stage preset 0x17 versus 0x18 across diffuse (+0x3c), environment (+0x50), and bump (+0x44) maps. On the high-shader flagged branch, the pass contains a hardcoded asset workaround comparing the diffuse texture name via _stricmp against "N_Hui01" (a character texture), which forces vertex shader light registers c6 and c7 to zero even when a light object is bound. When the alternate render mode is active and the diffuse texture type is neither 7 nor 8, the function short-circuits directly to RenderMeshGeometry. Otherwise it computes effective alpha (modulating m_fAlpha by UpdateLightState() when a light is attached), remaps material specular/tint floats (+0x24/+0x28/+0x2c) from [0,1] into [-1,1] via (x - 0.5f) * 2.0f into pixel shader constant c1 alongside +0x0c, uploads c0/c1, binds the environment map texture transform via SetupEnvMapMatrix, draws the mesh, unbinds stage 0x17, resets the stage-1 cubemap texture matrix to identity if cubemaps are active, and restores render state slot 8 and tint-mask state.
 */

#include "je_common.h"

class ID3D9Device {
public:
    virtual void __stdcall pad_0();
    virtual void __stdcall pad_1();
    virtual void __stdcall pad_2();
    virtual void __stdcall pad_3();
    virtual void __stdcall pad_4();
    virtual void __stdcall pad_5();
    virtual void __stdcall pad_6();
    virtual void __stdcall pad_7();
    virtual void __stdcall pad_8();
    virtual void __stdcall pad_9();
    virtual void __stdcall pad_10();
    virtual void __stdcall pad_11();
    virtual void __stdcall pad_12();
    virtual void __stdcall pad_13();
    virtual void __stdcall pad_14();
    virtual void __stdcall pad_15();
    virtual void __stdcall pad_16();
    virtual void __stdcall pad_17();
    virtual void __stdcall pad_18();
    virtual void __stdcall pad_19();
    virtual void __stdcall pad_20();
    virtual void __stdcall pad_21();
    virtual void __stdcall pad_22();
    virtual void __stdcall pad_23();
    virtual void __stdcall pad_24();
    virtual void __stdcall pad_25();
    virtual void __stdcall pad_26();
    virtual void __stdcall pad_27();
    virtual void __stdcall pad_28();
    virtual void __stdcall pad_29();
    virtual void __stdcall pad_30();
    virtual void __stdcall pad_31();
    virtual void __stdcall pad_32();
    virtual void __stdcall pad_33();
    virtual void __stdcall pad_34();
    virtual void __stdcall pad_35();
    virtual void __stdcall pad_36();
    virtual void __stdcall pad_37();
    virtual void __stdcall pad_38();
    virtual void __stdcall pad_39();
    virtual void __stdcall pad_40();
    virtual void __stdcall pad_41();
    virtual void __stdcall pad_42();
    virtual void __stdcall pad_43();
    virtual void __stdcall pad_44();
    virtual void __stdcall pad_45();
    virtual void __stdcall pad_46();
    virtual void __stdcall pad_47();
    virtual void __stdcall pad_48();
    virtual void __stdcall pad_49();
    virtual void __stdcall pad_50();
    virtual void __stdcall pad_51();
    virtual void __stdcall pad_52();
    virtual void __stdcall pad_53();
    virtual void __stdcall pad_54();
    virtual void __stdcall pad_55();
    virtual void __stdcall pad_56();
    virtual long __stdcall SetRenderState(unsigned int state, unsigned int value);
    virtual void __stdcall pad_58();
    virtual void __stdcall pad_59();
    virtual void __stdcall pad_60();
    virtual void __stdcall pad_61();
    virtual void __stdcall pad_62();
    virtual void __stdcall pad_63();
    virtual void __stdcall pad_64();
    virtual void __stdcall pad_65();
    virtual void __stdcall pad_66();
    virtual void __stdcall pad_67();
    virtual void __stdcall pad_68();
    virtual void __stdcall pad_69();
    virtual void __stdcall pad_70();
    virtual void __stdcall pad_71();
    virtual void __stdcall pad_72();
    virtual void __stdcall pad_73();
    virtual void __stdcall pad_74();
    virtual void __stdcall pad_75();
    virtual void __stdcall pad_76();
    virtual void __stdcall pad_77();
    virtual void __stdcall pad_78();
    virtual void __stdcall pad_79();
    virtual void __stdcall pad_80();
    virtual void __stdcall pad_81();
    virtual void __stdcall pad_82();
    virtual void __stdcall pad_83();
    virtual void __stdcall pad_84();
    virtual void __stdcall pad_85();
    virtual void __stdcall pad_86();
    virtual void __stdcall pad_87();
    virtual void __stdcall pad_88();
    virtual void __stdcall pad_89();
    virtual void __stdcall pad_90();
    virtual void __stdcall pad_91();
    virtual void __stdcall pad_92();
    virtual void __stdcall pad_93();
    virtual long __stdcall SetVertexShaderConstantF(unsigned int startReg, const float* pData, unsigned int count);
    virtual void __stdcall pad_95();
    virtual void __stdcall pad_96();
    virtual void __stdcall pad_97();
    virtual void __stdcall pad_98();
    virtual void __stdcall pad_99();
    virtual void __stdcall pad_100();
    virtual void __stdcall pad_101();
    virtual void __stdcall pad_102();
    virtual void __stdcall pad_103();
    virtual void __stdcall pad_104();
    virtual void __stdcall pad_105();
    virtual void __stdcall pad_106();
    virtual void __stdcall pad_107();
    virtual void __stdcall pad_108();
    virtual long __stdcall SetPixelShaderConstantF(unsigned int startReg, const float* pData, unsigned int count);
};

struct CDx9Context {
    uint8_t pad00[0x5e8];
    ID3D9Device* m_pDevice;
};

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
    virtual float UpdateLightState();
};

class CTexture {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual bool IsCubeMap(); // +0x1c
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual const char* GetName(); // +0x58
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43();
    virtual int32_t GetTextureType(); // +0xb0
};

struct CMaterial {
    uint8_t m_pad00[0x0c];
    float m_fField0C;         // +0x0c
    uint8_t m_pad10[0x14];
    float m_fField24;         // +0x24
    float m_fField28;         // +0x28
    float m_fField2C;         // +0x2c
    uint8_t m_pad30[0x0c];
    CTexture* m_pDiffuseTex;  // +0x3c
    uint8_t m_pad40[0x04];
    CTexture* m_pBumpTex;     // +0x44
    uint8_t m_pad48[0x08];
    CTexture* m_pEnvTex;      // +0x50
};

struct CNodeSkinInfo {
    uint8_t m_pad00[0x38];
    int32_t m_nField38;       // +0x38
};

struct CMeshNode {
    uint8_t m_pad00[0xb8];
    uint32_t m_nFlags;        // +0xb8
    uint8_t m_padbc[0x38];
    CMaterial* m_pMaterial;   // +0xf4
    uint8_t m_padf8[0x1c];
    CNodeSkinInfo* m_pSkin;   // +0x114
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
    virtual int32_t IsTwoPassShader(); // +0x6c
    CMeshNode* m_pNode;       // +0x04
    uint8_t m_pad08[0x30];
    CLightObject* m_pLight;   // +0x38
    uint8_t m_pad3c[0x30];
    float m_fAlpha;           // +0x6c
    CMaterial* m_pMaterial;   // +0x70
};

struct CAuroraRenderer {
    uint8_t m_pad00[0x474];
    uint32_t m_nField474;     // +0x474
    uint8_t m_pad478[0x40];
    uint32_t m_nField4B8;     // +0x4b8
    uint32_t m_nField4BC;     // +0x4bc
};

struct CShaderObject {
    void Bind();
};

extern CAuroraRenderer* g_pRenderer;
extern uint8_t g_bForceLowShader;
extern CShaderObject* g_pEnvShaderHiDefault;
extern CShaderObject* g_pEnvShaderHiFlagged;
extern CShaderObject* g_pEnvShaderLoSpecial;
extern CShaderObject* g_pEnvShaderLoDefault;
extern CShaderObject* g_pEnvShaderLoFlagged;
extern uint8_t g_bGlState8Fallback;
extern uint8_t g_bTintMaskState;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;
extern float g_aEnvPsConst1[4];
extern float g_aEnvPsConst0[4];
extern uint32_t g_nActiveTexStage;
extern uint32_t g_nMatrixMode;

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
bool __cdecl IsAltRenderMode();
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, CTexture* pTex0, CTexture* pTex1, CTexture* pTex2, uint32_t nFlag);
void __cdecl SetupEnvMapMatrix(CTexture* pEnvTex, int32_t nStage);
void __cdecl RenderMeshGeometry(CAuroraRenderMesh* pMesh);
int32_t __cdecl HasCubeMapSupport();
void __cdecl LoadIdentityMatrix();
void __cdecl ApplyMatrixMode(int32_t nMode);

static __forceinline void SetGlState8(uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[8];
    if (nState == 0x7fffffff) {
        g_bGlState8Fallback = (uint8_t)nValue;
    } else {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

static __forceinline void SetDx9VSConst(unsigned int nReg, float x, float y, float z, float w) {
    float v[4];
    v[0] = x; v[1] = y; v[2] = z; v[3] = w;
    g_pD3DDevice->SetVertexShaderConstantF(nReg, v, 1);
}

void __cdecl RenderBumpedEnvMapMesh(CAuroraRenderMesh* pMesh) {
    bool bDisableLight = false;
    int32_t bTwoPass = pMesh->IsTwoPassShader();
    CMeshNode* pNode = pMesh->m_pNode;
    CMaterial* pMat = pMesh->m_pMaterial ? pMesh->m_pMaterial : pNode->m_pMaterial;

    if (bTwoPass && !g_bForceLowShader) {
        if ((pNode->m_nFlags & 0x800) == 0) {
            g_pEnvShaderHiDefault->Bind();
        } else {
            if (_stricmp(pMat->m_pDiffuseTex->GetName(), "N_Hui01") == 0) {
                bDisableLight = true;
            }
            g_pEnvShaderHiFlagged->Bind();
        }
        g_pRenderer->m_nField4BC = 2;
    } else {
        SetGlState8(1);
        if (pNode->m_pSkin->m_nField38 == -1) {
            g_pEnvShaderLoSpecial->Bind();
        } else if ((pNode->m_nFlags & 0x800) == 0) {
            g_pEnvShaderLoDefault->Bind();
        } else {
            g_pEnvShaderLoFlagged->Bind();
        }
        SetDx9VSConst(0x10, 0.0f, 2.0f, 3.0f, 1.0f);
        SetDx9VSConst(0x11, 0.0f, 0.0f, 0.0f, 0.5f);
        g_pRenderer->m_nField4BC = 1;
    }

    g_pRenderer->m_nField4B8 = 0xa;
    if (IsAltRenderMode()) {
        int32_t nTexType = pMat->m_pDiffuseTex->GetTextureType();
        if (nTexType != 7 && nTexType != 8) {
            RenderMeshGeometry(pMesh);
            return;
        }
    }

    g_bTintMaskState = 0;
    if ((pNode->m_nFlags & 0x800) == 0) {
        SetupTextureStage(0x17, 1, pMat->m_pDiffuseTex, pMat->m_pEnvTex, pMat->m_pBumpTex, g_pRenderer->m_nField474);
    } else {
        SetupTextureStage(0x18, 1, pMat->m_pDiffuseTex, pMat->m_pEnvTex, pMat->m_pBumpTex, g_pRenderer->m_nField474);
    }

    float fAlpha = pMesh->m_fAlpha;
    if (pMesh->m_pLight) {
        fAlpha = pMesh->m_pLight->UpdateLightState() * fAlpha;
    }
    g_aEnvPsConst0[3] = fAlpha;

    g_aEnvPsConst1[0] = (pMat->m_fField24 - 0.5f) * 2.0f;
    g_aEnvPsConst1[1] = (pMat->m_fField28 - 0.5f) * 2.0f;
    g_aEnvPsConst1[2] = (pMat->m_fField2C - 0.5f) * 2.0f;
    g_aEnvPsConst1[3] = pMat->m_fField0C;

    if (!pMesh->m_pLight || bDisableLight) {
        SetDx9VSConst(6, 0.0f, 0.0f, 0.0f, 0.0f);
        SetDx9VSConst(7, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    g_pD3DDevice->SetPixelShaderConstantF(0, g_aEnvPsConst0, 1);
    g_pD3DDevice->SetPixelShaderConstantF(1, g_aEnvPsConst1, 1);
    SetupEnvMapMatrix(pMat->m_pEnvTex, 1);
    RenderMeshGeometry(pMesh);
    SetupTextureStage(0x17, 0, 0, 0, 0, 0);

    CTexture* pEnvTex = pMat->m_pEnvTex;
    if (HasCubeMapSupport() && pEnvTex->IsCubeMap()) {
        g_nActiveTexStage = 1;
        g_nMatrixMode = 3;
        LoadIdentityMatrix();
        ApplyMatrixMode(3);
        g_nMatrixMode = 2;
        g_nActiveTexStage = 0;
    }

    SetGlState8(0);
    g_bTintMaskState = 1;
}
