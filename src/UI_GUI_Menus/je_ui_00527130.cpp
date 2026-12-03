// Function: je_ui_00527130
// Address:  0x00527130 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:57.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527130
/*
 * Notes:
 * Purpose: sub_00527130 (UI_GUI_Menus.cpp) is the __thiscall constructor (7 stack args, ret 0x1c, returning this in eax) for a 0x2c-byte GUI menu resource/element descriptor.
 * 
 * Struct Layout & Offsets:
 * - +0x00..+0x0f (16 B): m_resRef (CResRef-compatible 16-byte resource reference). Default-constructed via je_res_00654d20, then assigned from arg1 (name) via je_res_00655020 (CResRef::operator=(const char*)), which returns a 16-byte value by hidden stack return pointer ([esp+0x08], discarded).
 * - +0x10 (4 B): m_field10, initialized from arg4 (v10).
 * - +0x14 (4 B): m_field14, initialized from arg6 (v14).
 * - +0x18..+0x20 (12 B): m_vec (float x, y, z). First zeroed by its inlined default constructor using callee-saved edi=0 before the je_res_00655020 call, then overwritten in the constructor body by a 3-dword copy from arg7 (const MenuVec3& pos).
 * - +0x24 (4 B): Packed bitfield dword. Bit 0 (m_bit0) is cleared to 0; bit 1 (m_bit1) receives arg2 & 1; bits 2..5 (m_bits2_5) receive arg3 & 0xf; bits 6..11 (m_bits6_11) receive arg5 & 0x3f. Bits 12..31 are masked with 0xfffff000 and preserved.
 * - +0x28 (4 B): m_field28, set to 0 by reusing edi.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), neither ResRefObj nor MenuVec3 has a non-trivial destructor, so no SEH unwind handler (fs:0x0) is generated. The 0x10-byte local frame holds only the unused by-value return temporary from ResRefObj::operator=. MSVC merges the four contiguous bitfield writes into one Horner-style shift-and-or sequence from bits 6..11 down to bit 0.
 * 
 * Edge Cases for Modders: Bits 12..31 of +0x24 are preserved rather than zeroed, so heap allocations should zero-fill or initialize upper flags separately if needed. Values passed for flag, nib, and six are silently masked to 1, 4, and 6 bits respectively, and pos is dereferenced unconditionally without a null check.
 */

#include "je_common.h"

struct ResRefObj {
    char data[16];
    ResRefObj();
    ResRefObj operator=(const char* name);
};

struct MenuVec3 {
    float x, y, z;
    MenuVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct sub_00527130 {
    ResRefObj m_resRef;
    int32_t m_field10;
    int32_t m_field14;
    MenuVec3 m_vec;
    uint32_t m_bit0 : 1;
    uint32_t m_bit1 : 1;
    uint32_t m_bits2_5 : 4;
    uint32_t m_bits6_11 : 6;
    int32_t m_field28;

    sub_00527130(const char* name, int32_t flag, uint32_t nib, int32_t v10, uint32_t six, int32_t v14, const MenuVec3& pos);
};

sub_00527130::sub_00527130(const char* name, int32_t flag, uint32_t nib, int32_t v10, uint32_t six, int32_t v14, const MenuVec3& pos) {
    m_resRef = name;
    m_field10 = v10;
    m_field14 = v14;
    m_bit0 = 0;
    m_bit1 = flag;
    m_bits2_5 = nib;
    m_bits6_11 = six;
    m_vec = pos;
    m_field28 = 0;
}
