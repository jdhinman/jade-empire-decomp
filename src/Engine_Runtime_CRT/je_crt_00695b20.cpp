// Function: je_crt_00695b20
// Address:  0x00695b20 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:24.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695b20
/*
 * Notes:
 * Purpose: Teardown/reset helper for a 24-byte runtime/resource stream state struct (State), invoked by resource-system callers (je_res_00697470, je_res_00697840, je_res_00697a60). It releases owned heap allocations, resets status/counter fields, and returns 1. Struct offsets on State: +0x00 (f00, Inner*): non-virtual object destroyed via __thiscall ~Inner() (je_crt_006946c0) and freed via operator delete (je_crt_006b2306), then cleared to 0; +0x04 (f04, uint32_t): zeroed; +0x08 (f08, uint32_t): set to 0xd (13); +0x0c (f0c, uint32_t): zeroed; +0x10 (f10, void*): raw buffer released via CRT free() (je_crt_006b2306), then cleared to 0; +0x14 (f14, uint32_t): zeroed. ABI/codegen rationale: Declared __stdcall with 1 pointer arg (ret 0x4). Under /O2 /Oy, MSVC 2003 hoists constant 0 into ebx, keeps f00 in callee-saved edi across ~Inner() and operator delete, holds f10 in eax across free(), pops edi as soon as it goes dead, and returns 1 in eax. Edge cases: Both f00 and f10 are null-checked before teardown and zeroed only inside their guards; a NULL State* pointer is not checked and will fault.
 */

#include "je_common.h"
#include <stdlib.h>

struct Inner {
    ~Inner();
};

struct State {
    Inner* f00;
    uint32_t f04;
    uint32_t f08;
    uint32_t f0c;
    void* f10;
    uint32_t f14;
};

int __stdcall sub_00695b20(State* s)
{
    if (s->f00) {
        delete s->f00;
        s->f00 = 0;
    }
    if (s->f10) {
        free(s->f10);
        s->f10 = 0;
    }
    s->f04 = 0;
    s->f0c = 0;
    s->f14 = 0;
    s->f08 = 13;
    return 1;
}
