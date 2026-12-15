// Function: je_render_00597b00
// Address:  0x00597b00 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:05:30.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597b00
/*
 * Notes:
 * Initializes the Direct3D 9 renderer backend (Dx9_Initialize) in the Aurora D3D9 graphics subsystem.
 * 
 * Parameters & Key Structures:
 * - hWnd (HWND): target application window handle, stored into g_hDx9Window.
 * - CDx9Adapter (0x5f4 bytes): intrusive doubly linked list node with m_pNext (+0x04), m_pPrev (+0x08), m_ppHead (+0x0c), and IDirect3DDevice9* m_pDevice (+0x5e8).
 * - Globals: g_pDirect3D9 (IDirect3D9*), g_nAdapterCount, g_pAdapterListHead, g_pActiveAdapter, g_Dx9Caps, g_nMultisampleMode, g_bMultisampleAntialias.
 * 
 * Algorithm & Side Effects:
 * 1. Stores hWnd and lazily creates IDirect3D9 via Direct3DCreate9(D3D_SDK_VERSION = 32), returning E_FAIL (0x80004005) on failure.
 * 2. Queries g_pDirect3D9->GetAdapterCount() and allocates a CDx9Adapter(i) for each adapter, appending each node to the tail of the intrusive g_pAdapterListHead list.
 * 3. Initializes device capabilities (g_Dx9Caps.Init()), selects adapter 0 (Dx9_SelectAdapter(0)), and initializes the render state table (Dx9_InitStateTable()).
 * 4. Applies D3DRS_MULTISAMPLEANTIALIAS (0xa1) to g_pActiveAdapter->m_pDevice based on (g_nMultisampleMode != 0), logging any non-zero HRESULT via DXGetErrorString9A / DXGetErrorDescription9A ("../commoninclude\\Lti\\Dx9_State.h", line 111), caches g_bMultisampleAntialias, and returns S_OK.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) guards the CDx9Adapter new-expression with SEH state 0, hoists &g_pAdapterListHead into edi across the adapter loop, and emits a guarded do-while tail walk with 16-byte loop alignment.
 */

typedef void* HWND;
typedef long HRESULT;

struct IDirect3D9 {
    virtual HRESULT __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual HRESULT __stdcall RegisterSoftwareDevice(void*) = 0;
    virtual unsigned int __stdcall GetAdapterCount() = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall VFunc00() = 0;
    virtual void __stdcall VFunc01() = 0;
    virtual void __stdcall VFunc02() = 0;
    virtual void __stdcall VFunc03() = 0;
    virtual void __stdcall VFunc04() = 0;
    virtual void __stdcall VFunc05() = 0;
    virtual void __stdcall VFunc06() = 0;
    virtual void __stdcall VFunc07() = 0;
    virtual void __stdcall VFunc08() = 0;
    virtual void __stdcall VFunc09() = 0;
    virtual void __stdcall VFunc10() = 0;
    virtual void __stdcall VFunc11() = 0;
    virtual void __stdcall VFunc12() = 0;
    virtual void __stdcall VFunc13() = 0;
    virtual void __stdcall VFunc14() = 0;
    virtual void __stdcall VFunc15() = 0;
    virtual void __stdcall VFunc16() = 0;
    virtual void __stdcall VFunc17() = 0;
    virtual void __stdcall VFunc18() = 0;
    virtual void __stdcall VFunc19() = 0;
    virtual void __stdcall VFunc20() = 0;
    virtual void __stdcall VFunc21() = 0;
    virtual void __stdcall VFunc22() = 0;
    virtual void __stdcall VFunc23() = 0;
    virtual void __stdcall VFunc24() = 0;
    virtual void __stdcall VFunc25() = 0;
    virtual void __stdcall VFunc26() = 0;
    virtual void __stdcall VFunc27() = 0;
    virtual void __stdcall VFunc28() = 0;
    virtual void __stdcall VFunc29() = 0;
    virtual void __stdcall VFunc30() = 0;
    virtual void __stdcall VFunc31() = 0;
    virtual void __stdcall VFunc32() = 0;
    virtual void __stdcall VFunc33() = 0;
    virtual void __stdcall VFunc34() = 0;
    virtual void __stdcall VFunc35() = 0;
    virtual void __stdcall VFunc36() = 0;
    virtual void __stdcall VFunc37() = 0;
    virtual void __stdcall VFunc38() = 0;
    virtual void __stdcall VFunc39() = 0;
    virtual void __stdcall VFunc40() = 0;
    virtual void __stdcall VFunc41() = 0;
    virtual void __stdcall VFunc42() = 0;
    virtual void __stdcall VFunc43() = 0;
    virtual void __stdcall VFunc44() = 0;
    virtual void __stdcall VFunc45() = 0;
    virtual void __stdcall VFunc46() = 0;
    virtual void __stdcall VFunc47() = 0;
    virtual void __stdcall VFunc48() = 0;
    virtual void __stdcall VFunc49() = 0;
    virtual void __stdcall VFunc50() = 0;
    virtual void __stdcall VFunc51() = 0;
    virtual void __stdcall VFunc52() = 0;
    virtual void __stdcall VFunc53() = 0;
    virtual void __stdcall VFunc54() = 0;
    virtual void __stdcall VFunc55() = 0;
    virtual void __stdcall VFunc56() = 0;
    virtual HRESULT __stdcall SetRenderState(unsigned int nState, unsigned int nValue) = 0;
};

