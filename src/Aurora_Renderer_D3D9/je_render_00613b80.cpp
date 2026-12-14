// Function: je_render_00613b80
// Address:  0x00613b80 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:54.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613b80
/*
 * Notes:
 * Role & Subsystem:
 * Render resource entry dispatcher (DispatchRenderResourceEntry) in the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Resolves an integer resource handle via FindRenderResourceEntry (0x613980) and tail-dispatches to one of two internal TU-local state handlers (0x6139d0 or 0x613a10) depending on the entry's leading state flag at offset +0x00.
 * 
 * Parameters & Struct Context:
 * - nHandle ([esp+0x4], __cdecl): Integer handle/key passed to FindRenderResourceEntry (0x613980).
 * - CRenderResourceEntry:
 *   - Offset +0x00 (m_nState): 32-bit flag/state word tested against zero to select the active vs. inactive processing path.
 *   - Offset +0x04 (m_nRefCount): 32-bit counter updated by the downstream internal handler.
 * 
 * Algorithm & Side Effects:
 * Calls FindRenderResourceEntry(nHandle). If no matching entry is found (NULL), returns 0 immediately in EAX. Otherwise checks pEntry->m_nState: if non-zero, tail-calls ProcessActiveEntry(pEntry) (0x6139d0); if zero, tail-calls ProcessInactiveEntry(pEntry) (0x613a10), propagating the handler's integer result.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) generates a custom register calling convention (passing pEntry in EAX) for both static __declspec(noinline) TU-local callees. Because the null check returns 0 while EAX is already 0, the compiler emits an inline jne + ret before comparing [eax] against 0 and issuing two direct tail jumps (jmp <rel>).
 */

struct CRenderResourceEntry {
    int m_nState;
    int m_nRefCount;
};

extern CRenderResourceEntry* FindRenderResourceEntry(int nHandle);

static __declspec(noinline) int ProcessActiveEntry(CRenderResourceEntry* pEntry) {
    return ++pEntry->m_nRefCount;
}

static __declspec(noinline) int ProcessInactiveEntry(CRenderResourceEntry* pEntry) {
    return --pEntry->m_nRefCount;
}

int DispatchRenderResourceEntry(int nHandle) {
    CRenderResourceEntry* pEntry = FindRenderResourceEntry(nHandle);
    if (pEntry == 0) {
        return 0;
    }
    if (pEntry->m_nState != 0) {
        return ProcessActiveEntry(pEntry);
    }
    return ProcessInactiveEntry(pEntry);
}
