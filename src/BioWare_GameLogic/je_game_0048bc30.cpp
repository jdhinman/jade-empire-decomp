// Function: je_game_0048bc30
// Address:  0x0048bc30 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:03.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bc30
/*
 * Notes:
 * Purpose: Game-logic script command handler in BioWare_GameLogic.cpp that reads two 32-bit integer arguments via je_crt_00694970 and forwards them in order (b, a) to the rendering helper je_render_005eb260.
 * Struct offsets: The global manager pointer (g_pOuter) holds a pointer to the reader/VM object at offset +0x9c (mov esi, [eax+0x9c]). Two 4-byte locals (a at [esp+0x4], b at [esp+0x8]) occupy the 8-byte frame.
 * ABI & codegen rationale: sub_0048bc30 is __stdcall with two unused 32-bit stack parameters (ret 0x8). je_crt_00694970 is __thiscall (this in ecx=esi, 1 pointer arg, callee-cleaned). je_render_005eb260 is __cdecl (caller cleans 8 bytes via add esp, 0x8). Using two separate `if (!p->Read(&...)) return -100;` statements is essential under MSVC 2003 /O2: it places the shared `mov eax, 0xffffff9c` (-100) epilogue inline between the second `jne` and the render call, matching all 30 instructions identically.
 * Edge cases: If the first Read fails (returns 0), the second Read is short-circuited and -100 is returned immediately without calling je_render_005eb260. If the second Read fails, -100 is returned. On success, je_render_005eb260(b, a) is invoked and 0 is returned.
 */

#include "je_common.h"

struct Inner {
    int Read(int* out);
};

struct Outer {
    uint8_t pad[0x9c];
    Inner* inner;
};

extern Outer* g_pOuter;
extern "C" void __cdecl je_render_005eb260(int a, int b);

int __stdcall sub_0048bc30(int arg1, int arg2) {
    Inner* p = g_pOuter->inner;
    int a, b;
    if (!p->Read(&a)) {
        return -100;
    }
    if (!p->Read(&b)) {
        return -100;
    }
    je_render_005eb260(b, a);
    return 0;
}
