// Function: je_game_00691900
// Address:  0x00691900 (636 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:32.267Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00691900
/*
 * Notes:
 * Purpose: sub_00691900 (BioWare_GameLogic.cpp) is a string-to-enum parser that maps 21 distinct string tokens to integer enum values 0 through 20 using the CRT string comparison helper je_crt_006b56cc(name, literal) == 0, returning -1 when no token matches. The branches test values in non-sequential declaration/grouping order: 0, 1, 6, 7, 5, 4, 2, 3, 8, 11, 10, 9, 12, 19, 20, 13, 14, 15, 16, 17, and 18. Parameters & Offsets: Takes a single const char* stack parameter loaded from [esp+0x8] into esi after saving esi; no struct pointer or member offsets are accessed within the function body. ABI & Codegen Rationale: Uses callee-cleanup ret 0x4 (__stdcall, or a __thiscall method whose this pointer in ecx is unused). Initializing a single local int result = -1 before the if/else-if chain causes MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) to hold result in edi, schedule 'or edi, 0xffffffff' between the first call's argument pushes, use 'xor edi, edi' for the 0 branch and 'mov edi, imm' for branches 1..20, and tail-duplicate the 4-instruction epilogue (mov eax, edi; pop edi; pop esi; ret 0x4) into the first 20 branches while letting the final branch fall through to the shared return. Declaring je_crt_006b56cc as extern "C" __cdecl preserves the exact caller-cleanup (add esp, 0x8) call pattern and avoids intrinsic strcmp expansion under /Oi. Edge Cases: Any unrecognized string falls through all 21 comparisons and returns -1 (0xffffffff). There is no NULL check on the input pointer before passing it to je_crt_006b56cc, so modders calling or hooking this function must pass a valid null-terminated C string.
 */

#include "je_common.h"

extern "C" int __cdecl je_crt_006b56cc(const char* a, const char* b);

int __stdcall sub_00691900(const char* name)
{
    int result = -1;

    if (je_crt_006b56cc(name, "val_00") == 0)
        result = 0;
    else if (je_crt_006b56cc(name, "val_01") == 0)
        result = 1;
    else if (je_crt_006b56cc(name, "val_06") == 0)
        result = 6;
    else if (je_crt_006b56cc(name, "val_07") == 0)
        result = 7;
    else if (je_crt_006b56cc(name, "val_05") == 0)
        result = 5;
    else if (je_crt_006b56cc(name, "val_04") == 0)
        result = 4;
    else if (je_crt_006b56cc(name, "val_02") == 0)
        result = 2;
    else if (je_crt_006b56cc(name, "val_03") == 0)
        result = 3;
    else if (je_crt_006b56cc(name, "val_08") == 0)
        result = 8;
    else if (je_crt_006b56cc(name, "val_0b") == 0)
        result = 11;
    else if (je_crt_006b56cc(name, "val_0a") == 0)
        result = 10;
    else if (je_crt_006b56cc(name, "val_09") == 0)
        result = 9;
    else if (je_crt_006b56cc(name, "val_0c") == 0)
        result = 12;
    else if (je_crt_006b56cc(name, "val_13") == 0)
        result = 19;
    else if (je_crt_006b56cc(name, "val_14") == 0)
        result = 20;
    else if (je_crt_006b56cc(name, "val_0d") == 0)
        result = 13;
    else if (je_crt_006b56cc(name, "val_0e") == 0)
        result = 14;
    else if (je_crt_006b56cc(name, "val_0f") == 0)
        result = 15;
    else if (je_crt_006b56cc(name, "val_10") == 0)
        result = 16;
    else if (je_crt_006b56cc(name, "val_11") == 0)
        result = 17;
    else if (je_crt_006b56cc(name, "val_12") == 0)
        result = 18;

    return result;
}
