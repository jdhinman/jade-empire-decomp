// Function: je_game_0048f390
// Address:  0x0048f390 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-20T23:52:15.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f390
/*
 * Notes:
 * Tiny __stdcall thunk (21 bytes) in BioWare_GameLogic.cpp. It keeps no state of its own: it loads the global singleton pointer at 0x76C924 into EAX, dereferences the pointer member at offset 0xB0 of that object into ECX (the __thiscall this pointer), and calls the member function at 0x67E730, which pauses or releases Bink audio playback and drops two global subsystem pointers. The function ignores both incoming stack arguments (they are forwarded nowhere and only exist for the ABI, ret 0x8) and always returns zero via XOR EAX,EAX. Both default and /G7 passes reproduce the exact 5-instruction sequence: the compiler keeps the global load in EAX because ECX is reserved for the indirect this value of the direct member call.
 */

#include "je_common.h"

struct PauseTarget {
    int Shutdown();
};

extern void* g_pAudioSystem;

int __stdcall sub_48f390(int a1, int a2)
{
    PauseTarget* target = *(PauseTarget**)((char*)g_pAudioSystem + 0xB0);
    target->Shutdown();
    return 0;
}
