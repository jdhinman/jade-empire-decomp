// Function: je_render_005c9da0
// Address:  0x005c9da0 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:03:19.239Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9da0
/*
 * Notes:
 * SetTextureFilterMode translates an engine texture-filtering enum (nFilterMode in 1..8) into Direct3D 9 sampler filter constants, optionally updates mip-filter state 7, and commits the sampler state to the active texture stage.
 * 
 * Using an 8-entry jump table switch over nFilterMode:
 * - cases 1, 2 select D3DTEXF_ANISOTROPIC (3);
 * - cases 3, 4 select D3DTEXF_POINT (1);
 * - case 5 selects D3DTEXF_LINEAR (2);
 * - cases 6, 7, 8 select filter values 2, 1, and 0 respectively and also call SetMipFilterState(0, 7, nValue);
 * - default selects D3DTEXF_NONE (0).
 * 
 * After the switch, it maps nParamIndex through g_aSamplerStateTypes[], reads g_nActiveTextureStage, invokes IDirect3DDevice9::SetSamplerState (COM slot 69 at vtable +0x114) on g_pDx9Context->m_pStateDevice (+0x5e8), validates the HRESULT via CheckD3DResult (Dx9_State.h line 0x8b), and stores nValue in the 2D cache g_aSamplerStateCache[nStage][nType] (row stride 16 dwords).
 */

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
    virtual void __stdcall V56(); virtual void __stdcall V57(); virtual void __stdcall V58(); virtual void __stdcall V59();
    virtual void __stdcall V60(); virtual void __stdcall V61(); virtual void __stdcall V62(); virtual void __stdcall V63();
    virtual void __stdcall V64(); virtual void __stdcall V65(); virtual void __stdcall V66(); virtual void __stdcall V67();
    virtual void __stdcall V68();
    virtual int __stdcall SetSamplerState(unsigned int nStage, int nType, unsigned int nValue);
};

struct SDx9Context {
    unsigned char m_pad00[0x5e8];
    ID3DStateDevice* m_pStateDevice;
};

extern int g_aSamplerStateTypes[];
extern unsigned int g_nActiveTextureStage;
extern SDx9Context* g_pDx9Context;
extern unsigned int g_aSamplerStateCache[8][16];

extern void SetMipFilterState(int nArg1, int nType, int nValue);
extern void CheckD3DResult(int nHr, const char* pFile, int nLine);

void SetTextureFilterMode(int nUnused, int nParamIndex, int nFilterMode) {
    unsigned int nValue;
    switch (nFilterMode) {
    case 1:
    case 2:
        nValue = 3;
        break;
    case 3:
    case 4:
        nValue = 1;
        break;
    case 5:
        nValue = 2;
        break;
    case 6:
        nValue = 2;
        SetMipFilterState(0, 7, 2);
        break;
    case 7:
        nValue = 1;
        SetMipFilterState(0, 7, 1);
        break;
    case 8:
        nValue = 0;
        SetMipFilterState(0, 7, 0);
        break;
    default:
        nValue = 0;
        break;
    }

    int nType = g_aSamplerStateTypes[nParamIndex];
    unsigned int nStage = g_nActiveTextureStage;
    int nHr = g_pDx9Context->m_pStateDevice->SetSamplerState(nStage, nType, nValue);
    CheckD3DResult(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x8b);
    g_aSamplerStateCache[nStage][nType] = nValue;
}
