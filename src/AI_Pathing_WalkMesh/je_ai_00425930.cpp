// Function: je_ai_00425930
// Address:  0x00425930 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:56:30.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425930
/*
 * Notes:
 * Purpose: 11-byte forwarder/thunk in the AI pathing TU — loads the sub-controller pointer stored at offset +0x310 of the WalkMesh-pathing object and tail-jumps into its thiscall entry point, passing it as the new this. Models a delegating accessor: go() { return sub->run(); } where sub lives at +0x310. ABI: __thiscall, this in ECX, zero stack args, plain ret in the callee (tail jmp inherits callee cleanup). Return value is whatever the callee leaves in EAX; the thunk itself never touches EAX, so the jmp form (not call+ret) also proves the original had no post-processing of the result. Invariants: no null check on the +0x310 pointer — construction order must guarantee the sub-controller is installed before any forwarder runs; the thunk is not a virtual override (virtual calls would load [this] vptr instead of a fixed +0x310 member). Codegen notes (MSVC .NET 2003 /O2): VC7 emits tail-jmp forwarding for a member call in return position with zero extra work — mov ecx,[ecx+0x310]; jmp target. A cdecl extern wrapper instead materializes self via [esp+4] and pushes the arg (3 extra instructions). The method must be defined OUT OF LINE: an inline-in-class definition is inlined away and the verifier finds zero emitted symbols.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
