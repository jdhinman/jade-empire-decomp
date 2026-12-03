// Function: je_render_005e7d00
// Address:  0x005e7d00 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:46.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7d00
/*
 * Notes:
 * Purpose: Helper predicate in Aurora_Renderer_D3D9.cpp that checks whether string s1 is strictly longer than string s2 and whether the character in s1 immediately following a prefix of length strlen(s2) lowercases to 'a' (0x61), likely used to inspect a variant/suffix tag character in renderer shader or material names. Parameters & Struct Offsets: Takes two __cdecl stack arguments, const char* s1 ([esp+0x4]) and const char* s2 ([esp+0x8]); no struct fields or offsets are accessed. ABI & Codegen Rationale: Declared __cdecl returning bool. Under /O2 /Oi, strlen(s2) and strlen(s1) compile to inline byte-scanning loops. Storing strlen(s2) in a size_t local preserves edx across the second strlen and produces an unsigned ja comparison for strlen(s1) > len. Indexing s1[len] with signed char triggers movsx eax, BYTE PTR [edx+edi] before calling je_crt_006b4aff (CRT tolower), followed by cmp eax, 0x61 and sete cl / mov al, cl. Edge Cases: Returns false when strlen(s1) <= strlen(s2) to prevent out-of-bounds reads; assumes both pointers are non-null NUL-terminated C strings, and sign-extends high-bit chars (>= 0x80) to negative int values when passing to je_crt_006b4aff.
 */

#include "je_common.h"
#include <string.h>

extern "C" int __cdecl je_crt_006b4aff(int c);

bool __cdecl sub_005e7d00(const char* s1, const char* s2) {
    size_t len = strlen(s2);
    if (strlen(s1) <= len) {
        return false;
    }
    return je_crt_006b4aff(s1[len]) == 'a';
}
