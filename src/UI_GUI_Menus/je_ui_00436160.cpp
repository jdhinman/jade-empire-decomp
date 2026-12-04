// Function: je_ui_00436160
// Address:  0x00436160 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:45:09.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436160
/*
 * Notes:
 * UI_GUI_Menus.cpp, sub_00436160, __thiscall, 104 bytes, one stack argument (ret 0x4). This is the slot-array prune step used when a menu panel recycles its child slots: starting just past the current cursor in a 10-entry table of 64-byte slots (array base +0x0, so this+0x2c4 is the cursor sitting just past the ten slots), it walks forward with wrap-around 9/0 and stamps the slots it wants to retire. Each slot carries state at +0x0 where -1 means free, type at +0x20, and a reclaim flag at +0x3c. Behaviour: from cursor+1 up to but excluding the cursor it checks type 14 first and, on a busy slot, skips it without advancing; otherwise a non-free slot gets its reclaim flag set to 1 and the cursor advances. The caller's mode argument arms the type-14 skip only when arg == 0, so with any other mode every non-free slot in the range is reclaimed. Invariants for modders: the wrap uses 9 as the negative floor rather than -1, so a negative cursor clamps to the last slot; the walk terminates only when the cursor meets limit, which means a type-14 slot with arg == 0 stalls the loop forever inside the engine, so patches that turn types into 14 must also ensure arg is non-zero or bump the cursor externally; and the return value is the cursor as read at the top of the call. Compiler quirks reproduced: MSVC .NET 2003 keeps 0xe as an immediate, computes the slot address twice with mov eax,edx plus shl eax,0x6 (once folded as [eax+ecx*1+0x20] for the type, once as add eax,ecx for the state/flag pair), and reloads the cursor after the wrap rather than caching it across the loop because the flag store to +0x3c cannot be proven independent of the array cursor by alias analysis.
 */

#include "je_common.h"

struct Slot {
    int state;
    char _p1[0x1c];
    int type;
    char _p2[0x18];
    int flag;
};

struct C {
    Slot slots[10];
    char _p1[0x44];
    int limit;
    int Func(int arg);
};

int C::Func(int arg) {
    int cur = limit;
    int idx = cur + 1;
    if (idx < 0) idx = 9;
    if (idx >= 10) idx = 0;
    if (idx == cur) return cur;

    int out;
    while (1) {
        if (arg == 0) {
            Slot* s = &slots[idx];
            if (s->type == 0xe) goto check;
        }
        {
            Slot* s = &slots[idx];
            if (s->state != -1) s->flag = 1;
        }
        idx = idx + 1;
        if (idx < 0) idx = 9;
        if (idx >= 10) idx = 0;
    check:
        out = limit;
        if (idx != out) continue;
        break;
    }
    return out;
}
