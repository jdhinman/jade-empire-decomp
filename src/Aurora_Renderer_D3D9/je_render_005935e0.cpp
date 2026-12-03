// Function: je_render_005935e0
// Address:  0x005935e0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:08.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005935e0
/*
 * Notes:
 * Purpose: Constructor (`sub_005935e0`, 166 bytes, `Aurora_Renderer_D3D9.cpp`) for an Aurora D3D9 vertex/geometry buffer resource object, called by `je_render_005964d0`. It initializes base and derived fields, computes the combined vertex stride from a format descriptor, and invokes three member initialization routines against the D3D9 device and optional initial data pointer.
 * 
 * Struct Layout (size >= 0x28 bytes):
 * - `+0x00`: vtable pointer (overwritten to derived vftable after constructing `AuroraD3D9ResourceBase`)
 * - `+0x04`: `m_nBufferHandle` (zeroed to 0; likely D3D9 buffer interface pointer)
 * - `+0x08`: `m_nDeclHandle` (zeroed to 0; likely vertex declaration or auxiliary handle)
 * - `+0x0c`: `m_nStateFlags` (zeroed to 0 first in constructor body)
 * - `+0x10`: `m_nVertexCount` (initialized from `nVertexCount`, arg1 at `[esp+0x1c]`)
 * - `+0x14`: `m_nPrimitiveInfo` (initialized from `nPrimitiveInfo`, arg2 at `[esp+0x20]`)
 * - `+0x18`: `m_nVertexFormat` (initialized from `nVertexFormat`, arg3 at `[esp+0x24]`)
 * - `+0x1c`: `m_nVertexStride` (sum of zero-extended `uint8_t` results from `je_game_00593070(nVertexFormat)` and `je_game_00592fe0(nVertexFormat)`)
 * - `+0x20`: `m_nUsageFlags` (initialized from `nUsageFlags`, arg5 at `[esp+0x2c]`)
 * - `+0x24`: `m_nPoolFlags` (initialized from `nPoolFlags`, arg4 at `[esp+0x28]`)
 * 
 * ABI & Codegen Rationale:
 * - Uses standard MSVC .NET 2003 `__thiscall` constructor ABI (`this` in `ecx`, 7 stack arguments cleaned with `ret 0x1c`, returns `this` in `eax`).
 * - Under `/EHsc`, inheriting from a polymorphic base class with a non-trivial virtual destructor emits the single `fs:0x0` SEH frame (`push -1`, handler, `this` spill at `[esp+0x8]`) and transitions the EH unwind state to `0` (`mov [esp+0x14], eax`) immediately after base construction so any exception thrown in `je_render_00593300`/`je_render_005931e0`/`je_render_005934c0` destroys the base subobject.
 * - `je_game_00593070` (L26) and `je_game_00592fe0` (L29) are adjacent non-static `__cdecl` functions defined earlier in `Aurora_Renderer_D3D9.cpp`. Because they are non-static, arguments are passed on the stack and cleaned together via deferred `add esp, 0x8`; because they are pure leaf functions visible in the same translation unit, VC7.1 interprocedural register analysis preserves `ecx` across L26 (avoiding reload of `nVertexFormat`) and `edx` across L29 (preserving the first `movzx edx, al` result) without adding memory-aliasing barriers.
 * 
 * Edge Cases & Modding Notes:
 * - Both format-size helpers return `uint8_t` values zero-extended to 32-bit (`movzx`), so each component size is capped at 255 bytes and their sum at 510 bytes.
 * - The device pointer (`pDevice`, arg6) is reused across all three initialization calls (`je_render_00593300`, `je_render_005931e0`, `je_render_005934c0`), while `pInitialData` (arg7) is forwarded only to the third call. Modders altering vertex formats must ensure both format-size helpers and the declaration/buffer builders stay synchronized.
 */

#include "je_common.h"

__declspec(noinline) uint8_t CalcPrimaryVertexFormatSize(uint32_t nFormat) {
    return (uint8_t)((nFormat & 63) + 12);
}

__declspec(noinline) uint8_t CalcSecondaryVertexFormatSize(uint32_t nFormat) {
    return (uint8_t)((nFormat & 63) + 4);
}

struct AuroraD3D9ResourceBase {
    AuroraD3D9ResourceBase() {}
    virtual ~AuroraD3D9ResourceBase();
};

struct sub_005935e0 : public AuroraD3D9ResourceBase {
    uint32_t m_nBufferHandle;
    uint32_t m_nDeclHandle;
    uint32_t m_nStateFlags;
    uint32_t m_nVertexCount;
    uint32_t m_nPrimitiveInfo;
    uint32_t m_nVertexFormat;
    uint32_t m_nVertexStride;
    uint32_t m_nUsageFlags;
    uint32_t m_nPoolFlags;

    sub_005935e0(uint32_t nVertexCount, uint32_t nPrimitiveInfo, uint32_t nVertexFormat, uint32_t nPoolFlags, uint32_t nUsageFlags, void* pDevice, void* pInitialData);
    void CreateVertexDeclaration(void* pDevice);
    void CreateDeviceBuffer(void* pDevice);
    void UploadInitialData(void* pDevice, void* pInitialData);
};

sub_005935e0::sub_005935e0(uint32_t nVertexCount, uint32_t nPrimitiveInfo, uint32_t nVertexFormat, uint32_t nPoolFlags, uint32_t nUsageFlags, void* pDevice, void* pInitialData)
{
    m_nStateFlags = 0;
    m_nBufferHandle = 0;
    m_nDeclHandle = 0;
    m_nVertexCount = nVertexCount;
    m_nPrimitiveInfo = nPrimitiveInfo;
    m_nVertexFormat = nVertexFormat;
    m_nPoolFlags = nPoolFlags;
    m_nVertexStride = (uint32_t)CalcPrimaryVertexFormatSize(nVertexFormat) + (uint32_t)CalcSecondaryVertexFormatSize(nVertexFormat);
    m_nUsageFlags = nUsageFlags;
    CreateVertexDeclaration(pDevice);
    CreateDeviceBuffer(pDevice);
    UploadInitialData(pDevice, pInitialData);
}
