// Function: je_render_005f0540
// Address:  0x005f0540 (2225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:33:57.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f0540
/*
 * Notes:
 * CAuroraOceanRenderer::RenderOcean renders the Jade Empire animated ocean mesh. It computes camera pitch/yaw from g_pCamera, culls out-of-frustum pitch angles, binds default or alt ocean vertex shader, uploads 20 wave parameters and rotation/fade constants to vertex shader constant registers 0x0f-0x28 and 0x5d-0x5f, computes visible grid row start/end indices from min/max view angles, and issues DrawIndexedStrip after configuring D3D9 render states and texture stages.
 */

#include "je_common.h"
#include <math.h>

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuat {
    float w, x, y, z;
};

struct CMatrix3x3 {
    float m[3][3];
    void SetColumns(CVector c0, CVector c1, CVector c2);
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
    virtual long __stdcall SetTexture(unsigned int stage, void* pTexture);
};

struct CDx9Context {
    uint8_t pad00[0x5e8];
    ID3D9Device* m_pDevice;
};

class CCameraTransform {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void GetForwardVector(CVector* pOut); // +0x34

    uint8_t m_pad04[0x78];
    CVector m_vPos;           // +0x7c
    CQuat m_qRot;             // +0x88
    uint8_t m_pad98[0x208];
    float m_fFov;             // +0x2a0
};

struct CWaterMaterial {
    uint8_t m_pad00[0x4c];
    uint32_t m_pTex4C;        // +0x4c
    uint32_t m_pTex50;        // +0x50
};

struct CShaderObject {
    void Bind();
};

struct CAuroraRendererState {
    uint8_t m_pad00[0x28];
    uint32_t m_nField28;      // +0x28
};

extern CCameraTransform* g_pCamera;
extern CAuroraRendererState* g_pRenderer;
extern int32_t g_bOceanWireframe;
extern int32_t g_bOceanAltShader;
extern CShaderObject* g_pOceanShaderDefault;
extern CShaderObject* g_pOceanShaderAlt;
extern float g_fFrameDelta;
static float g_fOceanTime = 0.0f;
extern uint8_t g_bGlState8Fallback;
extern unsigned int g_aGlStateMap[];
extern unsigned int g_aRenderStateCache[];
extern CDx9Context* g_pDx9Context;
extern ID3D9Device* g_pD3DDevice;
extern uint32_t g_nActiveTexStage;

