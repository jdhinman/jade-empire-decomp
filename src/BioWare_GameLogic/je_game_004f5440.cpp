// Function: je_game_004f5440
// Address:  0x004f5440 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:19.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5440
/*
 * Notes:
 * Constant-return predicate / default virtual stub in BioWare_GameLogic.cpp (VA 0x004f5440, 6 bytes). Uses 32-bit x86 __cdecl (or zero-argument __thiscall) ABI with zero callee-popped stack arguments, returning the integer constant 1 (boolean TRUE / success status) in EAX and returning via plain `ret`. Frequently used in BioWare Aurora/Odyssey game logic classes as a default virtual method override (e.g., IsValid / CanInteract / AllowAction returning TRUE) or COMDAT-folded constant stub. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy, `return 1;` emits `mov eax, 0x1; ret`.
 */

#include "je_common.h"

int __cdecl sub_004f5440() {
    return 1;
}
