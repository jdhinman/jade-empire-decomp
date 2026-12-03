// Function: je_ai_004012a0
// Address:  0x004012a0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:58:49.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004012a0
/*
 * Notes:
 * Purpose: variant reset/retire method on the AI tagged-result struct — stamps the tag dword at +0x0 to 6 (a cleared/retired variant id) and overwrites the payload dword at +0x4 with the poison constant 0xABACADAB ('abacadab', an in-use-after-free style sentinel), so any later read of the payload through a stale object yields a recognibly invalid value rather than old data. ABI: __thiscall void, this in ECX, zero stack args, plain ret; no return value, no flags preserved meaningfully. Invariants: after the call the object is safe to destroy or reuse; readers that gate on tag==6 (or on the payload sentinel) detect the cleared state. Method is idempotent — repeating it writes identical dwords. Codegen notes (MSVC .NET 2003 /O2): two independent absolute dword stores emit as mov DWORD PTR [ecx],6 / mov DWORD PTR [ecx+4],0xabacadab / ret (14 bytes). Statement order kind-then-payload matches memory order here because C2 has no reason to reorder simple absolute stores; declaring the sentinel as ((int32_t)0xabacadab) keeps the immediate exact without signed-int surprises.
 */

#include "je_common.h"
#define SENTINEL ((int32_t)0xabacadab)
struct Sel {
    int32_t kind;
    int32_t payload;
    void clearTo6();
};
void Sel::clearTo6() {
    kind = 6;
    payload = SENTINEL;
}
