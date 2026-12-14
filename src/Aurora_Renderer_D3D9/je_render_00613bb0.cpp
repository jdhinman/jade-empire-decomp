// Function: je_render_00613bb0
// Address:  0x00613bb0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:59.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613bb0
/*
 * Notes:
 * UpdateTopRenderState (Aurora_Renderer_D3D9.cpp, VA 0x00613bb0, 35 bytes) inspects the top entry of the global D3D9 render state stack and dispatches to either the primary or fallback render-state application handler, returning 0 if the stack is empty.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Manages a global dynamic stack (`g_renderStateStack`, with element array pointer at 0x0079e864 and active count at 0x0079e868) of `CAurRenderStateEntry*` records. When active, the top entry's mode/type field at +0x00 selects which state-application routine executes.
 * 
 * Parameters & Key Globals:
 * - No parameters (cdecl function returning `int` in EAX).
 * - `g_renderStateStack.m_pElements` (0x0079e864): pointer to array of `CAurRenderStateEntry*`.
 * - `g_renderStateStack.m_nNumElements` (0x0079e868): count of active stack entries.
 * - `CAurRenderStateEntry::m_nStateType` (+0x00): 32-bit flag/type distinguishing primary (`!= 0`) vs fallback (`== 0`) render state handlers.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_nNumElements` into EAX; if 0, returns `0` immediately (reusing `eax == 0`).
 * 2. Loads `m_pElements` into ECX and fetches `pTop = m_pElements[m_nNumElements - 1]` into EDX (`[ecx + eax*4 - 4]`).
 * 3. Tests `pTop->m_nStateType != 0`: if non-zero, tail-calls `ApplyPrimaryRenderState()` (0x00613a90); otherwise tail-calls `ApplyFallbackRenderState()` (0x00613ae0), propagating the callee's integer return value.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Because `return 0;` executes when `eax == 0`, MSVC places `jne <body>; ret` inline at L2-L3 rather than sinking `ret` to the tail, and emits sibling tail-calls (`jmp`) for both handlers.
 */

struct CAurRenderStateEntry {
    int m_nStateType;
};

struct CAurRenderStateList {
    CAurRenderStateEntry** m_pElements;
    int m_nNumElements;
};

extern CAurRenderStateList g_renderStateStack;
extern int ApplyPrimaryRenderState();
extern int ApplyFallbackRenderState();

int UpdateTopRenderState() {
    if (g_renderStateStack.m_nNumElements == 0) {
        return 0;
    }
    if (g_renderStateStack.m_pElements[g_renderStateStack.m_nNumElements - 1]->m_nStateType != 0) {
        return ApplyPrimaryRenderState();
    }
    return ApplyFallbackRenderState();
}
