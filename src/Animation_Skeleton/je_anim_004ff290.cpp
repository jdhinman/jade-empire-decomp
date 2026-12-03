// Function: je_anim_004ff290
// Address:  0x004ff290 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:32.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff290
/*
 * Notes:
 * Purpose: Member function in Animation_Skeleton.cpp (thiscall, 0 stack arguments) that guards on a skeleton state/data field at offset 0x40 and, when active/non-null, dispatches virtual slot 7 (vtable offset +0x1c) to forward the object's stored 16-byte CResRef along with a default/empty CResRef, 0, and 0xff (255), returning 1 on dispatch and 0 otherwise.
 * 
 * Struct offsets on this:
 * - +0x00 (4 B): vptr (virtual table pointer; slot 7 at +0x1c is invoked).
 * - +0x04 (16 B, 0x04..0x13): CResRef-sized resource reference copied by value (4 dwords) as the second argument.
 * - +0x14..+0x3f (44 B): unreferenced member fields.
 * - +0x40 (4 B): 32-bit pointer/flag checked against 0 before dispatch.
 * 
 * ABI and codegen rationale: MSVC .NET 2003 /O2 constructs the first 16-byte CResRef argument directly in-place on the stack via implicit conversion from const char* (calling je_res_00656c00 with ecx=esp) only when passed implicitly as a string literal rather than an explicit temporary, which otherwise allocates a $T1360 stack local. Using an early return (if (!m_nData) return 0;) reproduces the exact jne L10 branch and interleaved push edi prologue. Edge cases: if +0x40 is 0, no CResRef constructor or virtual call occurs and 0 is returned.
 */

#include "je_common.h"

struct AnimResRef : public CResRef {
    AnimResRef(const char* name);
};

class CAnimSkeleton {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int v7(AnimResRef a, AnimResRef b, void* c, int d);

    AnimResRef m_resRef;
    uint8_t m_pad14[0x2c];
    int m_nData;

    int sub_004ff290();
};

int CAnimSkeleton::sub_004ff290() {
    if (!m_nData) {
        return 0;
    }
    v7("", m_resRef, 0, 0xff);
    return 1;
}
