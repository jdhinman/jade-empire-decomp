// Function: je_render_005cba50
// Address:  0x005cba50 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:52:18.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cba50
/*
 * Notes:
 * BindVertexShaderByIndex activates a compiled Direct3D 9 vertex shader pair (vertex declaration plus vertex shader) from the renderer's global shader table g_ppShaderPairs (array of SD3DShaderPair* where +0x00 is IDirect3DVertexDeclaration9* and +0x04 is IDirect3DVertexShader9*).
 * 
 * If nShaderIndex is zero, the function clears g_bCustomShaderEnabled to 0 and returns immediately. Otherwise, it sets g_bCustomShaderEnabled to 1. When g_ppShaderPairs[nShaderIndex]->m_pVertexDecl is non-null, it allocates a 256-element SD3DVertexElement array (0x800 bytes) and unsigned int nNumElements = 256 (total 0x804-byte frame with no /GS cookie since the array element is a struct rather than char), queries IDirect3DVertexDeclaration9::GetDeclaration (COM slot 4 at vtable +0x10), checks the HRESULT via CheckD3DResult(hr, ".\\aurdxcore.cpp", 0x1b33), and binds the declaration on g_pD3DDevice via SetVertexDeclaration (COM slot 87 at vtable +0x15c), checking the result at line 0x1b36. Finally, it binds g_ppShaderPairs[nShaderIndex]->m_pVertexShader via IDirect3DDevice9::SetVertexShader (COM slot 92 at vtable +0x170) and checks the result at line 0x1b39.
 */

struct SD3DVertexElement {
    unsigned short m_nStream;
    unsigned short m_nOffset;
    unsigned char m_nType;
    unsigned char m_nMethod;
    unsigned char m_nUsage;
    unsigned char m_nUsageIndex;
};

class ID3DVertexDecl {
public:
    virtual void __stdcall V0();
    virtual void __stdcall V1();
    virtual void __stdcall V2();
    virtual void __stdcall V3();
    virtual int __stdcall GetDeclaration(SD3DVertexElement* pElements, unsigned int* pNumElements);
};

struct SD3DShaderPair {
    ID3DVertexDecl* m_pVertexDecl;
    void* m_pVertexShader;
};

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
    virtual void __stdcall V84(); virtual void __stdcall V85(); virtual void __stdcall V86();
    virtual int __stdcall SetVertexDeclaration(ID3DVertexDecl* pDecl);
    virtual void __stdcall V88(); virtual void __stdcall V89(); virtual void __stdcall V90(); virtual void __stdcall V91();
    virtual int __stdcall SetVertexShader(void* pShader);
};

extern int g_bCustomShaderEnabled;
extern SD3DShaderPair** g_ppShaderPairs;
extern ID3DDevice* g_pD3DDevice;

extern void CheckD3DResult(int nHr, const char* pFile, int nLine);

void BindVertexShaderByIndex(int nShaderIndex) {
    if (!nShaderIndex) {
        g_bCustomShaderEnabled = 0;
        return;
    }

    g_bCustomShaderEnabled = 1;

    if (g_ppShaderPairs[nShaderIndex]->m_pVertexDecl) {
        SD3DVertexElement aDecl[256];
        unsigned int nNumElements = 256;
        int nHr = g_ppShaderPairs[nShaderIndex]->m_pVertexDecl->GetDeclaration(aDecl, &nNumElements);
        CheckD3DResult(nHr, ".\\aurdxcore.cpp", 0x1b33);

        nHr = g_pD3DDevice->SetVertexDeclaration(g_ppShaderPairs[nShaderIndex]->m_pVertexDecl);
        CheckD3DResult(nHr, ".\\aurdxcore.cpp", 0x1b36);
    }

    int nHr = g_pD3DDevice->SetVertexShader(g_ppShaderPairs[nShaderIndex]->m_pVertexShader);
    CheckD3DResult(nHr, ".\\aurdxcore.cpp", 0x1b39);
}
