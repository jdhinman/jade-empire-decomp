// Function: je_render_005ab0f0
// Address:  0x005ab0f0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:09:24.755Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab0f0
/*
 * Notes:
 * CAuroraRenderNodeArray::~CAuroraRenderNodeArray destroys and deallocates a heap-allocated array of 36-byte (`0x24`) `CAuroraRenderNode` elements stored at offset 0x00.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CAuroraRenderNodeArray*`, passed in ECX): Aurora D3D9 renderer array wrapper holding the element buffer pointer at `this + 0x00`.
 * - `this + 0x00` (`CAuroraRenderNode* m_pElements`): pointer to an array allocated with `new[]`; because `CAuroraRenderNode` has a non-trivial destructor (`0x005e5400`), MSVC prefixes the allocation with a 4-byte element-count cookie at `[m_pElements - 4]`.
 * 
 * Algorithm and side effects:
 * 1. Loads `m_pElements` from `[ecx]` into `eax` and tests for null; if null, returns immediately without pushing `esi`.
 * 2. Reads the element count cookie from `[eax - 4]` into `ecx`, preserves `esi`, and computes the raw heap block base `lea esi, [eax - 4]`.
 * 3. Invokes `__ehvec_dtor(m_pElements, 0x24, count, ~CAuroraRenderNode)` (`0x006b2816`) to destroy each 36-byte element in reverse order.
 * 4. Calls `operator delete(esi)` (`0x006b2306`) to free the allocation including the 4-byte cookie prefix, cleans the stack (`add esp, 4`), restores `esi`, and returns.
 * 
 * Edge cases and invariants:
 * - Safe when `m_pElements == nullptr` (fast-path return).
 * - `m_pElements` must have been allocated via `new CAuroraRenderNode[N]` so `[m_pElements - 4]` holds the valid element count and allocation start.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` expands `delete[] m_pElements` inline into the null guard, cookie load, `__ehvec_dtor` call (`__stdcall`, 16 bytes cleaned by callee), and `operator delete` call (`__cdecl`, 4 bytes cleaned by caller), sinking `push esi` past the null check (38 bytes, 16 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CAuroraRenderNode {
public:
    uint8_t m_data[0x24];
    ~CAuroraRenderNode();
};

class CAuroraRenderNodeArray {
public:
    CAuroraRenderNode* m_pElements;

    ~CAuroraRenderNodeArray();
};

CAuroraRenderNodeArray::~CAuroraRenderNodeArray() {
    delete[] m_pElements;
}
