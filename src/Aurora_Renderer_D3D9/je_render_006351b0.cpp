// Function: je_render_006351b0
// Address:  0x006351b0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:19:56.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006351b0
/*
 * Notes:
 * Subsystem & Role:
 * `ReleaseAllRenderResources` (`Aurora_Renderer_D3D9.cpp`, VA `0x006351b0`, 51 bytes) is a free cleanup routine in the D3D9 renderer subsystem that destroys every live polymorphic render resource tracked in a global dynamic pointer array, popping from back to front until empty.
 * 
 * Parameters & Key Global Layout:
 * - Takes no arguments (`void ()`).
 * - Global `g_renderResources` (`CRenderResourceArray`):
 *   - `0x007ee1cc`: `CRenderResource** m_pElements` — pointer to the backing array of polymorphic resource pointers.
 *   - `0x007ee1d0`: `int m_nCount` — current number of live entries in the array.
 * - `CRenderResource`: polymorphic base class with a virtual destructor at vtable slot 0 (`[edx]`, scalar deleting destructor invoked with flag `1`).
 * 
 * Algorithm & Edge Cases:
 * 1. Checks if `g_renderResources.m_nCount == 0`; if empty, returns immediately.
 * 2. Otherwise loops from the tail: loads `m_pElements[m_nCount - 1]`, invokes `delete` (which null-checks `ecx` before calling the virtual scalar deleting destructor with argument `1`), and decrements `m_nCount`.
 * 3. Repeats until `m_nCount` reaches `0`. Does not free `m_pElements` itself (only clears the active entries). Re-reads globals each iteration to remain safe if a destructor mutates the array.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /G7`, emitting a 16-byte loop alignment pad (`lea esp, [esp+0x0]`) and `sub DWORD PTR ds:<addr>, 1; jne` for the loop decrement.
 */

#include "je_common.h"

class CRenderResource {
public:
    virtual ~CRenderResource();
};

struct CRenderResourceArray {
    CRenderResource** m_pElements;
    int m_nCount;
};

extern CRenderResourceArray g_renderResources;

void ReleaseAllRenderResources() {
    while (g_renderResources.m_nCount != 0) {
        delete g_renderResources.m_pElements[g_renderResources.m_nCount - 1];
        --g_renderResources.m_nCount;
    }
}
