// Function: je_ai_00425940
// Address:  0x00425940 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:57:01.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425940
/*
 * Notes:
 * Purpose: second member of a six-function forwarder family at 0x00425930-0x004259b0 in AI_Pathing_WalkMesh.cpp — each thunk loads the sub-controller pointer kept at offset +0x310 of the WalkMesh/pathing object and tail-jumps into a different thiscall entry point of that sub-controller. This sibling dispatches to the run/execute routine of the path follower object. ABI: __thiscall (this in ECX, zero stack args); the jmp (rather than call+ret) shows the original was a return-position member call with no result post-processing — EAX passes through untouched from the callee, and stack cleanup belongs entirely to the target routine. Invariants: no null check on the +0x310 sub-pointer; the object's construction sequence must install the sub-controller before any forwarder can be invoked. Not virtual: a virtual override would load the vptr at [this+0] rather than the fixed +0x310 member slot. Codegen notes (MSVC .NET 2003 /O2): reproduces as `int Big::go() { return sub->run(); }` with Callee declared-only, laid out raw[0x310] + Callee* — C2 emits mov ecx,[ecx+0x310]; jmp target. Byte-identical twin of je_ai_00425930 (verified verbatim, instant 100); family members differ only in the jmp displacement, so the same source re-mines all siblings.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
