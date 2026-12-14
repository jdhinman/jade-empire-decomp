// Function: je_res_00664db0
// Address:  0x00664db0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:19:54.506Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664db0
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CScriptSymbolTable::ScalarDeletingDestructor`, VA `0x00664db0`, 30 bytes) in the Aurora resource/scripting subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the non-virtual destructor `CScriptSymbolTable::Destroy` at `0x00664d90` with `ecx = this` to tear down symbol entries and restore vtables.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); when set, pushes `esi` and invokes global `operator delete` (`0x006b2306`), followed by `add esp, 4`.
 * 4. Moves `esi` into `eax`, restores `esi`, and returns.
 * 
 * Edge cases and codegen notes:
 * - Skips memory deallocation when `nFlags == 0`, supporting stack or embedded object teardown.
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CScriptSymbolTable {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CScriptSymbolTable::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
