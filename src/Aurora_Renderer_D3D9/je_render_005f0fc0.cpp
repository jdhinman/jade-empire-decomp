// Function: je_render_005f0fc0
// Address:  0x005f0fc0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:11:50.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f0fc0
/*
 * Notes:
 * Role & Subsystem:
 * Dynamic array destructor (`CAuroraRenderElementArray::~CAuroraRenderElementArray`, `CExoArrayList<CAuroraRenderElement>` teardown) in `Aurora_Renderer_D3D9.cpp` that destroys and deallocates a heap-allocated `new[]` buffer of 12-byte objects with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to `CAuroraRenderElementArray`.
 * - `this + 0x00`: `m_pElements` (`CAuroraRenderElement*`) — pointer to the first element of the `new[]`-allocated array; the 4-byte MSVC array-length cookie sits at `m_pElements - 4`.
 * - `sizeof(CAuroraRenderElement) == 0x0C` (12 bytes), with element destructor at `0x005AB1B0`.
 * 
 * Algorithm & Side Effects:
 * Loads `m_pElements` from `[ecx]`. If non-null, reads the element count cookie from `[m_pElements - 4]`, calls CRT `__ehvec_dtor(m_pElements, 0xC, count, 0x005AB1B0)` (`0x006B2816`) to destroy each 12-byte element in reverse order, and then frees the raw cookie-prefixed allocation `m_pElements - 4` via `operator delete[]` (`0x006B2306`). If `m_pElements` is `NULL`, returns immediately.
 * 
 * Edge Cases & Invariants:
 * Null-safe when `m_pElements == NULL`. Does not zero `m_pElements` after freeing because the owning container itself is being destroyed. Assumes `m_pElements` was allocated with matching `new CAuroraRenderElement[n]` so the 4-byte count cookie at `[eax - 4]` is valid.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `delete[] m_pElements` on a 12-byte class with a user-declared destructor lowers directly to a null check (`test eax, eax; je`), reading the cookie `[eax-4]`, saving `eax-4` in `ESI`, invoking `__stdcall __ehvec_dtor`, and freeing `ESI` via `__cdecl operator delete[]` (`add esp, 4; pop esi; ret`).
 */

#include "je_common.h"

class CAuroraRenderElement {
public:
    ~CAuroraRenderElement();

    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
};

class CAuroraRenderElementArray {
public:
    CAuroraRenderElement* m_pElements;

    ~CAuroraRenderElementArray();
};

CAuroraRenderElementArray::~CAuroraRenderElementArray() {
    delete[] m_pElements;
}