float __cdecl GetQuatPitchDeg(const CQuat* pQuat);
void __cdecl SetPolygonMode(int32_t nFace, int32_t nMode);
void __cdecl CheckDxResult(long hr, const char* szFile, int nLine);
void __cdecl SetTexCoordGen(int32_t nStage, int32_t nMode);
void __cdecl ClearTextureBinding(uint32_t nStage, uint32_t nVal);
void __cdecl SetCullFlip(int32_t bFlip);
void __cdecl SetVSConst4f(uint32_t nReg, float x, float y, float z, float w);
void __cdecl SetDepthOrBlendState(int32_t nMode, uint32_t nVal);
void __cdecl SetupTextureStage(int32_t nStage, int32_t bEnable, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
void __cdecl DrawIndexedStrip(int32_t nPrimType, uint32_t pMesh, int32_t nCount, int32_t nStart);
void __cdecl SetFallbackCullMode(int32_t nKey, int32_t nVal);

static __forceinline void SetGlState(int32_t nCap, uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[nCap];
    if (nState != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

static __forceinline void SetGlState2(uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[2];
    if (nState == 0x7fffffff) {
        SetFallbackCullMode(0x16, 2);
    } else {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

static __forceinline void SetGlState3(uint32_t nValue) {
    unsigned int nState = g_aGlStateMap[3];
    if (nState == 0x7fffffff) {
        if (!nValue) {
            g_pD3DDevice->SetTexture(g_nActiveTexStage, 0);
            ClearTextureBinding(g_nActiveTexStage, 0);
        }
    } else {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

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

class CAuroraOceanRenderer {
public:
    uint8_t m_pad00[0x320];
    float m_aWaveParams[20];
    float m_fField370;
    float m_fField374;
    CWaterMaterial* m_pWaterMat;
    float m_fNearFade;
    float m_fFarFade;
    float m_fWaterHeight;
    float m_fField388;
    float m_fField38C;
    float m_fField390;
    float m_fField394;
    float m_fField398;
    float m_fField39C;
    float m_fField3A0;
    float m_fField3A4;
    uint8_t m_pad3a8[0x04];
    uint8_t m_bOceanEnabled;
    uint8_t m_pad3ad[0x03];
    int32_t m_nGridRows;
    int32_t m_nGridCols;
    uint32_t m_pOceanMesh;
    uint8_t m_pad3bc[0x04];
    uint8_t m_bOceanDirty;
    uint8_t m_pad3c1[0xef];
    float m_fWaveSpeed;

    void RebuildOceanMesh();
    void RenderOcean();
};

void CAuroraOceanRenderer::RenderOcean() {
    if (!m_bOceanEnabled) {
        return;
    }

    float fPitch = GetQuatPitchDeg(&g_pCamera->m_qRot);
    CVector vForward;
    g_pCamera->GetForwardVector(&vForward);

    float fAngle = ((vForward.z < 0.0f) ? (fPitch - 90.0f) : (90.0f - fPitch)) * 0.01745329238f;

    if (g_pCamera->m_vPos.z < m_fWaterHeight) {
        fAngle = -fAngle;
    }

    float fHalfFov = g_pCamera->m_fFov * 0.008726646192f;
    float fMaxAngle = fHalfFov + fAngle;
    if (fMaxAngle < -1.570796371f) {
        return;
    }
    float fMinAngle = fAngle - fHalfFov;
    if (fMinAngle > 0.0f) {
        return;
    }

    if (m_bOceanDirty) {
        RebuildOceanMesh();
    }

    if (g_bOceanWireframe) {
        SetPolygonMode(0, 1);
    } else {
        SetPolygonMode(0, 2);
    }
    SetGlState(4, 0);
    SetTexCoordGen(1, 0);
    SetGlState3(0);
    SetGlState8(1);
    SetGlState(0, 0);

    if (!g_bOceanAltShader) {
        g_pOceanShaderDefault->Bind();
    } else {
        g_pOceanShaderAlt->Bind();
    }

    float fSideSign = 1.0f;
    if (g_pCamera->m_vPos.z < m_fWaterHeight) {
        fSideSign = -1.0f;
        SetCullFlip(1);
    } else {
        SetCullFlip(0);
    }

    float fYaw = (float)atan2(-vForward.x, vForward.y);
    CMatrix3x3 mRot;
    mRot.SetColumns(
        CVector((float)cos(fYaw), (float)sin(fYaw), 0.0f),
        CVector(-(float)sin(fYaw), (float)cos(fYaw), 0.0f),
        CVector(0.0f, 0.0f, 1.0f)
    );

    g_fOceanTime += g_fFrameDelta * m_fWaveSpeed;

    SetVSConst4f(0x14, g_pCamera->m_vPos.x, g_pCamera->m_vPos.y, g_pCamera->m_vPos.z, 1.0f);
    SetVSConst4f(0x16, 0.0f, 0.0f, 1.0f, -m_fWaterHeight);
    SetVSConst4f(0x0f, 1.0f, 1.0f, 0.0f, m_fField38C);
    SetVSConst4f(0x5d, 0.0f, 0.0f, 0.0f, 1.0f);
    SetVSConst4f(0x5e, 1.0f, 1.0f, 1.0f, 1.0f);
    SetVSConst4f(0x5f, 1.0f, 1.0f, 1.0f, 1.0f);
    SetVSConst4f(0x19, 0.0f, 0.5f, 1.0f, 2.0f);
    SetVSConst4f(0x1a, 4.0f, 1.570796371f, 3.141592741f, 6.283185482f);
    SetVSConst4f(0x1b, 1.0f, -0.1616161615f, 0.00833330024f, -0.0001984099945f);
    SetVSConst4f(0x1c, -0.5f, 0.04166666418f, -0.001388888923f, 2.480158764e-05f);

    float fRange = m_fFarFade - m_fNearFade;
    SetVSConst4f(0x1d, 1.02f, 0.3f, -1.0f / fRange, m_fFarFade / fRange);
    SetVSConst4f(0x1e, m_aWaveParams[0], m_aWaveParams[1], m_aWaveParams[2], m_aWaveParams[3]);
    SetVSConst4f(0x1f, m_aWaveParams[4], m_aWaveParams[5], m_aWaveParams[6], m_aWaveParams[7]);
    SetVSConst4f(0x20, m_aWaveParams[8], m_aWaveParams[9], m_aWaveParams[10], m_aWaveParams[11]);
    SetVSConst4f(0x21, m_aWaveParams[12], m_aWaveParams[13], m_aWaveParams[14], m_aWaveParams[15]);
    SetVSConst4f(0x22, m_aWaveParams[16], m_aWaveParams[17], m_aWaveParams[18], m_aWaveParams[19]);
    SetVSConst4f(0x23, g_fOceanTime, fSideSign, m_fField390, m_fField388);
    SetVSConst4f(0x24, mRot.m[0][0], mRot.m[1][0], mRot.m[2][0], 1.0f);
    SetVSConst4f(0x25, mRot.m[0][1], mRot.m[1][1], mRot.m[2][1], 1.0f);
    SetVSConst4f(0x26, mRot.m[0][2], mRot.m[1][2], mRot.m[2][2], 1.0f);

    SetVSConst4f(0x27, m_fField370, m_fField374, 1.0f, (float)tan((double)((g_pCamera->m_fFov / 2.0f) * 0.01745329238f)) * 2.050304174f);
    SetVSConst4f(0x28, m_fField394, m_fField398, m_fField3A0, m_fField3A4);

    SetDepthOrBlendState(0, 0);
    SetupTextureStage(0x13, 1, m_pWaterMat->m_pTex4C, 0, 0, m_pWaterMat->m_pTex50);
    SetupTextureStage(0x0c, 1, 0, 0, 0, 0);

    int32_t nEndRow;
    if (fMaxAngle > 0.0f) {
        nEndRow = m_nGridRows;
    } else {
        nEndRow = m_nGridRows - (int32_t)((fMaxAngle * (float)m_nGridRows) * -0.6366197467f + 0.5f);
    }

    int32_t nStartRow;
    if (fMinAngle < -1.570796371f) {
        nStartRow = 0;
    } else {
        nStartRow = m_nGridRows - (int32_t)((float)m_nGridRows * fMinAngle * -0.6366197467f + 0.5f);
    }

    int32_t nStride = m_nGridCols * 2 + 3;
    int32_t nCount = (nEndRow - nStartRow) * nStride;
    int32_t nStart = nStride * nStartRow;
    if (nCount > 0) {
        if (nStart % 2 != 0) {
            nStart--;
            nCount++;
        }
        DrawIndexedStrip(4, m_pOceanMesh, nCount, nStart);
    }

    SetupTextureStage(0x0c, 0, 0, 0, 0, 0);
    SetupTextureStage(0x13, 0, 0, 0, 0, 0);
    SetCullFlip(1);
    SetGlState2(1);
    SetGlState(4, 1);
    SetGlState3(1);
    SetGlState8(0);
    SetGlState(0, 1);
    SetDepthOrBlendState(0, g_pRenderer->m_nField28);
}