struct CDx9Adapter {
    unsigned int m_nUnk00;
    CDx9Adapter* m_pNext;
    CDx9Adapter* m_pPrev;
    CDx9Adapter** m_ppHead;
    unsigned char m_pad10[0x5d8];
    IDirect3DDevice9* m_pDevice;
    unsigned char m_pad5ec[0x08];

    CDx9Adapter(unsigned int nAdapterIndex);
};

struct CDx9Caps {
    void Init();
};

extern "C" {
    IDirect3D9* __stdcall Direct3DCreate9(unsigned int nSdkVersion);
    const char* __stdcall DXGetErrorString9A(HRESULT hr);
    const char* __stdcall DXGetErrorDescription9A(HRESULT hr);
}

extern void __cdecl Dx9_SelectAdapter(unsigned int nAdapterIndex);
extern void __cdecl Dx9_InitStateTable();
extern void __cdecl Dx9_LogDebug(const char* szFormat, ...);

extern HWND g_hDx9Window;
extern IDirect3D9* g_pDirect3D9;
extern unsigned int g_nAdapterCount;
extern CDx9Adapter* g_pAdapterListHead;
extern CDx9Adapter* g_pActiveAdapter;
extern CDx9Caps g_Dx9Caps;
extern unsigned int g_nMultisampleMode;
extern unsigned int g_bMultisampleAntialias;

HRESULT __cdecl Dx9_Initialize(HWND hWnd) {
    g_hDx9Window = hWnd;

    if (g_pDirect3D9 == 0) {
        g_pDirect3D9 = Direct3DCreate9(32);
        if (g_pDirect3D9 == 0) {
            return (HRESULT)0x80004005;
        }
    }

    g_nAdapterCount = g_pDirect3D9->GetAdapterCount();
    for (unsigned int i = 0; i < g_nAdapterCount; ++i) {
        CDx9Adapter* pAdapter = new CDx9Adapter(i);
        pAdapter->m_ppHead = &g_pAdapterListHead;
        if (g_pAdapterListHead == 0) {
            g_pAdapterListHead = pAdapter;
            pAdapter->m_pPrev = 0;
        } else {
            CDx9Adapter* pTail = g_pAdapterListHead;
            if (pTail->m_pNext != 0) {
                do {
                    pTail = pTail->m_pNext;
                } while (pTail->m_pNext != 0);
            }
            pTail->m_pNext = pAdapter;
            pAdapter->m_pPrev = pTail;
        }
        pAdapter->m_pNext = 0;
    }

    g_Dx9Caps.Init();
    Dx9_SelectAdapter(0);
    Dx9_InitStateTable();

    unsigned int bMultisample = (g_nMultisampleMode != 0);
    HRESULT hr = g_pActiveAdapter->m_pDevice->SetRenderState(0xa1, bMultisample);
    if (hr != 0) {
        const char* szErr = DXGetErrorString9A(hr);
        const char* szDesc = DXGetErrorDescription9A(hr);
        Dx9_LogDebug("%s(%i): %s - %s\n", "../commoninclude\\Lti\\Dx9_State.h", 0x6f, szErr, szDesc);
    }
    g_bMultisampleAntialias = bMultisample;
    return 0;
}
