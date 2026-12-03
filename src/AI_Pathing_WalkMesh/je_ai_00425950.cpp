// Function: je_ai_00425950
// Address:  0x00425950 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:57:41.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425950
/*
 * Notes:
 * third thunk of the six-member forwarder family in AI_Pathing_WalkMesh.cpp (0x00425930/40/50/60/a0/b0); this member forwards to the sub-controller query slot reached through the shared +0x310 pointer. Verified byte-identical to the family template: mov ecx,[ecx+0x310]; jmp <rel>. The uniform +0x310 base across all six proves one sub-object pointer cached at that offset rather than six distinct fields. Each sibling lands 100 with the same out-of-line `return sub->run();` spelling; only the jump displacement (callee entry) distinguishes them. ABI: ecx thiscall leaf, no stack traffic, callee owns cleanup; no null guard on the sub-pointer and no vptr load, so these are non-virtual wrapper methods emitted for the pathing facade. MSVC .NET 2003 /O2 tail-jmp requires the definition out-of-line so the symbol is actually emitted.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
