// Function: je_render_005f9dc0
// Address:  0x005f9dc0 (689 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T01:25:50.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9dc0
/*
 * Notes:
 * CAuroraRenderMesh::ApplyMaterialShaderConstants (0x005f9dc0) prepares and uploads per-mesh diffuse, specular, emissive/ambient, and alpha material parameters in Aurora_Renderer_D3D9.cpp. It initializes default white specular and diffuse colors (1, 1, 1), modulates m_fAlpha (+0x6c) by m_pLight->UpdateLightState() (vtable +0x240) when a light object (+0x38) is attached, and copies m_vEmissive (+0x5c). It determines whether scene ambient lighting applies from m_pLight->IsAmbientForced() (+0x234), bit 11 of m_pLight->m_pNodeData->m_bNoAmbient (+0x44 -> +0x50, extracted via 16-bit shift to uint8_t), and IsAmbientDisabled() (+0x238). After resolving the active material from m_pMaterial (+0x70) or m_pNode->m_pMaterial (+0x04 -> +0xf4), it disables D3D fog render state slot 1 (D3DRS_FOGENABLE=0x1c via Dx9_State.h line 111) when m_bEnableFog (+0x68) is clear. If a material is present, it binds it, updates diffuse from +0x30 and emissive from +0x5c, and applies light modulation via ApplyLightColor; otherwise it calls SetTexCoordGen(0, 1). When vertex shader materials are enabled (UseVertexShaderMaterial), it optionally adds MulVec3(g_pRenderer->m_vAmbient, vDiff) to emissive and uploads vertex shader constants c93 (emissive+ambient, alpha), c94 (specular, alpha), and c95 (diffuse, alpha); otherwise it submits diffuse, specular, and emissive through the fixed-function material path.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __forceinline void operator+=(const CVector& o) { x += o.x; y += o.y; z += o.z; }
};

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
};

struct CDx9Context {
    uint8_t pad00[0x5e8];
    ID3D9Device* m_pDevice;
};

struct CLightNodeData {
    uint8_t m_pad00[0x50];
    uint16_t m_nPadBits : 11;
    uint16_t m_bNoAmbient : 1; // +0x50 bit 11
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
    virtual void v140();
    virtual bool IsAmbientForced();   // +0x234 (slot 141)
    virtual bool IsAmbientDisabled(); // +0x238 (slot 142)
    virtual void v143();
    virtual float UpdateLightState(); // +0x240 (slot 144)

    uint8_t m_pad04[0x40];
    CLightNodeData* m_pNodeData; // +0x44
};

struct CMaterial {
    uint8_t m_pad00[0x30];
    CVector m_vDiffuse; // +0x30
    void BindMaterial();
};

struct CMeshNode {
    uint8_t m_pad00[0xf4];
    CMaterial* m_pMaterial; // +0xf4
};

struct CAuroraRenderer {
    uint8_t m_pad00[0x44c];
    CVector m_vAmbient; // +0x44c
};

extern CAuroraRenderer* g_pRenderer;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;

void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
void __cdecl SetTexCoordGen(int32_t nStage, int32_t nMode);
void __cdecl ApplyLightColor(CLightObject* pLight, CVector* pEmissive, float* pfAlpha);
int32_t __cdecl UseVertexShaderMaterial();
CVector __cdecl MulVec3(const CVector& a, const CVector& b);
void __cdecl SetFixedFuncMaterialColor(const CVector* pColor, const float* pfAlpha);

static __forceinline void SetGlState1(uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[1];
    if (nState != 0x7fffffff) {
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

class CAuroraRenderMesh {
public:
    uint8_t m_pad00[0x04];
    CMeshNode* m_pNode;       // +0x04
    uint8_t m_pad08[0x30];
    CLightObject* m_pLight;   // +0x38
    uint8_t m_pad3c[0x20];
    CVector m_vEmissive;      // +0x5c
    uint8_t m_bEnableFog;     // +0x68
    uint8_t m_pad69[0x03];
    float m_fAlpha;           // +0x6c
    CMaterial* m_pMaterial;   // +0x70

    void ApplyMaterialShaderConstants();
};

void CAuroraRenderMesh::ApplyMaterialShaderConstants() {
    CVector vSpec(1.0f, 1.0f, 1.0f);
    CVector vDiff(1.0f, 1.0f, 1.0f);
    float fAlpha = m_fAlpha;
    CMeshNode* pNode = m_pNode;

    if (m_pLight) {
        fAlpha = m_pLight->UpdateLightState() * fAlpha;
    }

    CVector vEmissive = m_vEmissive;
    bool bUseAmbient = false;
    if (m_pLight && (m_pLight->IsAmbientForced() || (!((uint8_t)m_pLight->m_pNodeData->m_bNoAmbient) && !m_pLight->IsAmbientDisabled()))) {
        bUseAmbient = true;
    }

    CMaterial* pMat = m_pMaterial;
    if (!pMat) {
        pMat = pNode->m_pMaterial;
    }
    if (!m_bEnableFog) {
        SetGlState1(0);
    }

    if (pMat) {
        pMat->BindMaterial();
        vDiff = pMat->m_vDiffuse;
        vEmissive = m_vEmissive;
        if (m_pLight) {
            ApplyLightColor(m_pLight, &vEmissive, &fAlpha);
        }
    } else {
        SetTexCoordGen(0, 1);
    }

    if (UseVertexShaderMaterial()) {
        CVector vOut = vEmissive;
        if (g_pRenderer && bUseAmbient) {
            vOut += MulVec3(g_pRenderer->m_vAmbient, vDiff);
        }
        SetDx9VSConst(0x5d, vOut.x, vOut.y, vOut.z, fAlpha);
        SetDx9VSConst(0x5e, vSpec.x, vSpec.y, vSpec.z, fAlpha);
        SetDx9VSConst(0x5f, vDiff.x, vDiff.y, vDiff.z, fAlpha);
    } else {
        SetFixedFuncMaterialColor(&vDiff, &fAlpha);
        SetFixedFuncMaterialColor(&vSpec, &fAlpha);
        SetFixedFuncMaterialColor(&vEmissive, &fAlpha);
    }
}
