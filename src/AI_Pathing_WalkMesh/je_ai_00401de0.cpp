// Function: je_ai_00401de0
// Address:  0x00401de0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:16:11.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401de0
/*
 * Notes:
 * Purpose: variant-1 take method in the AI tagged-result family at 00401de0 (30 bytes) — exact twin of the landed je_ai_00401dc0 with the readable-tag test changed from 0 to 1: when the tag at +0x0 equals 1 the payload dword at +0x4 is returned and the object is transitioned to the empty variant (tag 5, payload zeroed); for every other tag the method delegates to shared helper je_ai_00401c00 and returns 0. The family implements a small move-on-read discriminated result where each readable variant gets its own compiler-emitted take entry point. ABI: __thiscall, this in ECX, 0 stack args, plain ret, int32 in EAX; the helper's return value is dropped via xor eax,eax after the call in the cold tail. Invariants: payload readable exactly for tag 1; post-condition identical to setEmpty5 (tag 5 / payload 0) so downstream variant-5 readers stay consistent; repeated take on the same object yields the payload once, then the helper path forever. Codegen notes (MSVC .NET 2003 /O2): same layout lesson as the twin — the equality test must be written around the take path (if (kind == 1) { ... }) so the hot block is fallthrough and the helper call lands in a cold tail behind ret; negating the guard swaps blocks and drops to the mid-50s.
 */

#include "je_common.h"
struct Sel2 {
    int32_t kind;
    int32_t payload;
    void resetVia();
    int32_t take1();
};
int32_t Sel2::take1() {
    if (kind == 1) {
        int32_t v = payload;
        kind = 5;
        payload = 0;
        return v;
    }
    resetVia();
    return 0;
}
