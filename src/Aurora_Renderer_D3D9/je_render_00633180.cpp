// Function: je_render_00633180
// Address:  0x00633180 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:44:04.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633180
/*
 * Notes:
 * MSVC-generated scalar deleting destructor (`CAuroraRenderNode::ScalarDeletingDestructor`, `__thiscall` with 1 stack argument) residing at vtable slot 0 of the vtable at `0x0070D9D8`. It executes the class destructor body — resetting the vtable pointer and decrementing the static live-instance counter at `0x007EE0E8` — and optionally frees the object storage via `operator delete` (`0x006B2306`) when bit 0 of the deletion flags is set.
 * 
 * Parameters and globals:
 * - `this` (`ecx`): `CAuroraRenderNode*` instance being destroyed.
 * - `unsigned int nFlags` (`[esp+0x4]`): MSVC deleting-destructor bitmask (`bit 0` = invoke `operator delete(this)`).
 * - `g_renderNodeVTable` (`0x0070D9D8`): class vtable whose slot 0 points back to `0x00633180`.
 * - `g_nRenderNodeCount` (`0x007EE0E8`): global/static counter tracking live instances of this D3D9 renderer class.
 * 
 * Algorithm and side effects:
 * 1. Preserves `this` in `esi` and restores `this->m_pVTable = &g_renderNodeVTable`.
 * 2. Decrements `g_nRenderNodeCount` by `1`.
 * 3. Tests `nFlags & 1`; when non-zero, invokes `operator delete(this)` (`0x006B2306`).
 * 4. Returns `this` in `eax` and cleans 4 bytes (`ret 0x4`).
 * 
 * Compiler codegen notes:
 * - Under MSVC .NET 2003 (`/O2`), the constant `1` is hoisted into `eax` (`mov eax, 1`) and shared between the counter decrement (`sub DWORD PTR ds:[0x7EE0E8], eax`) and the flag bit test (`test BYTE PTR [esp+0x8], al`), saving code bytes over separate `dec` and `test imm8` instructions.
 */

#include "je_common.h"

struct CRenderNodeVTable {
    void* m_pScalarDeletingDtor;
};

extern CRenderNodeVTable g_renderNodeVTable;
extern int g_nRenderNodeCount;

class CAuroraRenderNode {
public:
    CRenderNodeVTable* m_pVTable;

    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraRenderNode::ScalarDeletingDestructor(unsigned int nFlags) {
    m_pVTable = &g_renderNodeVTable;
    --g_nRenderNodeCount;
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
