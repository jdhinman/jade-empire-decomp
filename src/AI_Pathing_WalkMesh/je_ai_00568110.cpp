// Function: je_ai_00568110
// Address:  0x00568110 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T15:27:34.335Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00568110
/*
 * Notes:
 * Purpose: token-gated dispatcher method (je_ai_00568110, 35 bytes) on an AI object holding a vtable-bearing subsystem at +0x28: acts only when its second stack parameter matches a linked global marker token; value 1 is a reserved token that returns silently, as does every non-marker value. On the accepted token it issues the subsystem's first virtual call with constant argument 7 and hands the returned object to je_crt_005613a0 as its this-pointer — the same single-arg thiscall close/consume routine documented on the panel-manager family (closePanel idiom). ABI: __thiscall with two 4-byte stack args (ret 0x8); the gate reads only arg1 at [esp+0x8]; subsystem pointer from [this+0x28]; vcall is call DWORD PTR [eax] (vtable slot 0) with push 0x7; the result moves to ecx and the closer runs as a thiscall on it. Invariants: exactly one vcall per accepted token; both rejections are silent no-ops; subsystem object must outlive the call; the produced object's ownership transfers to the closer. Codegen notes (MSVC .NET 2003 /O2): double-return-guard if(a1==1) return; if(a1 != (int)&g_marker) return; emits the exact cmp/je + cmp-imm64/jne pair; a virtual returning an incomplete-class pointer needs the forward declaration before the interface struct; verifier prelude now declares a symbol named Releasee so candidate-internal types must avoid that name.
 */

// Keep-in-sync: byte-100 verified candidate for je_ai_00568110 (jade-empire-se), pending land at strike/cap reset.
#include "je_common.h"
extern uint8_t g_marker;
struct PanelObj;
struct Callee { virtual PanelObj* f(int x); };
struct PanelObj { void close(); };
struct Big {
    uint8_t hdr[0x28];
    Callee* sub;      // +0x28
    void act(int a0, int a1);
};
void Big::act(int a0, int a1) {
    if (a1 == 1) {
        return;
    }
    if (a1 != (int)&g_marker) {
        return;
    }
    PanelObj* r = sub->f(7);
    r->close();
}
