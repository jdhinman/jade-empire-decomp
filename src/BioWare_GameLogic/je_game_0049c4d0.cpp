// Function: je_game_0049c4d0
// Address:  0x0049c4d0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T17:21:05.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c4d0
/*
 * Notes:
 * Purpose: invokes a UI/method on an object reached through a global pointer chain, then returns 0. Calling convention: __stdcall (2 stack args, callee cleans 8 bytes). Register mapping: global Outer* loaded into EAX, Inner* at offset 0xC8 into ECX as this for __thiscall Method(), EAX cleared for return. Struct layout: Outer has 0xC8 bytes padding then Inner*; Inner exposes a __thiscall method. Engine role: likely a game-logic stub that triggers a UI update via a global manager before returning success/zero. Invariants: no local frame, leaf except the call; ignores both stack args. Compiler idiom: two-step global pointer dereference (mov eax,ds:<addr>; mov ecx,[eax+0xc8]) rather than direct field access, preserving relocation identity.
 */

struct Inner { void Method(); };
struct Outer { char pad[0xC8]; Inner* inner; };

extern Outer* g_outer;

int __stdcall je_game_0049c4d0(int a, int b) {
    g_outer->inner->Method();
    return 0;
}
