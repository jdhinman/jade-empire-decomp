// Function: je_render_005c8c80
// Address:  0x005c8c80 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:20:53.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8c80
/*
 * Notes:
 * Subsystem: Aurora D3D9 Device Capability Probing (`DetectD3D9HardwareCaps`, Aurora_Renderer_D3D9.cpp).
 * Role: Queries the active Direct3D 9 device (`g_pD3D9Device`) via `IDirect3DDevice9::GetDeviceCaps` into a 304-byte `D3DCAPS9` structure and populates the global renderer feature bitmask `g_nRenderCaps` (`0x7ed6a4`) based on supported pixel/vertex shader versions and texture capabilities.
 * 
 * Globals & Key Struct Offsets:
 * - `g_pD3D9Device` (`0x76f4f8`): `IDirect3DDevice9*` (COM vtable `+0x1c` = `GetDeviceCaps`).
 * - `g_nRenderCaps` (`0x7ed6a4`): renderer capability bitmask updated in place:
 *   - Always sets `0x0007`, `0x0040`, and `0xc000`.
 *   - Bit `0x0008`: set when `PixelShaderVersion >= 1` (`+0xcc`).
 *   - Bit `0x0010`: set when `TextureCaps & 0x800` (`D3DPTEXTURECAPS_CUBEMAP`, `+0x3c`).
 *   - Bit `0x0080`: set when `VertexShaderVersion >= 0xfffe0101` (`D3DVS_VERSION(1,1)`, `+0xc4`).
 *   - Bit `0x0100`: set when `TextureOpCaps & 0x400` (`+0x40`).
 *   - Bit `0x0400`: set when `PixelShaderVersion >= 0xffff0100` (`D3DPS_VERSION(1,0)`, `+0xcc`).
 * 
 * Algorithm & Modding Hooks:
 * Sets baseline bits `0x7`, queries `GetDeviceCaps(&caps)` (`sub esp, 0x130`), accumulates each conditional capability bit in `eax`, combines `0x400 | 0xc000` (`or ah, 0xc4`) vs `0xc000` (`or ah, 0xc0`), and writes back to `g_nRenderCaps`. Modders testing legacy shader fallbacks or forcing feature bits on modern D3D9 wrappers (e.g. DXVK) can override `g_nRenderCaps` (`0x7ed6a4`) after initialization.
 */

struct SD3D9Caps {
    unsigned int m_pad00[0xf];        // +0x00..+0x3b (60 bytes)
    unsigned int m_nTextureCaps;      // +0x3c (byte +0x3d bit 0x08 = 0x800)
    unsigned int m_nTextureOpCaps;    // +0x40 (byte +0x41 bit 0x04 = 0x400)
    unsigned int m_pad44[0x20];       // +0x44..+0xc3 (128 bytes)
    unsigned int m_nVertexShaderVer;  // +0xc4
    unsigned int m_nMaxVSConst;       // +0xc8
    unsigned int m_nPixelShaderVer;   // +0xcc
    unsigned int m_padD0[0x18];       // +0xd0..+0x12f (96 bytes; total 0x130 = 304)
};

class ID3D9Device {
public:
    virtual void __stdcall V00();
    virtual void __stdcall V04();
    virtual void __stdcall V08();
    virtual void __stdcall V0c();
    virtual void __stdcall V10();
    virtual void __stdcall V14();
    virtual void __stdcall V18();
    virtual int __stdcall GetDeviceCaps(SD3D9Caps* pCaps); // +0x1c
};

extern ID3D9Device* g_pD3D9Device;
extern unsigned int g_nRenderCaps;

void DetectD3D9HardwareCaps() {
    g_nRenderCaps |= 0x7;
    SD3D9Caps caps;
    g_pD3D9Device->GetDeviceCaps(&caps);
    if (caps.m_nPixelShaderVer >= 1) {
        g_nRenderCaps |= 0x8;
    }
    if (caps.m_nTextureCaps & 0x800) {
        g_nRenderCaps |= 0x10;
    }
    g_nRenderCaps |= 0x40;
    if (caps.m_nVertexShaderVer >= 0xfffe0101u) {
        g_nRenderCaps |= 0x80;
    }
    if (caps.m_nTextureOpCaps & 0x400) {
        g_nRenderCaps |= 0x100;
    }
    if (caps.m_nPixelShaderVer >= 0xffff0100u) {
        g_nRenderCaps |= 0x400;
    }
    g_nRenderCaps |= 0xc000;
}
