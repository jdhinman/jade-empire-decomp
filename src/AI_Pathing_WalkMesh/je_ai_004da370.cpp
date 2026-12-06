// Function: je_ai_004da370
// Address:  0x004da370 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-06T00:22:58.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da370
/*
 * Notes:
 * Purpose: null-guarded event forwarder in the AI/WalkMesh TU — loads the observer/listener pointer stored at byte offset 0x74 of the pathing object and, when non-null, tail-jumps into Sub::g passing the caller's single 32-bit argument through unchanged; when null the event is silently dropped. Calling convention: __thiscall (this in ECX), one stack argument, ret 0x4 on the drop path; the dispatch edge is a JMP so [esp+4] stays live for the callee which performs the matching cleanup — no push/pop and no EAX set, callers ignore the result. Edge-case invariants: the listener pointer is either 0 or a fully constructed object; fire-and-forget with no return contract; reentrant listener removal during the call is a caller hazard because the pointer was already loaded. Codegen (MSVC .NET 2003 /O2 /Oy): `if (sub != 0) sub->g(v);` in void context emits exactly mov ecx,[ecx+0x74] / test ecx,ecx / je ret / jmp callee — the non-null edge becomes the fallthrough tail-jmp. Pad-array member spelling (uint8_t raw[0x74] + pointer at 0x74) reproduces the literal [ecx+0x74] displacement. This function is the byte-identical twin of matched je_ai_004da380; its source verified 100 verbatim on first attempt (twin mining).
 */

#include "je_common.h"
struct Sub { void g(uint32_t v); };
struct Thing {
    uint8_t raw[0x74];
    Sub *sub;
    void forward(uint32_t v);
};
void Thing::forward(uint32_t v) {
    if (sub != 0) {
        sub->g(v);
    }
}
