// Function: je_render_006112a0
// Address:  0x006112a0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:58:42.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006112a0
/*
 * Notes:
 * ResetPostProcessPassState restores default Direct3D 9 shader, pixel-shader constant, and render-state pipeline settings after a post-process or screen-space rendering pass.
 * 
 * It first sets g_bForceShaderReset = 1, calls BindPixelShaderPass(0), clears g_bForceShaderReset = 0, and calls ConfigureTextureStage(0xe, 1, 0, 0, 0, 0). Next, it initializes a 4-float stack vector { 0.5f, 0.5f, 0.5f, 1.0f } and uploads it to pixel-shader constant register 0 via g_pD3DDevice->SetPixelShaderConstantF(0, aConstColor, 1) (COM slot 109 at vtable +0x1b4). It then resets cached states on g_pRenderStateTracker and flushes vertex shader constants. Finally, it checks g_nSpecialRenderState: if equal to the sentinel 0x7fffffff, it reports error code 0x16 via ReportInvalidRenderState(0x16, 1) and returns; otherwise it resets that D3D render state to 0 through g_pDx9Context->m_pStateDevice (+0x5e8, COM slot 57 at vtable +0xe4), validates the HRESULT via CheckD3DResult (Dx9_State.h line 0x6f), and clears g_aRenderStateCache[nState] = 0.
 */

