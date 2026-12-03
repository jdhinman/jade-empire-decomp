// Function: je_ai_00401e00
// Address:  0x00401e00 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:16:33.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401e00
/*
 * Notes:
 * Purpose: variant-3 take method in the AI tagged-result family at 00401e00 (30 bytes) — third compiler-emitted entry point of the move-on-read pattern (twins je_ai_00401dc0 tag 0 and je_ai_00401de0 tag 1): if the tag at +0x0 equals 3 the payload dword at +0x4 is returned and the object is reset to the empty variant (tag 5, payload 0); any other tag routes to shared helper je_ai_00401c00 and yields 0. Each readable variant of the union gets its own extracted take function, which is why the three bodies differ only in the compare immediate. ABI: __thiscall, this in ECX, 0 stack args, plain ret, int32 result in EAX; helper return value discarded (xor eax,eax after the call in the cold tail). Invariants: payload readable exactly when tag==3; success leaves the identical tag-5/zero-payload state as the sibling take/setEmpty5 functions so a single empty-state reader covers the family; take after consumption falls into the helper path. Codegen notes (MSVC .NET 2003 /O2): keep the equality test around the take path so it is the fallthrough and the helper call sits in a cold tail after ret; the whole family mines from one template with the compare immediate as the only edit.
 */

#include "je_common.h"
struct Sel2 {
    int32_t kind;
    int32_t payload;
    void resetVia();
    int32_t take3();
};
int32_t Sel2::take3() {
    if (kind == 3) {
        int32_t v = payload;
        kind = 5;
        payload = 0;
        return v;
    }
    resetVia();
    return 0;
}
