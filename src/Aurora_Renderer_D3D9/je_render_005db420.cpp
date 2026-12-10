// Function: je_render_005db420
// Address:  0x005db420 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:48:31.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005db420
/*
 * Notes:
 * CAurRenderTarget::Resize releases any existing Direct3D 9 texture held by the render target and, when given positive dimensions, allocates a new D3DFMT_A8R8G8B8 / managed D3D9 texture of size (nWidth, nHeight).
 * 
 * Parameters: int nWidth (requested width in pixels at [esp+0xC]) and int nHeight (requested height in pixels at [esp+0x10]; ret 8).
 * 
 * Key globals and fields: g_pD3DDevice (0x76F4F8, IDirect3DDevice9* exposing __stdcall CreateTexture at vtable +0x5C), CAurRenderTarget::m_pTexture (+0x4, IDirect3DTexture9* exposing __stdcall Release at vtable +0x8), m_nWidth (+0x8), and m_nHeight (+0xC).
 * 
 * Algorithm: If m_pTexture is non-null, invokes m_pTexture->Release() and resets m_pTexture, m_nWidth, and m_nHeight to 0. If nWidth > 0 and nHeight > 0, stores m_nWidth = nWidth and m_nHeight = nHeight, calls g_pD3DDevice->CreateTexture(nWidth, nHeight, 1, 0, 25, 1, &pNewTex, 0), and saves m_pTexture = pNewTex.
 * 
 * Compiler codegen details: MSVC 7.1 reserves one 4-byte stack slot (push ecx) shared between the release temp and the CreateTexture output pointer, and shrink-wraps push ebx / push ebp inside the positive-dimensions branch.
 */

class IDirect3DTexture9 {
public:
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class IDirect3DDevice9 {
public:
    virtual void __stdcall VFunc00();
    virtual void __stdcall VFunc04();
    virtual void __stdcall VFunc08();
    virtual void __stdcall VFunc0C();
    virtual void __stdcall VFunc10();
    virtual void __stdcall VFunc14();
    virtual void __stdcall VFunc18();
    virtual void __stdcall VFunc1C();
    virtual void __stdcall VFunc20();
    virtual void __stdcall VFunc24();
    virtual void __stdcall VFunc28();
    virtual void __stdcall VFunc2C();
    virtual void __stdcall VFunc30();
    virtual void __stdcall VFunc34();
    virtual void __stdcall VFunc38();
    virtual void __stdcall VFunc3C();
    virtual void __stdcall VFunc40();
    virtual void __stdcall VFunc44();
    virtual void __stdcall VFunc48();
    virtual void __stdcall VFunc4C();
    virtual void __stdcall VFunc50();
    virtual void __stdcall VFunc54();
    virtual void __stdcall VFunc58();
    virtual long __stdcall CreateTexture(int nWidth, int nHeight, int nLevels, int nUsage, int nFormat, int nPool, IDirect3DTexture9** ppTex, void* pShared);
};

extern IDirect3DDevice9* g_pD3DDevice;

class CAurRenderTarget {
public:
    int m_nPad0;
    IDirect3DTexture9* m_pTexture;
    int m_nWidth;
    int m_nHeight;

    void Resize(int nWidth, int nHeight);
};

void CAurRenderTarget::Resize(int nWidth, int nHeight) {
    IDirect3DTexture9* pTex;
    if (m_pTexture) {
        pTex = m_pTexture;
        pTex->Release();
        m_pTexture = 0;
        m_nWidth = 0;
        m_nHeight = 0;
    }
    IDirect3DDevice9* pDevice = g_pD3DDevice;
    if (nWidth > 0 && nHeight > 0) {
        m_nWidth = nWidth;
        m_nHeight = nHeight;
        pDevice->CreateTexture(nWidth, nHeight, 1, 0, 25, 1, &pTex, 0);
        m_pTexture = pTex;
    }
}
