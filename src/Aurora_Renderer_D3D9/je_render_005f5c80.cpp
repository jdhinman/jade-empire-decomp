// Function: je_render_005f5c80
// Address:  0x005f5c80 (825 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:41:08.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5c80
/*
 * Notes:
 * RenderLightmappedMesh (VA 0x005f5c80, 825 B, __cdecl) executes the D3D9 lightmapped / vertex-lit diffuse material render pass for a CAuroraRenderMesh. Called from CAuroraRenderMesh::Render (0x005fbbb0), it falls back directly to RenderMeshGeometry (0x005f5c20) if g_pRenderer (0x0079e124) is null.
 * 
 * Pass Pipeline:
 * 1. Material & alpha: resolves pMat via pMesh->m_pMaterial ? pMesh->m_pMaterial : pNode->m_pMaterial (+0x70 / +0xf4), resolves diffuse texture pTex from pMat->m_pDiffuseTex (+0x3c) or GetNullTexture() (0x0059cb30), queries pMesh->IsTwoPassShader() (vtable +0x6c), and scales fAlpha = pMesh->m_fAlpha (+0x6c) by pMesh->m_pLight->UpdateLightState() (vtable +0x240) when a dynamic light is attached.
 * 2. Shader selection & level-12 workaround: selects the high shader (0x0076f948, m_nField4BC=2, c17.w=fAlpha via 0x005e51a0) when two-pass is enabled and !g_bForceLowShader (0x0076ea62); otherwise enables GlState 8 (Dx9_State.h:111, g_aGlStateMap[8] at 0x00708cf4 with fallback 0x0076f788), checks vertex-lit flag 0x40 on pNode->m_nFlagsB8 (+0xb8) — applying a hardcoded workaround calling SetRenderFlag(0x16, 2) (0x004a33d0) when diffuse texture name matches 'L12_misc01' (_stricmp) and pMat->m_fField24 == 0.5f — and binds either the lightmap shader (0x0076f984) or vertex-lit shader (0x0076f988) with m_nField4BC=1.
 * 3. Stages & pixel constants: uploads c14=(m_fField74, 0, 0, 0) via SetVertexShaderConstantF, sets m_nField4B8=8, selects texture stage 0x10/0x0f/0x11/0x0d based on pTex->HasAlpha() (+0x34) and vertex-lit bit 0x40 (binding m_pLightMap at +0x78 and PushTexClamp(0) under g_bTexClampLock 0x0076f88c when lightmapped), uploads 2 pixel-shader constant registers (diffuse color + m_nField04 or 0.5 grey fallback, plus fAlpha in c1.w), draws geometry, unbinds stage, pops tex clamp (0x005c88f0), and clears GlState 8.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* a, const char* b);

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

class CTexture {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual uint8_t HasAlpha();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual const char* GetName();
};

class CLightObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual float UpdateLightState();
};

struct CMaterial {
    uint32_t m_nField00;
    int32_t m_nField04;
    uint8_t m_pad08[0x1c];
    float m_fField24;
    float m_fField28;
    float m_fField2C;
    uint8_t m_pad30[0x0c];
    CTexture* m_pDiffuseTex; // +0x3c
};

struct CMeshNode {
    uint8_t m_pad00[0xb8];
    uint8_t m_nFlagsB8;
    uint8_t m_padB9[0x3b];
    CMaterial* m_pMaterial; // +0xf4
};

class CAuroraRenderMesh {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual int32_t IsTwoPassShader();
    CMeshNode* m_pNode;       // +0x04
    uint8_t m_pad08[0x30];
    CLightObject* m_pLight;   // +0x38
    uint8_t m_pad3c[0x30];
    float m_fAlpha;           // +0x6c
    CMaterial* m_pMaterial;   // +0x70
    float m_fField74;         // +0x74
    CTexture* m_pLightMap;    // +0x78
};

struct CAuroraRenderer {
    uint8_t m_pad00[0x4b8];
    uint32_t m_nField4B8;
    uint32_t m_nField4BC;
};

struct CShaderObject {
    void Bind();
};

extern CAuroraRenderer* g_pRenderer;
extern uint8_t g_bForceLowShader;
extern CShaderObject* g_pLightMapShaderHi;
extern CShaderObject* g_pLightMapShaderLo;
extern CShaderObject* g_pVertexLitShaderLo;
extern uint8_t g_bGlState8Fallback;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;
extern uint32_t g_bTexClampLock;

void __cdecl RenderMeshGeometry(CAuroraRenderMesh* pMesh);
CTexture* __cdecl GetNullTexture();
void __cdecl SetVertexShaderConst4f(int32_t nReg, float x, float y, float z, float w);
void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
void __cdecl SetRenderFlag(int32_t nFlag, int32_t nVal);
void __cdecl PushTexClamp(int32_t nStage);
void __cdecl PopTexClamp(int32_t nStage);
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, CTexture* pTex0, CTexture* pTex1, uint32_t c, uint32_t d);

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

void __cdecl RenderLightmappedMesh(CAuroraRenderMesh* pMesh) {
    if (!g_pRenderer) {
        RenderMeshGeometry(pMesh);
        return;
    }
    CMeshNode* pNode = pMesh->m_pNode;
    CMaterial* pMat = pMesh->m_pMaterial ? pMesh->m_pMaterial : pNode->m_pMaterial;
    CTexture* pTex = pMat ? pMat->m_pDiffuseTex : GetNullTexture();

    int32_t bTwoPass = pMesh->IsTwoPassShader();
    float fAlpha = pMesh->m_fAlpha;
    if (pMesh->m_pLight) {
        fAlpha = pMesh->m_pLight->UpdateLightState() * fAlpha;
    }

    if (bTwoPass && !g_bForceLowShader) {
        g_pLightMapShaderHi->Bind();
        SetVertexShaderConst4f(0x11, 0.0f, 0.0f, 0.0f, fAlpha);
        g_pRenderer->m_nField4BC = 2;
    } else {
        SetGlState8(1);
        if ((pNode->m_nFlagsB8 & 0x40) == 0) {
            if (_stricmp(pTex->GetName(), "L12_misc01") == 0 && pMat->m_fField24 == 0.5f) {
                SetRenderFlag(0x16, 2);
            }
            g_pLightMapShaderLo->Bind();
        } else {
            g_pVertexLitShaderLo->Bind();
        }
        g_pRenderer->m_nField4BC = 1;
    }

    float vConst[4];
    vConst[0] = pMesh->m_fField74;
    vConst[1] = 0.0f;
    vConst[2] = 0.0f;
    vConst[3] = 0.0f;
    g_pD3DDevice->SetVertexShaderConstantF(0xe, vConst, 1);

    g_pRenderer->m_nField4B8 = 8;

    int32_t nStage;
    CTexture* pLightMap;
    if (pTex->HasAlpha()) {
        if (pNode->m_nFlagsB8 & 0x40) {
            nStage = 0x10;
            pLightMap = 0;
        } else {
            nStage = 0xf;
            pLightMap = pMesh->m_pLightMap;
            if (!pLightMap) {
                pLightMap = GetNullTexture();
            }
            g_bTexClampLock = 1;
            PushTexClamp(0);
            g_bTexClampLock = 0;
        }
    } else {
        if (pNode->m_nFlagsB8 & 0x40) {
            nStage = 0x11;
            pLightMap = 0;
        } else {
            nStage = 0xd;
            pLightMap = pMesh->m_pLightMap;
            if (!pLightMap) {
                pLightMap = GetNullTexture();
            }
            g_bTexClampLock = 1;
            PushTexClamp(0);
            g_bTexClampLock = 0;
        }
    }

    SetupTextureStage(nStage, 1, pTex, pLightMap, 0, 0);

    float psConst[8];
    psConst[0] = 0.0f;
    psConst[1] = 0.0f;
    psConst[2] = 0.0f;
    psConst[3] = 0.0f;
    psConst[4] = 0.0f;
    psConst[5] = 0.0f;
    psConst[6] = 0.0f;
    psConst[7] = 0.0f;
    if (pMat) {
        psConst[0] = pMat->m_fField24;
        psConst[1] = pMat->m_fField28;
        psConst[2] = pMat->m_fField2C;
        psConst[3] = (float)pMat->m_nField04;
    } else {
        psConst[0] = 0.5f;
        psConst[1] = 0.5f;
        psConst[2] = 0.5f;
        psConst[3] = 0.0f;
    }
    psConst[7] = fAlpha;
    g_pD3DDevice->SetPixelShaderConstantF(0, psConst, 2);

    RenderMeshGeometry(pMesh);
    SetupTextureStage(nStage, 0, 0, 0, 0, 0);

    g_bTexClampLock = 1;
    PopTexClamp(0);
    g_bTexClampLock = 0;

    SetGlState8(0);
}
