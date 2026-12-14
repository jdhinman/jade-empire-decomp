// Function: je_crt_006e04b0
// Address:  0x006e04b0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:59.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e04b0
/*
 * Notes:
 * DestroyRendererStaticBuffer (0x006e04b0, 17 bytes) is an MSVC CRT dynamic atexit destructor thunk that releases the heap-allocated buffer owned by the static global object at 0x0076eca0 during process shutdown.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl void), matching the CRT atexit(void (__cdecl *)(void)) callback signature registered during static initialization.
 * - g_pRendererStaticBuffer (0x0076eca0): Pointer field (typically CExoString::m_sString or CExoArrayList::m_pElements at offset +0x00 of a static global instance) holding the heap allocation to free.
 * 
 * Algorithm & Side Effects:
 * 1. Loads g_pRendererStaticBuffer into eax and tests whether it is non-null.
 * 2. If non-null, passes the pointer to operator delete / free (0x006b2306) and cleans the single 4-byte stack argument via pop ecx.
 * 3. If NULL, skips the deallocation call and returns immediately. Does not zero the global pointer because the process is terminating.
 * 
 * Compiler & Codegen Notes:
 * - Emits the compact 7-instruction sequence (mov eax, ds:<addr>; test eax, eax; je ret; push eax; call delete; pop ecx; ret) with zero local stack frame and no callee-saved registers.
 */

#include "je_common.h"

extern char* g_pRendererStaticBuffer;

void __cdecl DestroyRendererStaticBuffer() {
    if (g_pRendererStaticBuffer != 0) {
        delete[] g_pRendererStaticBuffer;
    }
}
