// Function: je_crt_005293c0
// Address:  0x005293c0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:12.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005293c0
/*
 * Notes:
 * Purpose: Member setter (sub_005293c0, 85 bytes, __thiscall taking one 32-bit argument and returning via ret 0x4) that updates a 6-bit bitfield on TargetObj and propagates the updated value and an invalidation/reset call (-1) through a linked sub-object.
 * 
 * Struct offsets: TargetObj stores a uint32_t 6-bit bitfield (mask 0x3f) at +0x30 and a MidObj* pointer at +0x34. MidObj stores non-zero guard fields at +0x0c and +0x10 and an InnerObj* pointer at +0x58. InnerObj exposes virtual methods at vtable+0x20 (slot 8, taking uint8_t) and vtable+0x50 (slot 20, taking int32_t).
 * 
 * ABI and codegen rationale: MSVC 2003 /O2 lowers assignment to a 6-bit uint32_t bitfield into xor/and 0x3f/xor against DWORD PTR [esi+0x30]. Narrowing the bitfield to uint8_t for vtable+0x20 produces mov al, BYTE PTR [esi+0x30]; and al, 0x3f; push eax. After the first virtual call, esi is reloaded from [esi+0x34] without re-testing m_34 for null, matching the nested check on m_34->m_58, m_34->m_10, and m_34->m_0c before tail-calling vtable+0x50(-1) via pop esi; mov DWORD PTR [esp+0x4], 0xffffffff; jmp DWORD PTR [edx+0x50].
 * 
 * Edge cases: If m_34 or m_34->m_58 is null before the first dispatch, or if m_34->m_58, m_34->m_10, or m_34->m_0c is zero afterward, the function exits cleanly via pop esi; ret 0x4. Because the inner guard omits a second null check on m_34, callers/modders overriding vtable+0x20 must not clear TargetObj+0x34 during that callback.
 */

#include "je_common.h"

struct InnerObj {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08(uint8_t val);
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(int32_t arg);
};

struct MidObj {
    uint8_t pad00[0x0c];
    uint32_t m_0c;
    uint32_t m_10;
    uint8_t pad14[0x44];
    InnerObj* m_58;
};

struct TargetObj {
    uint8_t pad00[0x30];
    uint32_t m_bits : 6;
    MidObj* m_34;
    void sub_005293c0(uint32_t val);
};

void TargetObj::sub_005293c0(uint32_t val) {
    m_bits = val;
    if (m_34 && m_34->m_58) {
        m_34->m_58->vf08((uint8_t)m_bits);
        if (m_34->m_58 && m_34->m_10 && m_34->m_0c) {
            m_34->m_58->vf20(-1);
        }
    }
}
