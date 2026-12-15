// Function: je_render_0060c330
// Address:  0x0060c330 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:56.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c330
/*
 * Notes:
 * Destructor (`CAuroraRenderObserver::~CAuroraRenderObserver`) in the Direct3D 9 Aurora renderer subsystem (`Aurora_Renderer_D3D9.cpp`). Safely detaches the observer object from its owning `CExoArrayList<CAuroraRenderObserver*>` container upon destruction.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the observer object being destroyed.
 * - `+0x00` (`m_pOwnerList`, `CAuroraRenderObserverList*`): Back-pointer to the owning array list (`NULL` if detached or never registered).
 * 
 * Algorithm and Side Effects:
 * - Checks whether `m_pOwnerList` at `[this+0x00]` is non-null.
 * - If non-null, invokes `m_pOwnerList->Remove(this)` (`0x005AB220`), which performs a linear scan over the list's pointer array, compacts subsequent entries left by one slot, and decrements the list count.
 * - If `m_pOwnerList` is `NULL`, skips the removal call and returns cleanly.
 * 
 * Compiler Codegen Notes:
 * - Because `Remove` takes a `const` reference parameter (`CAuroraRenderObserver* const&`) and `this` is a non-lvalue pointer, MSVC .NET 2003 (`/O2 /Ob2 /Oy`) allocates a 4-byte stack slot via `push ecx`, spills `this` into `[esp]`, passes `lea eax, [esp]; push eax` to `Remove`, and cleans up with `pop ecx; ret` — matching all 11 instructions (23 bytes) exactly.
 */

#include "je_common.h"

struct CAuroraRenderObserver;

struct CAuroraRenderObserverList {
    void Remove(CAuroraRenderObserver* const& pObserver);
};

struct CAuroraRenderObserver {
    CAuroraRenderObserverList* m_pOwnerList;

    ~CAuroraRenderObserver();
};

CAuroraRenderObserver::~CAuroraRenderObserver() {
    if (m_pOwnerList != 0) {
        m_pOwnerList->Remove(this);
    }
}
