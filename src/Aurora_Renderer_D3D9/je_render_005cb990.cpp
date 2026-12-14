// Function: je_render_005cb990
// Address:  0x005cb990 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:30:08.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb990
/*
 * Notes:
 * AurRebuildVertexShader recreates a Direct3D 9 vertex declaration and vertex shader pair stored in the Aurora renderer's global shader table (aurdxcore.cpp). Using the __cdecl calling convention, it accepts four parameters: nSlot (index into g_ppVertexShaderTable), pShaderCode (compiled D3D9 vertex shader bytecode), an unused 32-bit parameter nUnused, and pVertexElements (pointer to a D3DVERTEXELEMENT9 array).
 * 
 * The function fetches the CAurVertexShaderEntry pointer at g_ppVertexShaderTable[nSlot], where offset +0x00 holds IDirect3DVertexDeclaration9* m_pVertexDecl and offset +0x04 holds IDirect3DVertexShader9* m_pVertexShader. Any existing COM interfaces in those two slots are safely released via IUnknown::Release() (vtable offset +0x08) and nulled out before recreation. It then invokes IDirect3DDevice9::CreateVertexDeclaration (vtable offset +0x158) on g_pD3DDevice, checking the returned HRESULT with AurCheckD3DError(hr, ".\\aurdxcore.cpp", 0x1a9b) and returning false immediately on failure.
 * 
 * If declaration creation succeeds, it calls IDirect3DDevice9::CreateVertexShader (vtable offset +0x16C) and validates the HRESULT at line 0x1aa0, returning false on error and true on success. Under MSVC 7.1 /O2, storing each HRESULT in a local variable before passing it to AurCheckD3DError ensures the source file and line arguments are pushed after the D3D call, and the final if/return false/return true emits the exact test al, al; sete al sequence.
 */

struct IDirect3DResource {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirect3DDevice9 {
    void* vtbl[0x56];
    virtual long __stdcall CreateVertexDeclaration(const void* pElements, IDirect3DResource** ppDecl);
    void* vtbl2[4];
    virtual long __stdcall CreateVertexShader(const unsigned long* pFunction, IDirect3DResource** ppShader);
};

struct CAurVertexShaderEntry {
    IDirect3DResource* m_pVertexDecl;
    IDirect3DResource* m_pVertexShader;
};

struct ID3DDevice9Vtbl {
    unsigned char m_pad000[0x158];
    long (__stdcall *CreateVertexDeclaration)(struct ID3DDevice9* pThis, const void* pElements, IDirect3DResource** ppDecl);
    unsigned char m_pad15c[0x10];
    long (__stdcall *CreateVertexShader)(struct ID3DDevice9* pThis, const unsigned long* pFunction, IDirect3DResource** ppShader);
};

struct ID3DDevice9 {
    ID3DDevice9Vtbl* lpVtbl;
};

extern CAurVertexShaderEntry** g_ppVertexShaderTable;
extern ID3DDevice9* g_pD3DDevice;
extern bool __cdecl AurCheckD3DError(long hr, const char* szFile, int nLine);

bool __cdecl AurRebuildVertexShader(int nSlot, const unsigned long* pShaderCode, int nUnused, const void* pVertexElements) {
    CAurVertexShaderEntry* pEntry = g_ppVertexShaderTable[nSlot];

    if (pEntry->m_pVertexDecl) {
        pEntry->m_pVertexDecl->Release();
        pEntry->m_pVertexDecl = 0;
    }

    if (pEntry->m_pVertexShader) {
        pEntry->m_pVertexShader->Release();
        pEntry->m_pVertexShader = 0;
    }

    long hr = g_pD3DDevice->lpVtbl->CreateVertexDeclaration(g_pD3DDevice, pVertexElements, &pEntry->m_pVertexDecl);
    if (AurCheckD3DError(hr, ".\\aurdxcore.cpp", 0x1a9b)) {
        return false;
    }

    hr = g_pD3DDevice->lpVtbl->CreateVertexShader(g_pD3DDevice, pShaderCode, &pEntry->m_pVertexShader);
    if (AurCheckD3DError(hr, ".\\aurdxcore.cpp", 0x1aa0)) {
        return false;
    }

    return true;
}
