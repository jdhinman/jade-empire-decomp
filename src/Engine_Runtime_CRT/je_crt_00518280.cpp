// Function: je_crt_00518280
// Address:  0x00518280 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:59:37.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518280
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CRuntimeSubsystem::ScalarDeletingDestructor`, VA `0x00518280`, 30 bytes) for a polymorphic runtime subsystem object in the Jade Empire engine.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, stack `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes on return (`ret 0x4`).
 * - Returns `this` in `eax` as required by the MSVC C++ ABI for deleting destructors.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi` so the object pointer survives across the non-virtual destructor call.
 * 2. Invokes the class's real destructor at `0x00517fd0` (`CRuntimeSubsystem::Destroy`) with `ecx = this` to tear down member resources and restore vtable pointers.
 * 3. Tests bit 0 (`nFlags & 1`) via `test BYTE PTR [esp+0x8], 0x1`; if set (indicating heap allocation deleted through `delete pObj`), pushes `esi` and calls global `operator delete` (`0x006b2306`) followed by `add esp, 4`.
 * 4. Moves `esi` into `eax`, restores `esi`, and returns.
 * 
 * Edge cases and codegen notes:
 * - When invoked via a stack-allocated or placement-new destructor path (`nFlags == 0`), memory deallocation is skipped while teardown still runs.
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact instruction-for-instruction parity (11/11 instructions).
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CRuntimeSubsystem {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CRuntimeSubsystem::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
