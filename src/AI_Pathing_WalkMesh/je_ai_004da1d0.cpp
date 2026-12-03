// Function: je_ai_004da1d0
// Address:  0x004da1d0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:51:55.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da1d0
/*
 * Notes:
 * Purpose: trivial field setter for the AI/WalkMesh object — stores its single 32-bit argument into the member at offset +0x78 (walkmesh flags/owner dword used by the pathing layer) and returns nothing. ABI: __thiscall — this arrives in ECX, the value in the one stack slot [esp+4]; prologue-less leaf with ret 0x4 callee cleanup. Return value undefined (EAX carries the stored value as a side effect of the addressing; never assigned deliberately). Invariants: no bounds/null checks; caller owns validity of the object pointer. Any read of +0x78 immediately after the call observes the new value — the store is a plain mov, no fences relevant on x86. Codegen note (MSVC .NET 2003 /O2): the __thiscall keyword itself is rejected (C4234 reserved-for-future-use), so the only way to obtain the ecx-this leaf is a real out-of-line member definition on a struct laid out as raw[0x78] + int32_t field; 10 bytes exactly: mov eax,[esp+4]; mov [ecx+0x78],eax; ret 4.
 */

#include "je_common.h"
struct Obj78 {
    uint8_t raw[0x78];
    int32_t f78;
    void set78(uint32_t v);
};
void Obj78::set78(uint32_t v) { f78 = (int32_t)v; }
