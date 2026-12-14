// Function: je_render_005dee10
// Address:  0x005dee10 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:55.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dee10
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraD3D9RenderObject::CAuroraD3D9RenderObject (Aurora_Renderer_D3D9.cpp) is a derived D3D9 render-object constructor that delegates all initialization to its base class constructor and installs the derived vtable pointer.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the newly allocated object in ECX and four 32-bit stack arguments ([esp+0x4] through [esp+0x10], callee-cleaned via ret 0x10): pDevice, nFormat, nUsage, and nFlags. Key layout detail:
 * - +0x00 (vtable*): overwritten with the derived class vtable (0x0070A5F4) after base construction completes.
 * 
 * Algorithm & Side Effects:
 * Forwards all four arguments unchanged in right-to-left order to the base class constructor CAuroraD3D9RenderObjectBase::CAuroraD3D9RenderObjectBase (0x005DEB80), writes the derived vtable pointer to [this+0x00], and returns the constructed object pointer in EAX.
 * 
 * Edge Cases & Invariants:
 * No additional derived fields are initialized beyond the vtable overwrite, so no SEH unwind handler is emitted under /EHsc.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the compiler preserves `this` in ESI, pre-loads arguments 4 and 2 into EAX and EDX prior to pushing ESI, forwards all four arguments to the base constructor, sets `[esi]` to the derived vtable address, moves ESI to EAX, and returns via `ret 0x10` in 42 bytes.
 */

#include "je_common.h"

class CAuroraD3D9RenderObjectBase {
public:
    CAuroraD3D9RenderObjectBase(void* pDevice, uint32_t nFormat, uint32_t nUsage, uint32_t nFlags);
    virtual ~CAuroraD3D9RenderObjectBase();
};

class CAuroraD3D9RenderObject : public CAuroraD3D9RenderObjectBase {
public:
    CAuroraD3D9RenderObject(void* pDevice, uint32_t nFormat, uint32_t nUsage, uint32_t nFlags);
    virtual ~CAuroraD3D9RenderObject();
};

CAuroraD3D9RenderObject::CAuroraD3D9RenderObject(void* pDevice, uint32_t nFormat, uint32_t nUsage, uint32_t nFlags)
    : CAuroraD3D9RenderObjectBase(pDevice, nFormat, nUsage, nFlags) {
}
