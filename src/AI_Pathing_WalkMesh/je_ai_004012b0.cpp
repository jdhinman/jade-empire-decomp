// Function: je_ai_004012b0
// Address:  0x004012b0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:59:17.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004012b0
/*
 * Notes:
 * Purpose: variant assignment on the AI tagged-result struct — selects variant id 5 at +0x0 (the 'empty/none' state in the reconstruction) and zeroes the payload dword at +0x4. Paired with sibling methods that stamp tag 6 with the 0xABACADAB poison (je_ai_004012a0) and the tag==4 payload getter (je_ai_00401340): the family encodes a small discriminated result passed between walkmesh pathing queries and their callers. ABI: __thiscall void, this in ECX, no stack args, plain ret; no value returned, flags not significant. Invariants: after the call readers observing tag==5 must treat the payload as defined-but-zero (unlike tag 6 where the payload is poisoned); the transition is unconditional — no prior-state check, so calling on an already-empty object is legal and idempotent. Codegen notes (MSVC .NET 2003 /O2): two absolute dword stores compile to mov DWORD PTR [ecx],5 / mov DWORD PTR [ecx+4],0 / ret (14 bytes); zero stores use the imm form, not xor-then-store, because the field is not provably already zero.
 */

#include "je_common.h"
struct Sel {
    int32_t kind;
    int32_t payload;
    void setEmpty5();
};
void Sel::setEmpty5() {
    kind = 5;
    payload = 0;
}
