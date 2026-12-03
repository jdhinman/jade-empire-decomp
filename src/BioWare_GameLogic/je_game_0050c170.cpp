// Function: je_game_0050c170
// Address:  0x0050c170 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:19.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050c170
/*
 * Notes:
 * Purpose: Evaluates a boolean predicate on a game object (arg1) against a 32-bit attribute at offset +0xd8 of a second object (arg2), returning one of three global 32-bit status constants (g_err, g_true, or g_false). The third __stdcall parameter is unused, consistent with a uniform 3-argument BioWare game-logic callback signature. Struct offsets & callees: arg1 (Outer*) exposes a virtual accessor at vtable offset +0x18 (slot 6) returning Inner*; arg2 (Param2*) stores a 32-bit value at offset +0xd8 accessed via an inline getter; je_game_004c1ee0 (Inner::Check) is a __thiscall method taking one 32-bit stack argument (ret 4) and returning an int tested against zero. ABI & codegen rationale: Caching g_err in a local variable before the guard forces MSVC .NET 2003 (/O2) to hoist the global load into edi prior to the first je because the indirect virtual call could otherwise alias globals. Using an inline getter for field_d8 causes the load from [eax+0xd8] to reuse eax before pushing the argument. Edge cases: Returns the pre-call g_err value if arg1 is null, arg1->GetInner() returns null, or arg2 is null; note that GetInner() is called twice (once in the guard and once as the receiver for Check). Returns g_true if Check returns non-zero, otherwise g_false.
 */

#include "je_common.h"

struct Inner {
    int Check(uint32_t val);
};

struct Outer {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Inner* GetInner();
};

struct Param2 {
    uint8_t pad[0xd8];
    uint32_t field_d8;
    uint32_t GetFieldD8() const { return field_d8; }
};

extern uint32_t g_err;
extern uint32_t g_true;
extern uint32_t g_false;

uint32_t __stdcall sub_0050c170(Outer* obj, Param2* p2, uint32_t unused) {
    uint32_t err = g_err;
    if (!obj || !obj->GetInner() || !p2) {
        return err;
    }
    if (obj->GetInner()->Check(p2->GetFieldD8())) {
        return g_true;
    }
    return g_false;
}
