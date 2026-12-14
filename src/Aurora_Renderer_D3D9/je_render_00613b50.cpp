// Function: je_render_00613b50
// Address:  0x00613b50 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:53:03.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613b50
/*
 * Notes:
 * FlushTopRenderState inspects the active D3D9 render-state stack and dispatches slot 0 to either the immediate or deferred state-push helper based on the top entry's mode flag.
 * 
 * Parameters and key fields:
 * - Takes no arguments and returns an `int` status/result code in `eax`.
 * - Global `g_renderStateStack` (`0x0079e864` / `0x0079e868`, `CRenderStateStack`):
 *   - `m_pEntries` (`0x0079e864`, `CRenderStateEntry**`): pointer to the array of active render-state stack entries.
 *   - `m_nCount` (`0x0079e868`, `int`): current number of entries pushed on the stack.
 * - `CRenderStateEntry::m_nStateMode` (offset `0x00`, `int`): nonzero selects the immediate helper (`0x006139d0`), zero selects the deferred helper (`0x00613a10`).
 * 
 * Algorithm and side effects:
 * 1. Reads `g_renderStateStack.m_nCount` into `eax`; if zero, returns `0` immediately without modifying any state.
 * 2. Indexes the top entry `m_pEntries[m_nCount - 1]` and compares its `m_nStateMode` field against `0`.
 * 3. Tail-calls `PushRenderStateImmediate(0)` (`0x006139d0`) when `m_nStateMode != 0`, or `PushRenderStateDeferred(0)` (`0x00613a10`) when `m_nStateMode == 0`, propagating the helper's integer return value directly.
 * 
 * Edge cases and invariants:
 * - Safely handles an empty stack (`m_nCount == 0`) by returning `0`.
 * - When `m_nCount > 0`, `m_pEntries` and `m_pEntries[m_nCount - 1]` must be valid non-null pointers.
 * 
 * Compiler codegen details:
 * - Returning `int` (`return 0;` on empty stack) lets MSVC 7.1 `/O2` reuse the zeroed `eax` from `mov eax, ds:m_nCount; test eax, eax` to emit an inline `jne <body >; ret` prologue.
 * - Defining both internal same-TU helpers as `static __declspec(noinline)` causes MSVC 7.1 to pass their single `int` parameter in `eax` (custom internal register ABI), allowing `xor eax, eax` to serve both as the `cmp [edx], eax` operand and as argument `0` for both tail `jmp` calls (36 bytes, 11 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CRenderStateEntry {
    int m_nStateMode;
};

struct CRenderStateStack {
    CRenderStateEntry** m_pEntries;
    int m_nCount;
};

extern CRenderStateStack g_renderStateStack;
extern int AcquireRenderStateSlot(int nSlotIndex);

static __declspec(noinline) int PushRenderStateImmediate(int nSlotIndex) {
    return AcquireRenderStateSlot(nSlotIndex);
}

static __declspec(noinline) int PushRenderStateDeferred(int nSlotIndex) {
    return AcquireRenderStateSlot(nSlotIndex);
}

int FlushTopRenderState() {
    if (g_renderStateStack.m_nCount == 0) {
        return 0;
    }
    if (g_renderStateStack.m_pEntries[g_renderStateStack.m_nCount - 1]->m_nStateMode != 0) {
        return PushRenderStateImmediate(0);
    }
    return PushRenderStateDeferred(0);
}
