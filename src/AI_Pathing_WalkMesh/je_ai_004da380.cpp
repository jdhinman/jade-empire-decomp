// Function: je_ai_004da380
// Address:  0x004da380 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:59:54.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da380
/*
 * Notes:
 * Purpose: null-guarded notification forwarder in the AI/WalkMesh TU — reads the observer/sub-controller pointer at +0x74 of the pathing object and, when present, tail-jumps into the callee passing the caller's single 32-bit argument through unchanged; when absent the event is silently dropped. Classic optional-listener dispatch so walkmesh events fire only while a listener is attached. ABI: __thiscall (this in ECX) with one stack argument and ret 0x4 on the drop path; the dispatch path uses jmp, so the argument at [esp+4] stays live for the callee and the callee performs the matching stack cleanup — no push/pop in the forwarder, EAX is not set (callers must ignore the result). Invariants: listener pointer must be either 0 or a fully constructed object; dispatch is fire-and-forget with no return contract. Reentrant listener removal during the call is the caller's hazard: the pointer was already loaded. Codegen notes (MSVC .NET 2003 /O2): `if (sub != 0) sub->g(v);` in void context emits mov ecx,[ecx+0x74] / test ecx,ecx / je skip / jmp callee / skip: ret 4 — the non-null edge becomes the FALLTHROUGH tail-jmp (stack args need no re-push), null edge falls to the ret.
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
