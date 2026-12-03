// Function: je_ai_00401dc0
// Address:  0x00401dc0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:15:43.313Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401dc0
/*
 * Notes:
 * Purpose: variant take/consume method on the AI tagged-result struct at 00401dc0 (30 bytes). When the tag at +0x0 is zero the object holds a live payload: the method returns payload (+0x4) and transitions the object to variant 5 with the payload slot zeroed, i.e. a move-out that leaves a valid empty state. When the tag is any other value the payload is not readable, so it delegates cleanup/re-resolution to helper je_ai_00401c00 (same-TU member, thiscall on this) and returns 0. ABI: __thiscall, this in ECX, 0 stack args, plain ret; int32 result in EAX (payload on the empty-tag edge, 0 after the helper call — the xor eax,eax sits AFTER the call so the helper's return value is deliberately discarded). Invariants: tag 0 means payload valid exactly once; after take the object reads as variant 5 (the same state the standalone setEmpty5 sibling produces) so readers gating on variant 5 see a consistent zero payload. Calling take twice returns payload then 0-permanent (tag no longer 0 unless the helper resets it). Codegen notes (MSVC .NET 2003 /O2): the guard must be written as if (kind == 0) around the take path so C2 lays the common path as fallthrough with jne into a cold tail (call / xor eax,eax / ret); writing it as if (kind != 0) first makes C2 inline the cold edge and swap the blocks (55.6%).
 */

#include "je_common.h"
struct Sel2 {
    int32_t kind;
    int32_t payload;
    void resetVia();
    int32_t take();
};
int32_t Sel2::take() {
    if (kind == 0) {
        int32_t v = payload;
        kind = 5;
        payload = 0;
        return v;
    }
    resetVia();
    return 0;
}
