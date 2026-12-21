// Function: je_game_00460410
// Address:  0x00460410 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:07:09.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460410
/*
 * Notes:
 * This function is an integer property dispatch helper on a BioWare game object. Signature: int Obj::Dispatch(int unused, unsigned int type, int value), __thiscall with ECX = this and three stack arguments (ret 0xc). The first stack argument is dead; the second selects the target sub-object via a switch over 2..15 (cases 3,6,10 and out-of-range values return 0), the third is the value being set. Each case tail-forwards to the same callee Sub::Set(int) with ECX adjusted by the member offset, so the switch maps an enum to one of eleven fixed slots: 5->0x00, 7->0x18, 2->0x34, 4->0x4c, 9->0x64, 11->0x7c, 12->0x94, 13->0xac, 8->0xc4, 14->0xdc, 15->0xf4. Cases are written in the compiler's block order so the jump table and block layout match; Sub needs at least one int member so sizeof(Sub)==4 keeps the padding offsets aligned.
 */

#include "je_common.h"

struct Sub {
    int dummy;
    int Set(int v);
};

struct Obj {
    Sub f00;
    char pad_04[0x14];
    Sub f18;
    char pad_1c[0x18];
    Sub f34;
    char pad_38[0x14];
    Sub f4c;
    char pad_50[0x14];
    Sub f64;
    char pad_68[0x14];
    Sub f7c;
    char pad_80[0x14];
    Sub f94;
    char pad_98[0x14];
    Sub fac;
    char pad_b0[0x14];
    Sub fc4;
    char pad_c8[0x14];
    Sub fdc;
    char pad_e0[0x14];
    Sub ff4;

    int Dispatch(int unused, unsigned int type, int value);
};

int Obj::Dispatch(int unused, unsigned int type, int value)
{
    switch (type) {
    case 2: return f34.Set(value);
    case 4: return f4c.Set(value);
    case 9: return f64.Set(value);
    case 11: return f7c.Set(value);
    case 12: return f94.Set(value);
    case 13: return fac.Set(value);
    case 5: return f00.Set(value);
    case 7: return f18.Set(value);
    case 8: return fc4.Set(value);
    case 14: return fdc.Set(value);
    case 15: return ff4.Set(value);
    }
    return 0;
}
