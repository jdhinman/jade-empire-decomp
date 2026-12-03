// Function: je_ai_00425960
// Address:  0x00425960 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:57:43.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425960
/*
 * Notes:
 * fourth thunk of the 0x004259xx WalkMesh forwarder family; forwards this -> [this+0x310] and tail-jumps to the sub-controller's update routine. Same 11-byte footprint (8B49 0103? mov ecx,[ecx+310]; E9 rel32 jmp) as template sibling je_ai_00425930 — re-verified verbatim for instant 100. Semantics: stateless delegation layer between the exported pathing class and an internal follower object allocated during construction; EAX untouched, so callers receive the callee's int result directly. No bounds/null validation; calling before the +0x310 install dereferences garbage. Non-virtual (no [this+0] vptr read). Compiled with VC7.1 /O2: return-position member call compiles to base-swap plus jmp, not call/ret — any candidate using call+ret adds 1 byte and breaks the 11-byte band.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
