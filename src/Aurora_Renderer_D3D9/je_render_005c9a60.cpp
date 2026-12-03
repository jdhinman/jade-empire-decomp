// Function: je_render_005c9a60
// Address:  0x005c9a60 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:40.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9a60
/*
 * Notes:
 * Queries the active Direct3D 9 depth-stencil surface from the global IDirect3DDevice9 pointer via GetDepthStencilSurface (vtable +0xa0, slot 40). On failure (HRESULT < 0), writes 0 to *pStencilBits and returns. On success, calls IDirect3DSurface9::GetDesc (vtable +0x30, slot 12) into a 0x20-byte D3DSURFACE_DESC at [esp+0x4] (with pSurface at [esp+0x0], total local frame 0x24 bytes). If desc.Format == 0x4b (D3DFMT_D24S8), writes 8 to *pStencilBits; otherwise leaves *pStencilBits unmodified, and calls IUnknown::Release (vtable +0x8, slot 2) on pSurface before returning. ABI: __cdecl taking uint32_t* pStencilBits ([esp+0x28] after frame allocation, plain ret). Codegen note: writing an early return on desc.Format != 0x4b with Release() on both paths causes MSVC to tail-merge Release() and hoist mov eax,[esp]; push eax above jne, shifting the subsequent pStencilBits load to [esp+0x2c]. Edge cases: assumes non-null pStencilBits and relies on caller pre-initialization when a non-D24S8 depth format is active.
 */

#include "je_common.h"
#include <windows.h>

struct D3DSurfaceDesc {
    uint32_t Format;
    uint32_t Type;
    uint32_t Usage;
    uint32_t Pool;
    uint32_t MultiSampleType;
    uint32_t MultiSampleQuality;
    uint32_t Width;
    uint32_t Height;
};

struct IDirect3DSurface9Lite {
    virtual HRESULT __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetDevice(void** ppDevice) = 0;
    virtual HRESULT __stdcall SetPrivateData(void* refguid, const void* pData, DWORD SizeOfData, DWORD Flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(void* refguid, void* pData, DWORD* pSizeOfData) = 0;
    virtual HRESULT __stdcall FreePrivateData(void* refguid) = 0;
    virtual DWORD __stdcall SetPriority(DWORD PriorityNew) = 0;
    virtual DWORD __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual DWORD __stdcall GetType() = 0;
    virtual HRESULT __stdcall GetContainer(void* riid, void** ppContainer) = 0;
    virtual HRESULT __stdcall GetDesc(D3DSurfaceDesc* pDesc) = 0;
};

struct IDirect3DDevice9Lite {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0;
    virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0;
    virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0;
    virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0;
    virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0;
    virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0;
    virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0;
    virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0;
    virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0;
    virtual void __stdcall Slot29() = 0;
    virtual void __stdcall Slot30() = 0;
    virtual void __stdcall Slot31() = 0;
    virtual void __stdcall Slot32() = 0;
    virtual void __stdcall Slot33() = 0;
    virtual void __stdcall Slot34() = 0;
    virtual void __stdcall Slot35() = 0;
    virtual void __stdcall Slot36() = 0;
    virtual void __stdcall Slot37() = 0;
    virtual void __stdcall Slot38() = 0;
    virtual void __stdcall Slot39() = 0;
    virtual HRESULT __stdcall GetDepthStencilSurface(IDirect3DSurface9Lite** ppZStencilSurface) = 0;
};

extern IDirect3DDevice9Lite* g_pD3DDevice;

void __cdecl sub_005c9a60(uint32_t* pStencilBits)
{
    IDirect3DSurface9Lite* pSurface;
    D3DSurfaceDesc desc;
    if (g_pD3DDevice->GetDepthStencilSurface(&pSurface) < 0) {
        *pStencilBits = 0;
        return;
    }
    pSurface->GetDesc(&desc);
    if (desc.Format != 0x4b) {
        pSurface->Release();
        return;
    }
    *pStencilBits = 8;
    pSurface->Release();
}
