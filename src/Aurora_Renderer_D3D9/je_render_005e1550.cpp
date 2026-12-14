// Function: je_render_005e1550
// Address:  0x005e1550 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:57.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1550
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for an Aurora D3D9 renderer light node class (`CAuroraRenderLightNode`, vtable slot 0 in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after saving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and copies `this` from ECX into ESI so the pointer survives the destructor invocation.
 * 2. Invokes the non-deleting class destructor (`CAuroraRenderLightNode::Destruct`), which tears down light-node resources and base scene-node state.
 * 3. Evaluates bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). When set (`delete` call site), invokes global `operator delete(this)` and adjusts ESP by 4 bytes (`__cdecl`). When clear, skips heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack allocation beyond saved ESI).
 * - Polymorphic deletion of this light node dispatches through vtable slot 0 directly to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CAuroraRenderLightNode {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraRenderLightNode::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
