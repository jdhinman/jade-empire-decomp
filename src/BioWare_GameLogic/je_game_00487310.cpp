// Function: je_game_00487310
// Address:  0x00487310 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:40:39.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487310
/*
 * Notes:
 * sub_00487310 (BioWare_GameLogic.cpp, VA 0x00487310, 48 bytes) is a thin subsystem dispatch wrapper. Calling convention is __stdcall: two stack arguments plus callee cleanup (ret 0x8), but neither argument is read, so the parameters exist only to preserve the caller's stack contract. The body reaches a process-wide singleton through a global pointer (the ds:<addr> relocation). Two adjacent pointer members act as engine sub-objects: the member at +0xa0 exposes a getter that returns a small result record, and the member at +0x9c exposes a status-running method. The getter's returned record field at +0x8 is the single operand passed to the status method. The function returns 0 when the status call reports nonzero and the sentinel -99 (0xFFFFFF9D) when it reports zero; MSVC 2003 renders that ternary as neg eax / sbb eax,eax / and eax,0x63 / add eax,0xFFFFFF9D. Register plan: EAX carries the singleton just long enough to load both child pointers; ECX takes the getter this-pointer; ESI (callee-saved) holds the status-method this-pointer across the getter call so no singleton reload is needed. For modding, this is a clean hook site for the subsystem's run/check path: reseating the +0x9c or +0xa0 offsets or swapping the -99 sentinel changes which sub-object and failure code the dispatcher uses.
 */

struct Inner {
    int pad0;
    int pad1;
    int field8;
};

struct A {
    Inner* method();
};

struct B {
    int method2(int v);
};

struct G {
    char pad[0x9c];
    B* field9c;
    A* fielda0;
};

extern G* g_global;

int __stdcall sub_00487310(int, int)
{
    A* a = g_global->fielda0;
    B* b = g_global->field9c;
    Inner* r = a->method();
    int x = b->method2(r->field8);
    return x ? 0 : -99;
}
