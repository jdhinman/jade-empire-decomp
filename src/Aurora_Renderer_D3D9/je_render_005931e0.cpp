// Function: je_render_005931e0
// Address:  0x005931e0 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:29:55.065Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005931e0
/*
 * Notes:
 * CD3D9AdapterFormatList::EnumerateTextureFormats (VA 0x005931e0, 273 bytes) probes Direct3D 9 for supported texture formats on the active adapter (__thiscall, `ret 0x4`) across an 18-entry candidate format table and builds an intrusive doubly-linked list of supported format descriptors.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CD3D9AdapterFormatList*`:
 *   - `+0x18`: `uint32_t m_nAdapterFormat` (D3DFORMAT of the display adapter passed to `CheckDeviceFormat`)
 *   - `+0x30`: `CIntrusiveListNode* m_pFormatListHead` (head pointer of the intrusive linked list)
 *   - `+0x34`: `uint32_t m_nFormatCount` (count of supported format nodes)
 * - `nAdapterHint` (`[esp+0x4]`): if `< 0` and `g_pActiveDeviceContext` (0x0076ea40) is non-null, reads `m_nAdapterOrdinal` (`+0x2c`); otherwise uses adapter `0`.
 * - Globals: `g_pDirect3D9` (0x0076ea3c, COM `IDirect3D9*` with `CheckDeviceFormat` at vtable `+0x28`), `g_aCandidateTextureFormats[18]` (0x0075b930, 0x48 bytes).
 * - Node (`CD3D9TextureFormatNode`, 28 bytes = `0x1c`, vtable 0x007050a4): inherits `CIntrusiveListNode` (`+0x04` next, `+0x08` prev, `+0x0c` head ptr), followed by `m_nD3DFormat` (`+0x10`), `m_nColorBits` (`+0x14`), `m_nAlphaBits` (`+0x15`), zeroed bytes (`+0x16..+0x17`), and `m_nUsageFlags` (`+0x18`: `0x403`, or `0xc03` when render-target usage `D3DUSAGE_RENDERTARGET = 1` succeeds).
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_pFormatListHead = 0` and `m_nFormatCount = 0`, selects `nAdapter`.
 * 2. Loops `i = 0..17`, calling `CheckDeviceFormat(nAdapter, D3DDEVTYPE_HAL(1), m_nAdapterFormat, 0, D3DRTYPE_TEXTURE(3), fmt)`.
 * 3. For each supported format, probes `D3DUSAGE_RENDERTARGET (1)`, allocates a 28-byte `CD3D9TextureFormatNode`, queries color/alpha bit depths via same-TU `GetColorBitsForFormat` (0x00592fe0) and `GetAlphaBitsForFormat` (0x00593070), inserts at head of `m_pFormatListHead`, and increments `m_nFormatCount`.
 * 
 * Compiler Codegen Notes:
 * - Defining `GetColorBitsForFormat` and `GetAlphaBitsForFormat` as non-static `__declspec(noinline)` functions in the same TU preserves `ecx` (`pNode`) and `edx` (`0`) across both `__cdecl` calls, and inheriting from `CIntrusiveListNode` emits the derived vtable store after the three zeroed link pointers, matching all 96 instructions.
 */

#include "je_common.h"

struct IDirect3D9Vtbl {
    virtual void __stdcall VFunc00() = 0;
    virtual void __stdcall VFunc04() = 0;
    virtual void __stdcall VFunc08() = 0;
    virtual void __stdcall VFunc0C() = 0;
    virtual void __stdcall VFunc10() = 0;
    virtual void __stdcall VFunc14() = 0;
    virtual void __stdcall VFunc18() = 0;
    virtual void __stdcall VFunc1C() = 0;
    virtual void __stdcall VFunc20() = 0;
    virtual void __stdcall VFunc24() = 0;
    virtual int32_t __stdcall CheckDeviceFormat(uint32_t nAdapter, uint32_t nDeviceType, uint32_t nAdapterFormat, uint32_t nUsage, uint32_t nRType, uint32_t nCheckFormat) = 0;
};

