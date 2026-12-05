// Function: je_render_005fb7d0
// Address:  0x005fb7d0 (991 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:49:25.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb7d0
/*
 * Notes:
 * RenderBumpedSunlitMesh (0x005fb7d0) is the Direct3D 9 bumped specular/lightmapped directional-sunlight mesh pass in Aurora_Renderer_D3D9.cpp. It first checks whether g_pRenderer or g_pRenderer->m_pScene (+0x440) is null and invokes RenderMeshGeometry(pMesh) without returning before proceeding to resolve the effective material from the mesh override or owning scene node (+0xf4). It enables render state slot 8 via Dx9_State.h line 111, binds either the default or node-flag-0x40 shader variant, sets renderer pass flags +0x4bc=1 and +0x4b8=0xf, and uploads vertex shader constants c14=(m_fField74, 0, 0, 0) and c17=(0, 2.0, 0.5, 1.0). The pass then scans the active scene light array (m_pScene->m_ppLights at +0xa8, count at +0xb0) for the first light with flag bit 1 set at +0x74 (falling back to ppLights[0] when present), uploading that light direction (+0x98/+0x9c/+0xa0) to vertex shader register c18 and setting selection weights in c19: (1,0,0,0) for a flagged primary light, (1,1,0,0) for fallback light 0, or (0,0,0,0) when no scene lights exist. Depending on node flag 0x40, it either enables texture stage 3 and configures texture stage preset 6 with diffuse (+0x3c), specular (+0x40), bump (+0x44), and mesh lightmap (+0x78), or configures preset 7 without a lightmap. It modulates mesh alpha by UpdateLightState() if a light object is attached, remaps material tint RGB (+0x24/+0x28/+0x2c) via (x - 0.5f) * 2.0f into pixel shader register c1, executes the inlined RenderMeshGeometry draw sequence (toggling texture stage state when node sort mode +0xee < 1 and incrementing the draw counter), disables the active texture stage preset and stage 3, and restores render state slot 8.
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

struct CSceneLight {
    uint8_t m_pad00[0x74];
    uint8_t m_nFlags74;       // +0x74
    uint8_t m_pad75[0x23];
    float m_fDirX;            // +0x98
    float m_fDirY;            // +0x9c
    float m_fDirZ;            // +0xa0
};

struct CSceneContext {
    uint8_t m_pad00[0xa8];
    CSceneLight** m_ppLights; // +0xa8
    uint8_t m_padac[0x04];
    int32_t m_nLightCount;    // +0xb0
};

struct CMaterial {
    uint8_t m_pad00[0x24];
    float m_fField24;         // +0x24
    float m_fField28;         // +0x28
    float m_fField2C;         // +0x2c
    uint8_t m_pad30[0x0c];
    uint32_t m_pDiffuseTex;   // +0x3c
    uint32_t m_pSpecTex;      // +0x40
    uint32_t m_pBumpTex;      // +0x44
};

struct CMeshNode {
    uint8_t m_pad00[0xb8];
    uint32_t m_nFlags;        // +0xb8
    uint8_t m_padbc[0x32];
    int16_t m_nSortModeEE;    // +0xee
    uint8_t m_padf0[0x04];
    CMaterial* m_pMaterial;   // +0xf4
};

class CAuroraRenderMesh {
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
    virtual void v52(); virtual void v53(); virtual void v54();
    virtual void DrawPrimitives(); // +0xdc
    CMeshNode* m_pNode;       // +0x04
    uint8_t m_pad08[0x30];
    CLightObject* m_pLight;   // +0x38
    uint8_t m_pad3c[0x30];
    float m_fAlpha;           // +0x6c
    CMaterial* m_pMaterial;   // +0x70
    float m_fField74;         // +0x74
    uint32_t m_pLightmapTex;  // +0x78
};

struct CAuroraRenderer {
    uint8_t m_pad00[0x440];
    CSceneContext* m_pScene;  // +0x440
    uint8_t m_pad444[0x74];
    uint32_t m_nField4B8;     // +0x4b8
    uint32_t m_nField4BC;     // +0x4bc
};

struct CShaderObject {
    void Bind();
};

extern CAuroraRenderer* g_pRenderer;
extern CShaderObject* g_pBumpSpecShaderDefault;
extern CShaderObject* g_pBumpSpecShaderFlagged;
extern uint8_t g_bGlState8Fallback;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;
extern uint32_t g_nActiveTexStage;
extern int32_t g_bRenderGeometryEnabled;
extern uint32_t g_nRenderDrawCount;

void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
void __cdecl RenderMeshGeometry(CAuroraRenderMesh* pMesh);
void __cdecl EnableTexStageState(int32_t nMode);
void __cdecl DisableTexStageState(int32_t nMode);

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

void __cdecl RenderBumpedSunlitMesh(CAuroraRenderMesh* pMesh) {
    if (!g_pRenderer || !g_pRenderer->m_pScene) {
        RenderMeshGeometry(pMesh);
    }

    CMeshNode* pNode = pMesh->m_pNode;
    CMaterial* pMat = pMesh->m_pMaterial ? pMesh->m_pMaterial : pNode->m_pMaterial;

    SetGlState8(1);
    if ((pNode->m_nFlags & 0x40) == 0) {
        g_pBumpSpecShaderDefault->Bind();
    } else {
        g_pBumpSpecShaderFlagged->Bind();
    }

    g_pRenderer->m_nField4BC = 1;
    SetDx9VSConst(0x0e, pMesh->m_fField74, 0.0f, 0.0f, 0.0f);
    SetDx9VSConst(0x11, 0.0f, 2.0f, 0.5f, 1.0f);
    g_pRenderer->m_nField4B8 = 0xf;

    CSceneContext* pScene = g_pRenderer->m_pScene;
    CSceneLight** ppLights = pScene->m_ppLights;
    int32_t nCount = pScene->m_nLightCount;
    CSceneLight* pFallback = 0;
    if (nCount > 0) {
        pFallback = ppLights[0];
    }
    CSceneLight* pPrimary = 0;
    for (int32_t i = 0; i < nCount; ++i) {
        if (ppLights[i]->m_nFlags74 & 1) {
            pPrimary = ppLights[i];
            break;
        }
    }

    if (pPrimary) {
        SetDx9VSConst(0x12, pPrimary->m_fDirX, pPrimary->m_fDirY, pPrimary->m_fDirZ, 0.0f);
        SetDx9VSConst(0x13, 1.0f, 0.0f, 0.0f, 0.0f);
    } else if (pFallback) {
        SetDx9VSConst(0x12, pFallback->m_fDirX, pFallback->m_fDirY, pFallback->m_fDirZ, 0.0f);
        SetDx9VSConst(0x13, 1.0f, 1.0f, 0.0f, 0.0f);
    } else {
        SetDx9VSConst(0x13, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    int32_t nStage;
    if ((pNode->m_nFlags & 0x40) == 0) {
        g_nActiveTexStage = 3;
        EnableTexStageState(0);
        nStage = 6;
        SetupTextureStage(6, 1, pMat->m_pDiffuseTex, pMat->m_pSpecTex, pMat->m_pBumpTex, pMesh->m_pLightmapTex);
    } else {
        nStage = 7;
        SetupTextureStage(7, 1, pMat->m_pDiffuseTex, pMat->m_pSpecTex, pMat->m_pBumpTex, 0);
    }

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
    g_pD3DDevice->SetPixelShaderConstantF(1, psConst, 1);

    if (g_bRenderGeometryEnabled) {
        ++g_nRenderDrawCount;
        CMeshNode* pDrawNode = pMesh->m_pNode;
        if (pDrawNode->m_nSortModeEE < 1) {
            DisableTexStageState(0);
        }
        pMesh->DrawPrimitives();
        if (pDrawNode->m_nSortModeEE < 1) {
            EnableTexStageState(0);
        }
    }

    SetupTextureStage(nStage, 0, 0, 0, 0, 0);
    g_nActiveTexStage = 3;
    DisableTexStageState(0);
    g_nActiveTexStage = 0;
    SetGlState8(0);
}
