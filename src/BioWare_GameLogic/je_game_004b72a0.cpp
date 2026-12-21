// Function: je_game_004b72a0
// Address:  0x004b72a0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:15:35.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b72a0
/*
 * Notes:
 * Small __thiscall state-transition wrapper in BioWare_GameLogic (sub_004b72a0). The owner object keeps an enabled flag word at +0x4 and a guard/pending field at +0x7D4. When +0x7D4 is zero the wrapper returns 1, indicating that no transition is needed. Otherwise it clears bit 4 (0x10) in the flags word and forwards all five stack arguments to the embedded subsystem at +0x528 through that subsystem's __thiscall method, returning the callee's result via a tail jump. The caller frame is cleaned by ret 0x14, matching the subsystem method's calling convention. This pattern is typical of an engine dispatcher that layers a one-shot guard over a larger update routine. The control-flow shape and the exact bit mask are the observable contract; the five arguments are passed through unchanged.
 */

#include "je_common.h"

// Sub-object embedded at this+0x528; its method takes the five stack
// arguments forwarded by the dispatcher (__thiscall, ret 0x14).
struct Sub528 {
    char pad[0x100];
    int Method(int a1, int a2, int a3, int a4, int a5);
};

struct Owner {
    char pad00[4];
    unsigned int flags;      // +0x04
    char pad08[0x520];
    Sub528 sub528;           // +0x528
    char pad628[0x1ac];
    int field7D4;            // +0x7D4

    int Method(int a1, int a2, int a3, int a4, int a5);
};

int Owner::Method(int a1, int a2, int a3, int a4, int a5)
{
    if (this->field7D4 == 0)
        return 1;

    this->flags &= ~0x10u;
    return this->sub528.Method(a1, a2, a3, a4, a5);
}
