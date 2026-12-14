// Function: je_game_00592170
// Address:  0x00592170 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:08.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592170
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for a large BioWare game panel class (`CSWGameDialogPanel`, vtable slot 0 in `BioWare_GameLogic.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after saving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and caches `this` from ECX into ESI across the destructor invocation.
 * 2. Calls the non-deleting class destructor (`CSWGameDialogPanel::Destruct`), which restores the class vtable pointer, deletes the owned sub-object pointer at offset +0x2ad0 if non-null, and unwinds 21 SEH-tracked sub-objects and base-class state.
 * 3. Evaluates bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). When set (`delete` call site), passes `this` to global `operator delete` and pops the 4-byte `__cdecl` argument. When clear, omits heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack allocation beyond saved ESI).
 * - Polymorphic deletion of this panel dispatches through vtable slot 0 directly to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CSWGameDialogPanel {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CSWGameDialogPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
