// Function: je_render_005c0260
// Address:  0x005c0260 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:52:06.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0260
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor (`CResRenderAsset::CResRenderAsset`) in `Aurora_Renderer_D3D9.cpp` for a `CRes`-derived render asset resource class, invoked by the resource factory (`0x0064FE20`) when instantiating a new resource object for the Aurora resource manager.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to the newly allocated `CResRenderAsset` instance (size >= `0x34` bytes).
 * - `0x000`: vtable pointer, overwritten with `CResRenderAsset::vftable` (`0x00708A44`) after base construction.
 * - `0x000..0x027`: `CRes` base subobject, initialized by `CRes::CRes()` (`0x006554A0`).
 * - `0x020`: `CRes::m_nResFlags` (`uint32_t`) — resource state/ownership flag overridden to `1` in the derived constructor body.
 * - `0x028`: `m_pData` (`void*`) — derived asset payload pointer, zero-initialized.
 * - `0x02C`: `m_nDataSize` (`uint32_t`) — asset payload size or count, zero-initialized.
 * - `0x030`: `m_nLoadedState` (`uint32_t`) — derived loaded/ready state, zero-initialized.
 * - Return (`EAX`, `CResRenderAsset*`): returns `this` per C++ constructor ABI.
 * 
 * Algorithm & Side Effects:
 * Saves `this` in `ESI`, invokes base constructor `CRes::CRes()` (`0x006554A0`), zero-initializes the three derived 32-bit fields at `+0x28`, `+0x2C`, and `+0x30`, installs the derived vtable pointer (`0x00708A44`) at `[this]`, sets `m_nResFlags` (`+0x20`) to `1`, and returns `this` in `EAX`.
 * 
 * Edge Cases & Invariants:
 * Because `CRes::CRes()` is non-throwing and no member subobjects have destructors, no SEH unwind frame (`fs:[0]`) is installed.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `xor eax, eax` is shared across the three zero stores (`+0x28`, `+0x2C`, `+0x30`), and MSVC schedules the vtable store (`mov DWORD PTR [esi], <vftable>`) immediately before `mov DWORD PTR [esi+0x20], 0x1`, finishing with `mov eax, esi; pop esi; ret`.
 */

#include "je_common.h"

class CRes {
public:
    CRes() throw();
    virtual void OnResourceLoaded();

    unsigned char m_aResHeader[0x1C]; // 0x04..0x1F
    uint32_t m_nResFlags;             // 0x20
    uint32_t m_nResPad;               // 0x24
};

class CResRenderAsset : public CRes {
public:
    CResRenderAsset();
    virtual void OnResourceLoaded();

    void* m_pData;                    // 0x28
    uint32_t m_nDataSize;             // 0x2C
    uint32_t m_nLoadedState;          // 0x30
};

CResRenderAsset::CResRenderAsset()
    : m_pData(0)
    , m_nDataSize(0)
    , m_nLoadedState(0)
{
    m_nResFlags = 1;
}
