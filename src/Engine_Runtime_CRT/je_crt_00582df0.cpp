// Function: je_crt_00582df0
// Address:  0x00582df0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:05.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582df0
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for the Aurora GUI splash screen panel class (`CSWGuiSplash`, associated with the splash/startscene/LabelScene UI layout and vtable slot 0).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after preserving ESI, and cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Saves ESI on the stack and copies ECX (`this`) into ESI so the object pointer persists across the destructor call.
 * 2. Calls the non-deleting class destructor (`CSWGuiSplash::Destruct`), which restores the class vtable pointer, deletes the owned child object pointer at offset +0xe8 if non-null via its virtual deleting destructor, and unwinds base-class state under an SEH frame.
 * 3. Evaluates bit 0 of `nFlags` (`test byte ptr [esp+0x8], 1`). If set (standard `delete pSplash` call site), passes `this` to global `operator delete` and adjusts ESP by 4 bytes (`__cdecl`). If clear, skips heap deallocation.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - Exact 30-byte MSVC 7.1 `/O2` scalar deleting destructor thunk (11 instructions, zero local stack frame beyond saved ESI).
 * - Polymorphic deletion of the splash screen GUI panel dispatches through vtable slot 0 directly to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CSWGuiSplash {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CSWGuiSplash::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
