// Function: je_crt_00583c10
// Address:  0x00583c10 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:30.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583c10
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for a large Aurora GUI HUD panel class (`CSWGuiHudPanel`, vtable slot 0 in the GUI panel hierarchy).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after saving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and copies `this` from ECX into ESI so it remains available after the destructor call.
 * 2. Calls the non-deleting class destructor (`CSWGuiHudPanel::Destruct`), which restores the class vtable pointer, deletes the owned sub-panel pointer at offset +0x4008 if non-null via its virtual deleting destructor, detaches resources via the member pointer at +0x28, and unwinds 27 SEH-tracked sub-objects.
 * 3. Checks bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). When set (`delete` call site), invokes global `operator delete(this)` and cleans up the 4-byte `__cdecl` stack argument. When clear, skips heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack allocation beyond saved ESI).
 * - Polymorphic deletion of this HUD panel dispatches through vtable slot 0 directly to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CSWGuiHudPanel {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CSWGuiHudPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
