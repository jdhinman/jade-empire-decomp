// Function: je_res_00654fc0
// Address:  0x00654fc0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:44:54.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654fc0
/*
 * Notes:
 * Resource_Scripting 95B frameless __thiscall int Compare(const char*): case-insensitive compare of this 16-byte ResRef-style buffer against other string. Each side: load byte, if 'a'<=c<='z' subtract 0x20 (ASCII-only upper, no locale), using signed char path (jl/jg + movsx) for other and unsigned path (jb/ja + movzx) for this buffer. Compares uppers, fails 0 on mismatch, succeeds 1 on null terminator (both zero) or after 16 equal chars. Loop uses delta-pointer trick sub edi,ecx with single index edx and lea esp padding for alignment, frameless push esi/edi, ret 0x4. Callers across CRT/AI/UI/GameLogic do resource/script name lookups. MSVC2003 /O2 emits movsx vs movzx split because other is char and this byte is treated unsigned, plus int temporaries for upper values.
 */

#include "je_common.h"
struct ResCmp {
    char buf[16];
    int Equals(const char* other);
};
int ResCmp::Equals(const char* other) {
    for (unsigned int i = 0; i < 16; ++i) {
        char c1 = other[i];
        int u1;
        if (c1 >= 'a' && c1 <= 'z') u1 = (int)c1 - 0x20;
        else u1 = (int)c1;
        unsigned char c2raw = (unsigned char)buf[i];
        int u2;
        if (c2raw >= (unsigned char)'a' && c2raw <= (unsigned char)'z') u2 = (int)c2raw - 0x20;
        else u2 = (int)c2raw;
        if (u1 != u2) return 0;
        if (u1 == 0) return 1;
    }
    return 1;
}
