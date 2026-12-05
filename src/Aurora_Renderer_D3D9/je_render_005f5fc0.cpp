// Function: je_render_005f5fc0
// Address:  0x005f5fc0 (748 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:55:09.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5fc0
/*
 * Notes:
 * RenderBumpedSpecMesh (0x005f5fc0) is the Direct3D 9 bumped specular diffuse mesh rendering pass in Aurora_Renderer_D3D9.cpp. If g_pRenderer is null, it falls back directly to RenderMeshGeometry and returns. Otherwise it queries IsTwoPassShader() (+0x6c) and IsSkinnedMesh() (+0x68), resolves the active material from the mesh override (+0x70) or owning scene node (+0xf4), and validates that the material and its diffuse (+0x3c), specular (+0x40), and bump (+0x44) textures are all valid via CTexture::IsInvalid() (vtable +0x34); if any check fails, it falls back to RenderMeshGeometry and returns. When two-pass shading is enabled and g_bForceLowShader is clear, it branches on node flag 0x800 (+0xb8) to bind the high-detail shader and sets renderer +0x4bc=2. Otherwise it enables render state slot 8 via Dx9_State.h line 111 and selects among four single-pass shaders by skinning flag and node flag 0x800 (early-returning without drawing if an unskinned non-0x800 node has skin info +0x18 != 8), setting +0x4bc=1. It uploads vertex shader constant c17=(0, 2.0, 0.5, 1.0) via SetVSConst4f, sets pass ID 0xe at renderer +0x4b8, temporarily clears tint-mask state while binding texture stage preset 5 across diffuse, specular, bump, and renderer flag +0x474, modulates mesh alpha by UpdateLightState() if a light is attached, remaps material tint RGB (+0x24/+0x28/+0x2c) via (x - 0.5f) * 2.0f with alpha into pixel shader constant c1 via SetPSConstFv, zeroes vertex shader light registers c6 and c7 when unlit, draws the mesh, tears down stage 5, and restores render state slot 8.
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
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual bool IsInvalid(); // +0x34
};

struct CMaterial {
    uint8_t m_pad00[0x24];
    float m_fField24;         // +0x24
    float m_fField28;         // +0x28
    float m_fField2C;         // +0x2c
    uint8_t m_pad30[0x0c];
    CTexture* m_pDiffuseTex;  // +0x3c
    CTexture* m_pSpecTex;     // +0x40
    CTexture* m_pBumpTex;     // +0x44
};

struct CNodeSkinInfo {
    uint8_t m_pad00[0x18];
    int32_t m_nField18;       // +0x18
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
    virtual void v24(); virtual void v25();
    virtual int32_t IsSkinnedMesh();   // +0x68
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
extern CShaderObject* g_pBumpShaderHiDefault;
extern CShaderObject* g_pBumpShaderHiFlagged;
extern CShaderObject* g_pBumpShaderLoSkinDefault;
extern CShaderObject* g_pBumpShaderLoSkinFlagged;
extern CShaderObject* g_pBumpShaderLoStaticDefault;
extern CShaderObject* g_pBumpShaderLoStaticFlagged;
extern uint8_t g_bGlState8Fallback;
extern uint8_t g_bTintMaskState;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;

void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
void __cdecl SetVSConst4f(uint32_t nReg, float x, float y, float z, float w);
void __cdecl SetPSConstFv(uint32_t nReg, const float* pData, uint32_t nCount);
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, CTexture* pTex0, CTexture* pTex1, CTexture* pTex2, uint32_t nFlag);
void __cdecl RenderMeshGeometry(CAuroraRenderMesh* pMesh);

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

void __cdecl RenderBumpedSpecMesh(CAuroraRenderMesh* pMesh) {
    if (!g_pRenderer) {
        RenderMeshGeometry(pMesh);
        return;
    }

    int32_t bTwoPass = pMesh->IsTwoPassShader();
    int32_t bSkinned = pMesh->IsSkinnedMesh();
    CMeshNode* pNode = pMesh->m_pNode;
    CMaterial* pMat = pMesh->m_pMaterial ? pMesh->m_pMaterial : pNode->m_pMaterial;
    if (!pMat || pMat->m_pDiffuseTex->IsInvalid() || pMat->m_pSpecTex->IsInvalid() || pMat->m_pBumpTex->IsInvalid()) {
        RenderMeshGeometry(pMesh);
        return;
    }

    if (bTwoPass && !g_bForceLowShader) {
        if ((pNode->m_nFlags & 0x800) == 0) {
            g_pBumpShaderHiDefault->Bind();
        } else {
            g_pBumpShaderHiFlagged->Bind();
        }
        g_pRenderer->m_nField4BC = 2;
    } else {
        SetGlState8(1);
        if (bSkinned) {
            if ((pNode->m_nFlags & 0x800) == 0) {
                g_pBumpShaderLoSkinDefault->Bind();
            } else {
                g_pBumpShaderLoSkinFlagged->Bind();
            }
        } else {
            if ((pNode->m_nFlags & 0x800) == 0) {
                if (pNode->m_pSkin->m_nField18 != 8) {
                    return;
                }
                g_pBumpShaderLoStaticDefault->Bind();
            } else {
                g_pBumpShaderLoStaticFlagged->Bind();
            }
        }
        g_pRenderer->m_nField4BC = 1;
    }

    SetVSConst4f(0x11, 0.0f, 2.0f, 0.5f, 1.0f);
    g_pRenderer->m_nField4B8 = 0xe;

    g_bTintMaskState = 0;
    SetupTextureStage(5, 1, pMat->m_pDiffuseTex, pMat->m_pSpecTex, pMat->m_pBumpTex, g_pRenderer->m_nField474);
    g_bTintMaskState = 1;

    float fAlpha = pMesh->m_fAlpha;
    if (pMesh->m_pLight) {
        fAlpha = pMesh->m_pLight->UpdateLightState() * fAlpha;
    }

    float psConst[4];
    psConst[0] = 0.0f;
    psConst[1] = 0.0f;
    psConst[2] = 0.0f;
    psConst[3] = 0.0f;
    psConst[0] = (pMat->m_fField24 - 0.5f) * 2.0f;
    psConst[1] = (pMat->m_fField28 - 0.5f) * 2.0f;
    psConst[2] = (pMat->m_fField2C - 0.5f) * 2.0f;
    psConst[3] = fAlpha;
    SetPSConstFv(1, psConst, 1);

    if (!pMesh->m_pLight) {
        SetVSConst4f(6, 0.0f, 0.0f, 0.0f, 0.0f);
        SetVSConst4f(7, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    RenderMeshGeometry(pMesh);
    SetupTextureStage(5, 0, 0, 0, 0, 0);
    SetGlState8(0);
}
