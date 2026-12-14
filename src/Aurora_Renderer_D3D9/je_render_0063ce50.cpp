// Function: je_render_0063ce50
// Address:  0x0063ce50 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:17:16.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063ce50
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for an Aurora D3D9 shader/resource object class (`CAuroraD3D9ShaderResource`, vtable slot 0 in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after preserving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Saves ESI on the stack and copies `this` from ECX into ESI so the pointer survives the destructor invocation.
 * 2. Calls the non-deleting class destructor (`CAuroraD3D9ShaderResource::Destruct`), which releases D3D9 shader/resource handles and unwinds base-class state.
 * 3. Checks bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). When set (`delete` call site), passes `this` to global `operator delete` and cleans up the 4-byte `__cdecl` stack argument. When clear, omits heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack allocation beyond saved ESI).
 * - Polymorphic deletion of this D3D9 resource object dispatches through vtable slot 0 directly to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CAuroraD3D9ShaderResource {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraD3D9ShaderResource::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