class ID3DDevice {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2(); virtual void __stdcall V3();
    virtual void __stdcall V4(); virtual void __stdcall V5(); virtual void __stdcall V6(); virtual void __stdcall V7();
    virtual void __stdcall V8(); virtual void __stdcall V9(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22(); virtual void __stdcall V23();
    virtual void __stdcall V24(); virtual void __stdcall V25(); virtual void __stdcall V26(); virtual void __stdcall V27();
    virtual void __stdcall V28(); virtual void __stdcall V29(); virtual void __stdcall V30(); virtual void __stdcall V31();
    virtual void __stdcall V32(); virtual void __stdcall V33(); virtual void __stdcall V34(); virtual void __stdcall V35();
    virtual void __stdcall V36(); virtual void __stdcall V37(); virtual void __stdcall V38(); virtual void __stdcall V39();
    virtual void __stdcall V40(); virtual void __stdcall V41(); virtual void __stdcall V42(); virtual void __stdcall V43();
    virtual void __stdcall V44(); virtual void __stdcall V45(); virtual void __stdcall V46(); virtual void __stdcall V47();
    virtual void __stdcall V48(); virtual void __stdcall V49(); virtual void __stdcall V50(); virtual void __stdcall V51();
    virtual void __stdcall V52(); virtual void __stdcall V53(); virtual void __stdcall V54(); virtual void __stdcall V55();
    virtual void __stdcall V56(); virtual void __stdcall V57(); virtual void __stdcall V58(); virtual void __stdcall V59();
    virtual void __stdcall V60(); virtual void __stdcall V61(); virtual void __stdcall V62(); virtual void __stdcall V63();
    virtual void __stdcall V64(); virtual void __stdcall V65(); virtual void __stdcall V66(); virtual void __stdcall V67();
    virtual void __stdcall V68(); virtual void __stdcall V69(); virtual void __stdcall V70(); virtual void __stdcall V71();
    virtual void __stdcall V72(); virtual void __stdcall V73(); virtual void __stdcall V74(); virtual void __stdcall V75();
    virtual void __stdcall V76(); virtual void __stdcall V77(); virtual void __stdcall V78(); virtual void __stdcall V79();
    virtual void __stdcall V80(); virtual void __stdcall V81(); virtual void __stdcall V82(); virtual void __stdcall V83();
    virtual void __stdcall V84(); virtual void __stdcall V85(); virtual void __stdcall V86(); virtual void __stdcall V87();
    virtual void __stdcall V88(); virtual void __stdcall V89(); virtual void __stdcall V90(); virtual void __stdcall V91();
    virtual void __stdcall V92(); virtual void __stdcall V93(); virtual void __stdcall V94(); virtual void __stdcall V95();
    virtual void __stdcall V96(); virtual void __stdcall V97(); virtual void __stdcall V98(); virtual void __stdcall V99();
    virtual void __stdcall V100(); virtual void __stdcall V101(); virtual void __stdcall V102(); virtual void __stdcall V103();
    virtual void __stdcall V104(); virtual void __stdcall V105(); virtual void __stdcall V106(); virtual void __stdcall V107();
    virtual void __stdcall V108();
    virtual int __stdcall SetPixelShaderConstantF(unsigned int nStartRegister, const float* pConstantData, unsigned int nVector4fCount);
};

class ID3DStateDevice {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2(); virtual void __stdcall V3();
    virtual void __stdcall V4(); virtual void __stdcall V5(); virtual void __stdcall V6(); virtual void __stdcall V7();
    virtual void __stdcall V8(); virtual void __stdcall V9(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22(); virtual void __stdcall V23();
    virtual void __stdcall V24(); virtual void __stdcall V25(); virtual void __stdcall V26(); virtual void __stdcall V27();
    virtual void __stdcall V28(); virtual void __stdcall V29(); virtual void __stdcall V30(); virtual void __stdcall V31();
    virtual void __stdcall V32(); virtual void __stdcall V33(); virtual void __stdcall V34(); virtual void __stdcall V35();
    virtual void __stdcall V36(); virtual void __stdcall V37(); virtual void __stdcall V38(); virtual void __stdcall V39();
    virtual void __stdcall V40(); virtual void __stdcall V41(); virtual void __stdcall V42(); virtual void __stdcall V43();
    virtual void __stdcall V44(); virtual void __stdcall V45(); virtual void __stdcall V46(); virtual void __stdcall V47();
    virtual void __stdcall V48(); virtual void __stdcall V49(); virtual void __stdcall V50(); virtual void __stdcall V51();
    virtual void __stdcall V52(); virtual void __stdcall V53(); virtual void __stdcall V54(); virtual void __stdcall V55();
    virtual void __stdcall V56();
    virtual int __stdcall SetRenderState(int nState, unsigned int nValue);
};

struct SDx9Context {
    unsigned char m_pad00[0x5e8];
    ID3DStateDevice* m_pStateDevice;
};

class CRenderStateTracker {
public:
    void ResetCachedStates();
};

extern int g_bForceShaderReset;
extern ID3DDevice* g_pD3DDevice;
extern CRenderStateTracker* g_pRenderStateTracker;
extern int g_nSpecialRenderState;
extern SDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];

extern void BindPixelShaderPass(int nPass);
extern void ConfigureTextureStage(int nStage, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6);
extern void FlushVertexShaderConstants();
extern void ReportInvalidRenderState(int nCode, int nSeverity);
extern void CheckD3DResult(int nHr, const char* pFile, int nLine);

void ResetPostProcessPassState() {
    g_bForceShaderReset = 1;
    BindPixelShaderPass(0);
    g_bForceShaderReset = 0;
    ConfigureTextureStage(0xe, 1, 0, 0, 0, 0);

    float aConstColor[4];
    aConstColor[0] = 0.5f;
    aConstColor[1] = 0.5f;
    aConstColor[2] = 0.5f;
    aConstColor[3] = 1.0f;
    g_pD3DDevice->SetPixelShaderConstantF(0, aConstColor, 1);

    g_pRenderStateTracker->ResetCachedStates();
    FlushVertexShaderConstants();

    int nState = g_nSpecialRenderState;
    if (nState == 0x7fffffff) {
        ReportInvalidRenderState(0x16, 1);
        return;
    }

    int nHr = g_pDx9Context->m_pStateDevice->SetRenderState(nState, 0);
    CheckD3DResult(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = 0;
}
