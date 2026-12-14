// Function: je_crt_005829f0
// Address:  0x005829f0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:10:42.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005829f0
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for the Aurora GUI panel class (vtable slot 0 in Engine_Runtime_CRT / GUI panel hierarchy).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x8]` after saving ESI, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and caches the `this` pointer from ECX into ESI so it survives the subsequent destructor call.
 * 2. Invokes the class's non-deleting destructor (`CSWGuiScreenPanel::Destruct`), which tears down embedded member objects (including sub-objects at offsets +0xc80 and +0xa84) under an SEH unwind frame.
 * 3. Tests bit 0 (`nFlags & 1`) using a byte test on `[esp+0x8]`. When invoked via `delete pPanel`, the compiler passes `nFlags = 1`, causing the thunk to call global `operator delete(this)` and adjust the stack by 4 bytes (`__cdecl`). When invoked as a base-class or non-deleting virtual destructor call (`nFlags = 0`), heap deallocation is skipped.
 * 4. Restores ESI and returns `this` in EAX.
 * 
 * Edge cases and codegen notes:
 * - This 30-byte thunk matches standard MSVC 7.1 `/O2` scalar deleting destructor emission (`push esi; mov esi, ecx; call ~T; test byte ptr [esp+8], 1; je skip; push esi; call operator delete; add esp, 4; mov eax, esi; pop esi; ret 4`).
 * - Safe to hook or inspect for GUI panel lifetime tracking; note that callers invoking `delete` on a polymorphic GUI panel pointer dispatch directly through vtable slot 0 to this thunk.
 */

#include <stddef.h>

void operator delete(void* pMemory);

class CSWGuiScreenPanel {
public:
    void Destruct();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CSWGuiScreenPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    Destruct();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
