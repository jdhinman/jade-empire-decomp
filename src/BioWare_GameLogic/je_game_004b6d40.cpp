// Function: je_game_004b6d40
// Address:  0x004b6d40 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T13:49:34.115Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6d40
/*
 * Notes:
 * sub_004b6d40 in BioWare_GameLogic.cpp is a guarded two-step dispatch on an embedded sub-object at this+0x1A0 (32 bytes). It calls the first helper with (4, -1) where -1 reads as an all/invalid sentinel and 4 as a slot or category index, tests the returned handle for zero, and only on nonzero forwards it into the second helper on the same sub-object. No return value, ESI preserved across both calls, single caller at 00509690. For modders: the (4, -1) pair is the hook point for forcing or suppressing the second step; nop-ing the je or forcing EAX nonzero changes whether opB runs. The sub-object offset 0x1A0 is stable for this class; shifting class layout breaks the lea. Both helpers are direct thiscall targets (004e01b0, 004e0900), so vtable hooks do not apply here, patch or detour the callees instead. Zero return means no result, repeated calls are idempotent only if the helpers are.
 */

struct SubObj {
    int opA(int a, int b);
    void opB(int x);
};
void __fastcall sub_004b6d40(void *self_, int) {
    SubObj *s = (SubObj *)((char *)self_ + 0x1A0);
    int r = s->opA(4, -1);
    if (r)
        s->opB(r);
}
