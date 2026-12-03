// Function: je_game_00491370
// Address:  0x00491370 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:32:28.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491370
/*
 * Notes:
 * NWScript combat-input reset handler (__stdcall, 2 stack args, ret 0x8) in the Combat/Damage sector of BioWare_GameLogic. Loads the combat subsystem holder through a global pointer field at +0xAC, returns 0 when absent, otherwise issues the reset routine through the object at +0x8 (ECX-fed thiscall with no stack args of its own) and returns 0. Both exits share one zero return, which is why the script VM always sees FALSE/0 here. The two ignored stack args are the standard script-handler slots this opcode does not need. TU discipline: one definition of the handler plus struct shells that place the holder at +0xAC and the reset target at +0x8; the reset routine itself stays an undefined member declaration so MSVC 2003 /O2 must emit a real mov ecx/call pair instead of inlining it away (an empty inline body folds the whole function to xor/ret). Frameless leaf with no EBP frame, no locals and no CRT helpers.
 */

#include "je_common.h"
struct Resetter { void Reset(); };
struct Holder { int32_t f0; int32_t f4; Resetter* r; };
struct Glob { int32_t pad[43]; Holder* h; };
extern Glob* g_Glob;
int32_t __stdcall ResetCombatInput(int32_t a, int32_t b) {
 Holder* h = g_Glob->h;
 if (!h) return 0;
 h->r->Reset();
 return 0;
}
