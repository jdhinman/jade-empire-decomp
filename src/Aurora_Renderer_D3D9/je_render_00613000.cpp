// Function: je_render_00613000
// Address:  0x00613000 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:11:41.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613000
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraElementList::~CAuroraElementList` (VA 0x00613000, 38 bytes) in `Aurora_Renderer_D3D9.cpp`. Destructor for a dynamic array/list container holding heap-allocated 44-byte (`0x2c`) renderer elements with non-trivial destructors (`0x00611430`). Invokes the MSVC array vector-destructor helper and releases the underlying heap block.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CAuroraElementList*`): Owning container object.
 * - `this + 0x00` (`m_pElements`, `CAuroraRenderElement*`): Pointer to the array allocated via `new CAuroraRenderElement[N]`, preceded by MSVC's 4-byte element-count cookie at `[m_pElements - 4]`.
 * - Element size: `0x2c` (44 bytes); element destructor: `0x00611430` (`~CAuroraRenderElement()`).
 * 
 * Algorithm & Side Effects:
 * - Checks `m_pElements != NULL`. If null, returns immediately with no side effects.
 * - Reads the element count from `[m_pElements - 4]`, calls `__ehvec_dtor(m_pElements, 0x2c, count, ~CAuroraRenderElement)` (`0x006b2816`, `__stdcall`, callee cleans 16 bytes) to destroy each element in reverse order, and then frees the base allocation at `m_pElements - 4` via `operator delete[]` / `free` (`0x006b2306`, `__cdecl`, caller cleans 4 bytes).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - A single `delete[] m_pElements;` statement on a 44-byte class with a declared non-trivial destructor automatically emits the null guard, `lea esi, [eax-4]`, `__ehvec_dtor`, and `free(esi)` sequence identically.
 */

#include "je_common.h"

class CAuroraRenderElement {
public:
    uint8_t m_pad00[0x2c];
    ~CAuroraRenderElement();
};

class CAuroraElementList {
public:
    CAuroraRenderElement* m_pElements;
    ~CAuroraElementList();
};

CAuroraElementList::~CAuroraElementList() {
    delete[] m_pElements;
}
