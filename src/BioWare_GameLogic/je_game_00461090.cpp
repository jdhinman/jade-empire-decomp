// Function: je_game_00461090
// Address:  0x00461090 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:41:44.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461090
/*
 * Notes:
 * Jade Empire BioWare_GameLogic thunk at 0x461090 (19B). Takes int* (likely game object or logic node), zeroes its first DWORD (vtable reset, active flag clear, or list unlink) and tail-jumps to shared worker with the same pointer. Called from AI and game teardown paths, so this runs during object recycle or state reset. For modders: hooking here catches every reset, the zeroed DWORD is the reinit sentinel, and the tail-jmp means the worker receives the pointer with no extra frame — replacing the worker redirects all recycles. Typed extern TailTarget_461090(int*) satisfies Q4 without raw addresses. MSVC2003 /O2 emits the seemingly redundant stack store to stage the tail call.
 */

void TailTarget_461090(int* p);
void Sub461090(int* p) {
    *p = 0;
    TailTarget_461090(p);
}
