// Function: je_crt_00459a30
// Address:  0x00459a30 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:19.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459a30
/*
 * Notes:
 * Purpose: Default __thiscall constructor (returning `this` in EAX) for a 0x5A-byte (90-byte, padded to 0x5C) engine runtime object located in Engine_Runtime_CRT.cpp and invoked by je_crt_0045b010.
 * 
 * Struct Layout & Offsets:
 * - +0x00..+0x13 (SubObj m_sub0, 0x14 bytes): +0x00 is a 12-byte (0x0C) embedded object constructed by je_crt_00653480 with a non-trivial destructor; +0x0C (int32_t) initialized to -1 (0xFFFFFFFF); +0x10 (int32_t) initialized to 1.
 * - +0x14..+0x27 (SubObj m_sub1, 0x14 bytes): same layout, constructed by je_crt_00653480 with +0x0C = -1 and +0x10 = 1.
 * - +0x28..+0x3B (SubObj m_sub2, 0x14 bytes): same layout.
 * - +0x3C..+0x4F (SubObj m_sub3, 0x14 bytes): same layout.
 * - +0x50 (uint32_t): pointer or state dword initialized to 0.
 * - +0x54 (uint16_t): 2-byte field left uninitialized by this constructor.
 * - +0x56, +0x57, +0x58 (int8_t[3]): three sentinel byte indices initialized to -1 (0xFF).
 * - +0x59 (uint8_t bitfield, bit 0): cleared via `and BYTE PTR [esi+0x59], 0xfe`, preserving bits 1..7.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (/O2 /EHsc), constructing four distinct SubObj members (rather than an array, which would invoke __eh_vector_constructor_iterator) inlines SubObj::SubObj() and emits an fs:0x0 SEH registration frame saving `this` at [esp+0x10] with EH unwind states 0, 1, and 2 after each of the first three subobjects completes. Because no throwing operation follows the fourth je_crt_00653480 call, the compiler omits a state-3 transition. Assigning m_flag, m_field56..58, and m_field50 in the constructor body reproduces the exact store order, `or ebx, -1` constant materialization, and early reload of the saved fs:0x0 link into ECX before epilogue restoration.
 * 
 * Edge Cases: If je_crt_00653480 throws during construction of m_sub1, m_sub2, or m_sub3, the MSVC C++ EH unwinder destructs only the previously constructed Inner subobjects in reverse order using the saved `this` pointer and state index. Note that +0x54..+0x55 and upper bits 1..7 of +0x59 are intentionally left untouched and retain prior memory contents.
 */

#include "je_common.h"

struct Inner {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    Inner();
    ~Inner();
};

struct SubObj {
    Inner m_inner;
    int32_t m_fieldC;
    int32_t m_field10;
    SubObj() : m_fieldC(-1), m_field10(1) {}
};

class sub_00459a30 {
public:
    SubObj m_sub0;
    SubObj m_sub1;
    SubObj m_sub2;
    SubObj m_sub3;
    uint32_t m_field50;
    uint16_t m_field54;
    int8_t m_field56;
    int8_t m_field57;
    int8_t m_field58;
    uint8_t m_flag : 1;

    sub_00459a30();
};

sub_00459a30::sub_00459a30()
{
    m_flag = 0;
    m_field56 = -1;
    m_field57 = -1;
    m_field58 = -1;
    m_field50 = 0;
}
