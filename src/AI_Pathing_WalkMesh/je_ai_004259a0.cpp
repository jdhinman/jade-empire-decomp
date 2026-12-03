// Function: je_ai_004259a0
// Address:  0x004259a0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:57:46.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004259a0
/*
 * Notes:
 * fifth thunk of the AI_Pathing_WalkMesh forwarder sextet; identical bytes to the family template (mov ecx,[ecx+0x310]; jmp <callee>). Model: out-of-line member `int Big::go() { return sub->run(); }` over raw[0x310]+Callee* layout. This displacement targets the sub-controller's reset/cancel entry. Family evidence: six adjacent 11-byte wrappers around one cached pointer strongly implies a pImpl/subsystem split where the facade exposes C ABI-friendly methods but keeps the real controller private. ABI: thiscall, ecx in, zero stack args, tail jmp (callee cleanup, EAX passthrough). Edge cases: unguarded sub-pointer dereference; no reentrancy protection. VC7.1 /O2 note: inline-class definitions vanish via inlining — verifier reports symbol-not-found; definitions must be out-of-line to produce an emitted function body.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
