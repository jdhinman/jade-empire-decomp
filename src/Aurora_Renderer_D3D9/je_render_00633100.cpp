// Function: je_render_00633100
// Address:  0x00633100 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:41.876Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633100
/*
 * Notes:
 * Destructor `CAuroraRenderElementArray::~CAuroraRenderElementArray` (VA `0x00633100`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`), takes no stack arguments, returns `void`, and requires zero local stack frame or callee-saved registers.
 * 
 * Algorithm and side effects:
 * 1. Loads the owned polymorphic element array pointer `m_pElements` from `[ecx+0x0]`.
 * 2. If `m_pElements == nullptr`, returns immediately without touching the heap.
 * 3. Otherwise, inspects the MSVC array-cookie element count stored 4 bytes before the array base (`[ecx-0x4]`):
 *    - If the element count is non-zero, invokes the virtual vector deleting destructor via vtable slot 0 (`push 0x3; call DWORD PTR [eax]`, where flag `0x3 = 1 | 2` requests both per-element destruction and heap deallocation).
 *    - If the element count is zero, frees the raw cookie-prefixed allocation directly via `operator delete(p - 4)` (`0x006b2306`) and pops the argument.
 * 
 * Edge cases and codegen notes:
 * - Safely handles both null array pointers and zero-length `new T[0]` allocations.
 * - Compiles cleanly under MSVC 7.1 `/O2 /Oy` with 14/14 exact instruction parity and `stack_delta == 0`.
 */

#include "je_common.h"

class CAuroraRenderElement {
public:
    virtual ~CAuroraRenderElement();
};

class CAuroraRenderElementArray {
public:
    CAuroraRenderElement* m_pElements;

    ~CAuroraRenderElementArray();
};

CAuroraRenderElementArray::~CAuroraRenderElementArray() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
