// Function: je_crt_00456fa0
// Address:  0x00456fa0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:52:29.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456fa0
/*
 * Notes:
 * Maps an integer enum/key in [0, 9] to a corresponding internal rule or table index via a dense 10-entry switch jump table in the Aurora game/rules subsystem, returning -1 for out-of-range keys.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __stdcall (or __thiscall with two stack args, callee-clean ret 0x8).
 * - nUnused (int): unused first stack argument.
 * - nKey (int): selector value at [esp+0x8].
 * - Return value (int): mapped index (0->4, 1->5, 2->6, 3->7, 4->8, 5->9, 6->12, 7->13, 8->15, 9->14) or -1 (0xffffffff) for any other value.
 * 
 * Algorithm & Side Effects:
 * - Pure stateless lookup function with no memory writes or external calls.
 * - Performs an unsigned range check (cmp eax, 9; ja default) and dispatches through a 10-entry jump table where each case loads its constant into EAX and returns via ret 0x8.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 emits a dense direct jump table (jmp DWORD PTR [eax*4 + table]) with individual mov eax, imm32 / ret 0x8 stubs per case and or eax, -1 / ret 0x8 for the default branch.
 */

#include "je_common.h"

int __stdcall MapDifficultyToRuleIndex(int nUnused, int nKey) {
    switch (nKey) {
    case 0: return 4;
    case 1: return 5;
    case 2: return 6;
    case 3: return 7;
    case 4: return 8;
    case 5: return 9;
    case 6: return 12;
    case 7: return 13;
    case 8: return 15;
    case 9: return 14;
    default: return -1;
    }
}