struct CD3D9DeviceContext {
    uint8_t m_pad00[0x2c];
    uint32_t m_nAdapterOrdinal;
};

extern IDirect3D9Vtbl* g_pDirect3D9;
extern CD3D9DeviceContext* g_pActiveDeviceContext;
extern uint32_t g_aCandidateTextureFormats[18];

__declspec(noinline) uint8_t GetColorBitsForFormat(uint32_t nFormat) {
    if (nFormat == 21) return 24;
    if (nFormat == 23) return 16;
    return 0;
}

__declspec(noinline) uint8_t GetAlphaBitsForFormat(uint32_t nFormat) {
    if (nFormat == 21) return 8;
    if (nFormat == 25) return 1;
    return 0;
}

struct CIntrusiveListNode {
    virtual ~CIntrusiveListNode();

    CIntrusiveListNode* m_pNext;
    CIntrusiveListNode* m_pPrev;
    CIntrusiveListNode** m_ppHead;

    CIntrusiveListNode() : m_pNext(0), m_pPrev(0), m_ppHead(0) {}

    void InsertAtHead(CIntrusiveListNode** ppHead) {
        m_ppHead = ppHead;
        m_pNext = *ppHead;
        m_pPrev = 0;
        if (m_pNext != 0) {
            m_pNext->m_pPrev = this;
        }
        *m_ppHead = this;
    }
};

struct CD3D9TextureFormatNode : public CIntrusiveListNode {
    virtual ~CD3D9TextureFormatNode();

    uint32_t m_nD3DFormat;
    uint8_t m_nColorBits;
    uint8_t m_nAlphaBits;
    uint8_t m_nPad16;
    uint8_t m_nPad17;
    uint32_t m_nUsageFlags;
};

struct CD3D9AdapterFormatList {
    uint8_t m_pad00[0x18];
    uint32_t m_nAdapterFormat;
    uint8_t m_pad1C[0x14];
    CIntrusiveListNode* m_pFormatListHead;
    uint32_t m_nFormatCount;

    void EnumerateTextureFormats(int32_t nAdapterHint);
};

void CD3D9AdapterFormatList::EnumerateTextureFormats(int32_t nAdapterHint) {
    m_pFormatListHead = 0;
    m_nFormatCount = 0;

    uint32_t nAdapter;
    if (nAdapterHint < 0 && g_pActiveDeviceContext != 0) {
        nAdapter = g_pActiveDeviceContext->m_nAdapterOrdinal;
    } else {
        nAdapter = 0;
    }

    for (uint32_t i = 0; i < 18; ++i) {
        if (g_pDirect3D9->CheckDeviceFormat(nAdapter, 1, m_nAdapterFormat, 0, 3, g_aCandidateTextureFormats[i]) == 0) {
            bool bRenderTarget = (g_pDirect3D9->CheckDeviceFormat(nAdapter, 1, m_nAdapterFormat, 1, 3, g_aCandidateTextureFormats[i]) == 0);
            CD3D9TextureFormatNode* pNode = new CD3D9TextureFormatNode();
            pNode->m_nD3DFormat = g_aCandidateTextureFormats[i];
            pNode->m_nColorBits = GetColorBitsForFormat(g_aCandidateTextureFormats[i]);
            pNode->m_nAlphaBits = GetAlphaBitsForFormat(g_aCandidateTextureFormats[i]);
            pNode->m_nPad16 = 0;
            pNode->m_nPad17 = 0;
            pNode->m_nUsageFlags = 0x403;
            if (bRenderTarget) {
                pNode->m_nUsageFlags = 0xc03;
            }
            pNode->InsertAtHead(&m_pFormatListHead);
            ++m_nFormatCount;
        }
    }
}
