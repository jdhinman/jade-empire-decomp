// Function: je_render_005cb6e0
// Address:  0x005cb6e0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:11:25.123Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb6e0
/*
 * Notes:
 * Direct3D 9 indexed-primitive draw wrapper in the renderer backend. After checking renderer readiness, lazily caching the global shader/vertex-buffer manager pointer in a function-local static (guarded by a one-time init bit and EH state 0), and verifying rendering is enabled with a valid IDirect3DDevice9*, it flushes pending render states, converts the element count to a primitive count via CalcPrimCount(nPrimType, nCount), and returns early if nDeclId == -1. Otherwise it binds the vertex declaration (IDirect3DDevice9::SetVertexDeclaration, vtable +0x1a0), looks up the min-vertex index (+0x3c) and vertex count (+0x40) arrays by nDeclId, issues IDirect3DDevice9::DrawIndexedPrimitive (vtable +0x148) with g_aPrimTypes[nPrimType], and passes the returned HRESULT to the D3D error checker at source line 0x1807.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CShaderMgr {
    char m_pad0[0x3c];
    int32_t* m_p3C;
    int32_t* m_p40;

    void* GetDecl(int32_t nId);
};

struct IDirect3DDevice9 {
    virtual void __stdcall V000(); virtual void __stdcall V004(); virtual void __stdcall V008(); virtual void __stdcall V00C();
    virtual void __stdcall V010(); virtual void __stdcall V014(); virtual void __stdcall V018(); virtual void __stdcall V01C();
    virtual void __stdcall V020(); virtual void __stdcall V024(); virtual void __stdcall V028(); virtual void __stdcall V02C();
    virtual void __stdcall V030(); virtual void __stdcall V034(); virtual void __stdcall V038(); virtual void __stdcall V03C();
    virtual void __stdcall V040(); virtual void __stdcall V044(); virtual void __stdcall V048(); virtual void __stdcall V04C();
    virtual void __stdcall V050(); virtual void __stdcall V054(); virtual void __stdcall V058(); virtual void __stdcall V05C();
    virtual void __stdcall V060(); virtual void __stdcall V064(); virtual void __stdcall V068(); virtual void __stdcall V06C();
    virtual void __stdcall V070(); virtual void __stdcall V074(); virtual void __stdcall V078(); virtual void __stdcall V07C();
    virtual void __stdcall V080(); virtual void __stdcall V084(); virtual void __stdcall V088(); virtual void __stdcall V08C();
    virtual void __stdcall V090(); virtual void __stdcall V094(); virtual void __stdcall V098(); virtual void __stdcall V09C();
    virtual void __stdcall V0A0(); virtual void __stdcall V0A4(); virtual void __stdcall V0A8(); virtual void __stdcall V0AC();
    virtual void __stdcall V0B0(); virtual void __stdcall V0B4(); virtual void __stdcall V0B8(); virtual void __stdcall V0BC();
    virtual void __stdcall V0C0(); virtual void __stdcall V0C4(); virtual void __stdcall V0C8(); virtual void __stdcall V0CC();
    virtual void __stdcall V0D0(); virtual void __stdcall V0D4(); virtual void __stdcall V0D8(); virtual void __stdcall V0DC();
    virtual void __stdcall V0E0(); virtual void __stdcall V0E4(); virtual void __stdcall V0E8(); virtual void __stdcall V0EC();
    virtual void __stdcall V0F0(); virtual void __stdcall V0F4(); virtual void __stdcall V0F8(); virtual void __stdcall V0FC();
    virtual void __stdcall V100(); virtual void __stdcall V104(); virtual void __stdcall V108(); virtual void __stdcall V10C();
    virtual void __stdcall V110(); virtual void __stdcall V114(); virtual void __stdcall V118(); virtual void __stdcall V11C();
    virtual void __stdcall V120(); virtual void __stdcall V124(); virtual void __stdcall V128(); virtual void __stdcall V12C();
    virtual void __stdcall V130(); virtual void __stdcall V134(); virtual void __stdcall V138(); virtual void __stdcall V13C();
    virtual void __stdcall V140(); virtual void __stdcall V144();
    virtual int32_t __stdcall DrawIndexedPrimitive(int32_t nType, int32_t nBase, int32_t nMin, int32_t nNumVerts, int32_t nStart, int32_t nPrimCount);
    virtual void __stdcall V14C();
    virtual void __stdcall V150(); virtual void __stdcall V154(); virtual void __stdcall V158(); virtual void __stdcall V15C();
    virtual void __stdcall V160(); virtual void __stdcall V164(); virtual void __stdcall V168(); virtual void __stdcall V16C();
    virtual void __stdcall V170(); virtual void __stdcall V174(); virtual void __stdcall V178(); virtual void __stdcall V17C();
    virtual void __stdcall V180(); virtual void __stdcall V184(); virtual void __stdcall V188(); virtual void __stdcall V18C();
    virtual void __stdcall V190(); virtual void __stdcall V194(); virtual void __stdcall V198(); virtual void __stdcall V19C();
    virtual int32_t __stdcall SetVertexDeclaration(void* pDecl);
};

int32_t __cdecl IsReady();
CShaderMgr* __cdecl GetShaderMgr();
void __cdecl FlushStates();
int32_t __cdecl CalcPrimCount(int32_t nPrimType, int32_t nCount);
void __cdecl CheckD3DError(int32_t hr, const char* szFile, int32_t nLine);

extern uint8_t g_bRenderEnabled;
extern IDirect3DDevice9* g_pD3DDevice;
extern int32_t g_aPrimTypes[16];

void __cdecl DrawIndexed(int32_t nPrimType, int32_t nCount, int32_t nStartIndex, int32_t nDeclId) {
    if (!IsReady()) {
        return;
    }
    static CShaderMgr* s_pMgr = GetShaderMgr();
    if (!g_bRenderEnabled || g_pD3DDevice == 0) {
        return;
    }
    FlushStates();
    int32_t nPrimCount = CalcPrimCount(nPrimType, nCount);
    if (nDeclId == -1) {
        return;
    }
    void* pDecl = s_pMgr->GetDecl(nDeclId);
    g_pD3DDevice->SetVertexDeclaration(pDecl);
    int32_t nNumVerts = s_pMgr->m_p40[nDeclId];
    int32_t nMinIdx = s_pMgr->m_p3C[nDeclId];
    int32_t hr = g_pD3DDevice->DrawIndexedPrimitive(
        g_aPrimTypes[nPrimType],
        0,
        nMinIdx,
        nNumVerts,
        nStartIndex,
        nPrimCount
    );
    CheckD3DError(hr, "file.cpp", 0x1807);
}
