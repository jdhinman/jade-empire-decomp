// Function: je_render_00599500
// Address:  0x00599500 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:29.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599500
/*
 * Notes:
 * Purpose: Computes a case-insensitive 16-bit multiplicative hash for a NUL-terminated ASCII string in Aurora_Renderer_D3D9.cpp (called by je_render_0059a480 and je_render_0059be30, likely for shader/texture/render-state name lookup). Algorithm: Calls intrinsic strlen(str); returns 0 immediately if empty. Otherwise initializes hash = 1 and iterates i = 0..len-1, updating hash = (tolower(str[i]) * hash) % 0xFE4D (prime 65101, fitting in uint16_t). Struct/Offsets: No struct fields accessed; single stack parameter const char* str at [esp+0xC] after saving ebx and ebp. ABI/Codegen: Free __cdecl function (plain ret) returning uint16_t in AX. MSVC .NET 2003 /O2 /Oi emits the inline strlen scan with 3-byte NOP alignment (lea ecx, [ecx+0]), signed int length guard (test ebx, ebx; jle), sign-extended char promotion (movsx eax, byte ptr [esi+ebp]) into CRT tolower (je_crt_006b4aff), and signed idiv by 0xFE4D. Edge cases: Empty string returns 0; passing NULL causes an access violation in strlen; signed char values >= 0x80 sign-extend before tolower.
 */

#include "je_common.h"
#include <string.h>
#include <ctype.h>

uint16_t __cdecl ComputeStringHash(const char* str) {
    int len = (int)strlen(str);
    if (!len) {
        return 0;
    }
    int hash = 1;
    for (int i = 0; i < len; ++i) {
        hash = (tolower(str[i]) * hash) % 0xFE4D;
    }
    return (uint16_t)hash;
}
