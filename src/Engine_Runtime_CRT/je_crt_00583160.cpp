// Function: je_crt_00583160
// Address:  0x00583160 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:19.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583160
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for an Aurora GUI scene panel class (`CSWGuiScenePanel`, vtable slot 0 in the GUI panel hierarchy).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after saving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and moves `this` from ECX into ESI to keep it live across the destructor call.
 * 2. Invokes the non-deleting class destructor (`CSWGuiScenePanel::Destruct`), which tears down the embedded sub-object at offset +0xd4 and then runs the base GUI panel destructor under an SEH unwind frame.
 * 3. Tests bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). When set (such as from a `delete` expression on a polymorphic pointer), passes `this` to global `operator delete` and pops the 4-byte `__cdecl` argument. When clear, omits heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack allocation beyond saved ESI).
 * - Dispatched through vtable slot 0 whenever a polymorphic GUI panel pointer of this type is destroyed.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CSWGuiScenePanel {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CSWGuiScenePanel::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
