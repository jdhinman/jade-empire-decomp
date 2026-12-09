// Function: je_render_0059ac80
// Address:  0x0059ac80 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:18.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ac80
/*
 * Notes:
 * Role / Subsystem:
 * `SaveTextureToFile` is a Direct3D 9 renderer debug utility (`Aurora_Renderer_D3D9.cpp`) that dumps an engine texture resource to disk as `TexSave\<name>.dds` via D3DX, or logs a diagnostic message if no backing Direct3D device texture exists. Called from `0x005F6700`, `0x005F91B0`, and `0x006323F0`.
 * 
 * Parameters & Key Struct Offsets:
 * - `pTexture` (`[esp+0x4]`, `cdecl`): pointer to `CTextureResource`.
 * - `CTextureResource` virtual methods: `GetTextureData()` at vtable `+0x04` and `GetName()` at vtable `+0x58`.
 * - `CTextureData + 0x4C`: `int32_t m_nDeviceTextureIndex`, indexing into global `g_pDeviceTextures` (`0x0076FABC`, array of `IDirect3DBaseTexture9*`).
 * - Local stack frame (`0x104` bytes): `char szFileName[256]` plus a 4-byte MSVC 7.1 `/GS` security cookie (`0x00769DF4`) validated via `__security_check_cookie` (`0x006B2A40`).
 * - Callees: `sprintf` (`0x006B2F2B`), `D3DXSaveTextureToFileA` (`0x0069C5B6`, `__stdcall` with `D3DXIFF_DDS = 4`), and `DebugPrintf` (`0x00596CE0`).
 * 
 * Algorithm & Edge Cases:
 * Returns immediately if `pTexture` or `pTexture->GetTextureData()` is null. Otherwise fetches `pDeviceTex = g_pDeviceTextures[pTexture->GetTextureData()->m_nDeviceTextureIndex]` and `szName = pTexture->GetName()`. If `pDeviceTex` is non-null, formats `"TexSave\\%s.dds"` into `szFileName` and writes the DDS via `D3DXSaveTextureToFileA(szFileName, 4, pDeviceTex, NULL)`. Otherwise logs `"SaveTextureToFile(): No device texture for %s!\n"`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /GS` shrink-wraps `push edi`, hoists `push eax` (`szName`) ahead of `je` because both branches pass `szName` as their last stack argument, and emits two security-cookie epilogues (`pop edi; pop esi; mov ecx, [esp+0x100]` vs shared tail `mov ecx, [esp+0x104]; pop esi`), matching all 51 instructions cleanly.
 */

#include "je_common.h"

// Aurora_Renderer_D3D9.cpp - sub_0059ac80 (0x0059ac80, 161 bytes).
// Debug texture dump: resolves the device texture behind a scene object and
// writes it to "TexSave\<object name>.dds". A null texture goes to the D3D log.

#define V(n) virtual void v##n();

class CDevice;

class ITexture
{
public:
    V(0)
    virtual CDevice* GetDevice();
    V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21)
    virtual const char* GetName();
};

class CDevice
{
public:
    char m_pad[0x4C];
    int m_nTextureSlot;
};

// Device texture table indexed by the slot the object reports.
extern int* g_textureTable;

extern "C" int __cdecl sprintf(char* buffer, const char* format, ...);
extern "C" int __stdcall D3DXSaveTextureToFileA(const char* file, int format, int texture, int palette);
void __cdecl LogD3D(const char* format, ...);

void __cdecl SaveTextureToFile(ITexture* texture)
{
    char buffer[256];

    if (texture == 0)
        return;
    if (texture->GetDevice() == 0)
        return;

    int deviceTexture = g_textureTable[texture->GetDevice()->m_nTextureSlot];
    const char* name = texture->GetName();

    if (deviceTexture != 0)
    {
        sprintf(buffer, "TexSave\\%s.dds", name);
        D3DXSaveTextureToFileA(buffer, 4, deviceTexture, 0);
    }
    else
    {
        LogD3D("SaveTextureToFile(): No device texture for %s!\n", name);
    }
}
