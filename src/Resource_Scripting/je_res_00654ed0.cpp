// Function: je_res_00654ed0
// Address:  0x00654ed0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:35:21.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654ed0
/*
 * Notes:
 * Purpose: Located in Resource_Scripting.cpp and called from initialization and animation/CRT paths (je_crt_00428d50, je_crt_00429470, je_crt_00450880, je_crt_00450a40, je_crt_00451120, je_anim_004531a0), sub_00654ed0 acts as a lightweight validity/non-empty predicate (e.g., IsValid) on a resource reference or boolean-flagged header object. Struct offsets: offset +0x00 is a 1-byte character or flag (modeled here as m_name[0] inside a 16-byte CResRef-layout buffer); no other offsets are accessed. ABI & codegen rationale: Declared as a 0-argument const member function so MSVC .NET 2003 assigns __thiscall (this in ECX, plain ret). Returning bool from m_name[0] != '\0' causes the compiler to zero EAX upfront (xor eax, eax), reuse AL (0) for a compact 2-byte byte comparison (cmp BYTE PTR [ecx], al), materialize the boolean in AL (setne al), and return. Edge cases: Passing a null this pointer will fault on [ecx]; returns false when the leading byte is '\0' and true for any non-zero byte (including whitespace).
 */

#include "je_common.h"

struct CResourceRef {
    char m_name[16];
    bool sub_00654ed0() const;
};

bool CResourceRef::sub_00654ed0() const {
    return m_name[0] != '\0';
}
