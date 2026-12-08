// Function: je_game_00487060
// Address:  0x00487060 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:41:25.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487060
/*
 * Notes:
 * This function appears to be a status/lookup routine: it validates an entry via a CRT helper, then queries a game object for a pointer and checks a flag at +0x588, finally updating a slot via another CRT helper and returning 0 on success or -99/-100 on failure. Modders can hook the global at ds:<addr> or the helpers (je_crt_00694ca0, je_game_004611b0, je_crt_00694940) to alter validation/lookup behavior. The magic constants -100/-99 are status codes. No inline asm or raw addresses used.
 */

#include "je_common.h"

struct Obj {
    int M1(int* out);
    int M3(int arg);
};

struct R {
    int pad[0x588 / 4];
    int field_588;
};

struct Obj2 {
    R* M2(int* out);
};

struct Global {
    int pad[0x9c / 4];
    Obj* f9c;
    Obj2* fa0;
};

extern Global* g_ptr;

int __stdcall Func(int a, int b) {
    Obj* esi = g_ptr->f9c;
    int local0;
    int local1;
    int edi = 0;
    if (!esi->M1(&local0)) {
        return -100;
    }
    local1 = local0;
    Obj2* p2 = g_ptr->fa0;
    R* r = (R*)p2->M2(&local1);
    if (r && r->field_588 != 0) {
        edi = 1;
    }
    int r3 = esi->M3(edi);
    return r3 ? 0 : -99;
}
