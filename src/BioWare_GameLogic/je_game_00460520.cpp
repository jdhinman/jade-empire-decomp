// Function: je_game_00460520
// Address:  0x00460520 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T13:32:27.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460520
/*
 * Notes:
 * The function is a member dispatcher on a game-logic host object. Calling convention: this is passed in ECX and three arguments are passed on the stack, with the callee cleaning 12 bytes (ret 0xc). The first stack argument is unused here; the second stack argument is an operation selector and the third is an integer payload. At entry the compiler subtracts 2 from the selector, compares it unsigned against 13, and jumps through a 14-entry jump table covering selectors 2 through 15. Selectors 3, 6, and 10, as well as any value outside the table, share a small tail block that returns 0. The remaining eleven cases forward the payload to a single helper method located on a sub-object embedded in the host at fixed byte offsets: 0x34 (selector 2), 0x4c (4), 0x64 (9), 0x7c (11), 0x94 (12), 0xac (13), 0x00 (5, the host itself), 0x18 (7), 0xc4 (8), 0xdc (14), and 0xf4 (15). The sub-object pointer stays in ECX as the this pointer for the helper, the payload is pushed once, and the helper's int return value is returned unchanged. The source must list the case bodies in the compiler's layout order (2, 4, 9, 11, 12, 13, 5, 7, 8, 14, 15) so that MSVC 2003 emits the eleven sequential blocks without reordering; the jump table itself is indexed by selector value regardless of source order.
 */

struct Sub {
    int Method(int v);
};

struct Host {
    char m_pad[0x100];
    int Dispatch(int unused, int op, int value);
};

int Host::Dispatch(int unused, int op, int value) {
    switch (op) {
    case 2:
        return ((Sub*)((char*)this + 0x34))->Method(value);
    case 4:
        return ((Sub*)((char*)this + 0x4c))->Method(value);
    case 9:
        return ((Sub*)((char*)this + 0x64))->Method(value);
    case 11:
        return ((Sub*)((char*)this + 0x7c))->Method(value);
    case 12:
        return ((Sub*)((char*)this + 0x94))->Method(value);
    case 13:
        return ((Sub*)((char*)this + 0xac))->Method(value);
    case 5:
        return ((Sub*)this)->Method(value);
    case 7:
        return ((Sub*)((char*)this + 0x18))->Method(value);
    case 8:
        return ((Sub*)((char*)this + 0xc4))->Method(value);
    case 14:
        return ((Sub*)((char*)this + 0xdc))->Method(value);
    case 15:
        return ((Sub*)((char*)this + 0xf4))->Method(value);
    default:
        return 0;
    }
}
