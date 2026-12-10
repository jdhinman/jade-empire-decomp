// Function: je_render_005934c0
// Address:  0x005934c0 (280 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:26:17.185Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005934c0
/*
 * Notes:
 * CD3D9DisplayFormatInfo::EnumerateMultisampleTypes queries Direct3D 9 for all hardware-supported multisample anti-aliasing (MSAA) types for a given display surface format and windowed state, populating an intrusive doubly-linked list that always includes `D3DMULTISAMPLE_NONE` (`0`).
 * 
 * Parameters and struct layout:
 * - `this` (`CD3D9DisplayFormatInfo*`, ECX): format descriptor holding `uint32_t m_nSurfaceFormat` (`D3DFORMAT`) at `+0x18`, intrusive list head `CIntrusiveListNode* m_pMultisampleHead` at `+0x38`, and `int32_t m_nMultisampleCount` at `+0x3C`.
 * - `nAdapter` (`int32_t`, stack arg 1): adapter flag; if negative and `g_pD3D9Config` (`0x76ea40`) is non-null, selects `g_pD3D9Config->m_nDefaultAdapter` (`+0x2C`), otherwise defaults to adapter `0`.
 * - `bWindowed` (`bool`, stack arg 2): windowed-mode flag zero-extended to `BOOL` for Direct3D 9 queries.
 * - `CMultisampleTypeNode` (20 bytes): derives from `CIntrusiveListNode` (vtable `+0x00`, `m_pNext` `+0x04`, `m_pPrev` `+0x08`, `m_ppHead` `+0x0C`) with `uint32_t m_nMultisampleType` at `+0x10`.
 * 
 * Algorithm and side effects:
 * 1. Resets `m_pMultisampleHead = 0` and `m_nMultisampleCount = 0`, then resolves `nAdapter`.
 * 2. Loops `i = 0 .. 14` across the 15-entry `D3DMULTISAMPLE_TYPE` table `g_aMultisampleTypes` (`0x75b994`). For each entry where `g_pD3D9->CheckDeviceMultiSampleType(nAdapter, D3DDEVTYPE_HAL, m_nSurfaceFormat, nWindowed, type, 0)` succeeds (`== D3D_OK`) on both checks, allocates a `CMultisampleTypeNode`, stores the type, links it to the list head, and increments `m_nMultisampleCount`.
 * 3. Unconditionally allocates and prepends a `D3DMULTISAMPLE_NONE` (`0`) node at the head of the list.
 * 
 * Compiler codegen notes:
 * - Using an unsigned loop index `uint32_t i`, caching `int32_t nWindowed = bWindowed` in `ebp`, and linking directly via `CIntrusiveListNode::LinkToHead(&m_pMultisampleHead)` keeps all four callee-saved registers (`edi=this`, `ebx=0`, `ebp=nWindowed`, `esi=i*4`) exact with zero local stack frame.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef long HRESULT;

struct IDirect3D9 {
    virtual HRESULT __stdcall QueryInterface(void* riid, void** ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual HRESULT __stdcall RegisterSoftwareDevice(void* pInitFn) = 0;
    virtual uint32_t __stdcall GetAdapterCount() = 0;
    virtual HRESULT __stdcall GetAdapterIdentifier(uint32_t Adapter, uint32_t Flags, void* pIdentifier) = 0;
    virtual uint32_t __stdcall GetAdapterModeCount(uint32_t Adapter, uint32_t Format) = 0;
    virtual HRESULT __stdcall EnumAdapterModes(uint32_t Adapter, uint32_t Format, uint32_t Mode, void* pMode) = 0;
    virtual HRESULT __stdcall GetAdapterDisplayMode(uint32_t Adapter, void* pMode) = 0;
    virtual HRESULT __stdcall CheckDeviceType(uint32_t Adapter, uint32_t DevType, uint32_t AdapterFormat, uint32_t BackBufferFormat, int32_t bWindowed) = 0;
    virtual HRESULT __stdcall CheckDeviceFormat(uint32_t Adapter, uint32_t DeviceType, uint32_t AdapterFormat, uint32_t Usage, uint32_t RType, uint32_t CheckFormat) = 0;
    virtual HRESULT __stdcall CheckDeviceMultiSampleType(uint32_t Adapter, uint32_t DeviceType, uint32_t SurfaceFormat, int32_t Windowed, uint32_t MultiSampleType, uint32_t* pQualityLevels) = 0;
};

struct CD3D9RendererConfig {
    unsigned char m_pad00[0x2C];
    int32_t m_nDefaultAdapter;
};

extern IDirect3D9* g_pD3D9;
extern CD3D9RendererConfig* g_pD3D9Config;
extern uint32_t g_aMultisampleTypes[15];

class CIntrusiveListNode {
public:
    CIntrusiveListNode* m_pNext;
    CIntrusiveListNode* m_pPrev;
    CIntrusiveListNode** m_ppHead;

    CIntrusiveListNode() : m_pNext(0), m_pPrev(0), m_ppHead(0) {}
    virtual ~CIntrusiveListNode();

    void LinkToHead(CIntrusiveListNode** ppHead) {
        m_ppHead = ppHead;
        m_pNext = *ppHead;
        m_pPrev = 0;
        if (m_pNext) {
            m_pNext->m_pPrev = this;
        }
        *m_ppHead = this;
    }
};

class CMultisampleTypeNode : public CIntrusiveListNode {
public:
    uint32_t m_nMultisampleType;

    CMultisampleTypeNode() {}
    virtual ~CMultisampleTypeNode();
};

class CD3D9DisplayFormatInfo {
public:
    unsigned char m_pad00[0x18];
    uint32_t m_nSurfaceFormat;
    unsigned char m_pad1C[0x1C];
    CIntrusiveListNode* m_pMultisampleHead;
    int32_t m_nMultisampleCount;

    void EnumerateMultisampleTypes(int32_t nAdapter, bool bWindowed);
};

void CD3D9DisplayFormatInfo::EnumerateMultisampleTypes(int32_t nAdapter, bool bWindowed) {
    m_pMultisampleHead = 0;
    m_nMultisampleCount = 0;

    if (nAdapter < 0 && g_pD3D9Config != 0) {
        nAdapter = g_pD3D9Config->m_nDefaultAdapter;
    } else {
        nAdapter = 0;
    }

    int32_t nWindowed = bWindowed;
    for (uint32_t i = 0; i < 15; ++i) {
        if (g_pD3D9->CheckDeviceMultiSampleType(nAdapter, 1, m_nSurfaceFormat, nWindowed, g_aMultisampleTypes[i], 0) == 0
            && g_pD3D9->CheckDeviceMultiSampleType(nAdapter, 1, m_nSurfaceFormat, nWindowed, g_aMultisampleTypes[i], 0) == 0)
        {
            CMultisampleTypeNode* pNode = new CMultisampleTypeNode();
            pNode->m_nMultisampleType = g_aMultisampleTypes[i];
            pNode->LinkToHead(&m_pMultisampleHead);
            m_nMultisampleCount++;
        }
    }

    CMultisampleTypeNode* pNoneNode = new CMultisampleTypeNode();
    pNoneNode->m_nMultisampleType = 0;
    pNoneNode->LinkToHead(&m_pMultisampleHead);
    m_nMultisampleCount++;
}
