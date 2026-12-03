// Function: je_crt_00473500
// Address:  0x00473500 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:33:55.490Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00473500
/*
 * Notes:
 * Engine_Runtime_CRT.cpp zero-argument __cdecl global getter (VA 0x00473500, 9 bytes). Loads the base pointer from an external global pointer (`g_pRuntimeState`, `mov eax, ds:<addr>`) and reads the 32-bit integer or pointer field at byte offset +0x38 (`mov eax, DWORD PTR [eax+0x38]`), returning it in EAX via plain `ret`. Struct layout uses 14 leading 32-bit padding fields (0x38 bytes) before the target field. Under MSVC .NET 2003 (`/TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope`), a single pointer dereference with no local stack buffers or calls requires no stack frame, no /GS cookie, and no exception unwind setup. Edge case: no null-pointer check is performed on the global pointer before dereferencing +0x38, so callers must only invoke this getter after the global singleton pointer has been initialized.
 */

#include "je_common.h"

struct RuntimeState {
    uint32_t m_pad[14];
    uint32_t m_nValue;
};

extern RuntimeState* g_pRuntimeState;

uint32_t __cdecl sub_00473500() {
    return g_pRuntimeState->m_nValue;
}
