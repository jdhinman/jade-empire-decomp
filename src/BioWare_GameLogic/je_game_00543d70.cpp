// Function: je_game_00543d70
// Address:  0x00543d70 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:04:58.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543d70
/*
 * Notes:
 * This function is a state/configuration update routine on a large game object (this in ECX, two stack arguments, callee cleans 8 bytes). The second argument acts as a command/type selector: when it is 1 or equals the address of a static data marker (0x0075b528 in the binary's .data section), two adjacent fields at offsets 0x6020 and 0x6024 are both reset to -1. The compiler reuses the argument register for the -1 constant (or eax,-1). Next, the routine loads a global singleton pointer from .data, reads its sub-object pointer at offset +0xb4, and invokes two callee-clean helper methods on it: first with the single argument 7, then with arguments 0x6b and 0 (a likely state/mode notification pair to an audio, camera, or game-state manager). Finally it stores the constant 6 into field 0x6038 and, unless the first argument equals 1, calls a parameterless member method on this object. The comparison for the first argument is hoisted before the 0x6038 store, and the epilogue restores the saved ESI. From a modding standpoint, 0x6020/0x6024 look like paired cooldown or timer fields reset to -1 in one branch, while 0x6038 holds a small mode value; the calls through the global +0xb4 pointer are the observable side effects when changing game state.
 */

#include "je_common.h"

struct SubObj {
    void MethodA(int);
    void MethodB(int, int);
};

struct GlobalObj {
    char pad[0xb4];
    SubObj* sub;
};

extern GlobalObj* g_global;
extern char g_marker;

struct BigObj {
    char pad0[0x6020];
    int field6020;
    int field6024;
    char pad1[0x10];
    int field6038;
    void MethodC();
    void Update(int a, int b);
};

void BigObj::Update(int a, int b) {
    if (b == 1 || b == (int)&g_marker) {
        field6020 = -1;
        field6024 = -1;
    }
    g_global->sub->MethodA(7);
    g_global->sub->MethodB(0x6b, 0);
    field6038 = 6;
    if (a != 1) {
        MethodC();
    }
}
