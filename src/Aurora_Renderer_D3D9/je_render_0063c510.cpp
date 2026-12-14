// Function: je_render_0063c510
// Address:  0x0063c510 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:58.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c510
/*
 * Notes:
 * CAurD3D9DynamicMesh::CAurD3D9DynamicMesh (Aurora_Renderer_D3D9.cpp, 0x0063C510, 42B) is the derived constructor for a multiple-inheritance Direct3D 9 mesh/render-object class.
 * 
 * Parameters & Class Layout:
 * - `this` (ECX): newly allocated `CAurD3D9DynamicMesh` instance (`__thiscall`, 1 stack argument, returns `this` in `eax`).
 * - `pOwner` (`[esp+0x4]`): owner/context pointer forwarded to the base constructor `CAurD3D9MeshBase::CAurD3D9MeshBase(void*)` (0x0063A1C0).
 * - Object layout:
 *   - `+0x00`: primary base (`CAurRenderPrimaryBase`) vtable pointer, overwritten with derived vtable `0x0070DD28`.
 *   - `+0x44`: secondary base (`IAurRenderDeviceListener`) vtable pointer, overwritten with derived secondary vtable `0x0070DC30`.
 *   - `+0x134`: `uint32_t m_nMeshMode` (or dynamic/active flag) initialized to `1`.
 * 
 * Algorithm & Callers:
 * 1. Invokes base constructor 0x0063A1C0 with `pOwner`.
 * 2. Installs the derived primary vtable at `[this+0x00]` and derived secondary vtable at `[this+0x44]`.
 * 3. Sets `m_nMeshMode = 1` at `[this+0x134]` and returns `this`.
 * Called from the factory/allocation path at 0x0063C970.
 * 
 * Edge Cases & Codegen:
 * Because `CAurD3D9MeshBase` has no non-trivial destructor requiring EH unwind in this constructor, MSVC 7.1 `/O2 /EHsc` omits the `fs:[0]` SEH frame completely and saves `this` in `esi`, scheduling `mov eax, [esp+4]` before `push esi; push eax; mov esi, ecx; call`.
 */

#include "je_common.h"

class CAurRenderPrimaryBase {
public:
    virtual void Release();
    uint8_t m_pad04[0x40];
};

class IAurRenderDeviceListener {
public:
    virtual void OnDeviceEvent();
};

class CAurD3D9MeshBase : public CAurRenderPrimaryBase, public IAurRenderDeviceListener {
public:
    CAurD3D9MeshBase(void* pOwner);
    uint8_t m_pad48[0xEC];
};

class CAurD3D9DynamicMesh : public CAurD3D9MeshBase {
public:
    uint32_t m_nMeshMode;

    CAurD3D9DynamicMesh(void* pOwner);
    virtual void Release();
    virtual void OnDeviceEvent();
};

CAurD3D9DynamicMesh::CAurD3D9DynamicMesh(void* pOwner)
    : CAurD3D9MeshBase(pOwner) {
    m_nMeshMode = 1;
}
