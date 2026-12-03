// Function: je_crt_0053fa90
// Address:  0x0053fa90 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:28.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fa90
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x0053FA90, 84 bytes, 30 instructions, plain ret with this in ecx and 0 stack arguments). Purpose: queries a subsystem/entry object with ID 0x5F (95) via the provider interface at this+0x28, verifies ownership against this, and dispatches a 16-byte event/payload packet to the entry's second virtual method (+0x04). Struct offsets: TargetObj+0x04 holds uint32_t m_f04, TargetObj+0x10 holds uint32_t m_f10, and TargetObj+0x28 holds Provider* m_pProvider (vtable slot +0x00 returns HelperObj*). HelperObj::FindSub (callee je_crt_0055d9f0) takes 0x5F and returns SubObj* (kept in edi), and SubObj::GetOwner (callee je_crt_0056e2f0) returns the owning object pointer compared against esi (this). ABI and codegen rationale: storing m_pProvider->GetHelper() into a separate local before calling FindSub(0x5f) prevents MSVC from pre-pushing 0x5F prior to call DWORD PTR [eax]. Initializing the 0x10-byte local struct in field order (0, 0xfffffff0/-16, m_f04, m_f10) and passing it by const reference matches the exact register preload of ecx/edx, address push (lea ecx, [esp+0x8]; push ecx), and deferred immediate/edx stores before call DWORD PTR [eax+0x4]. Edge cases: if sub->GetOwner() != this, the function branches directly to the epilogue without constructing or dispatching the local packet; callers must ensure m_pProvider (+0x28) and the returned helper and sub pointers are non-null.
 */

#include "je_common.h"

struct LocalData {
    uint32_t m_a;
    int32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
};

struct TargetObj;
struct SubObj {
    virtual void vfn0();
    virtual void vfn1(const LocalData &data);
    TargetObj *GetOwner();
};

struct HelperObj {
    SubObj *FindSub(int32_t id);
};

struct Provider {
    virtual HelperObj *GetHelper();
};

struct TargetObj {
    uint32_t pad00;
    uint32_t m_f04;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t m_f10;
    uint32_t pad14[5];
    Provider *m_pProvider;

    void sub_0053fa90();
};

void TargetObj::sub_0053fa90() {
    HelperObj *helper = m_pProvider->GetHelper();
    SubObj *sub = helper->FindSub(0x5f);
    if (sub->GetOwner() == this) {
        LocalData data;
        data.m_a = 0;
        data.m_b = -16;
        data.m_c = m_f04;
        data.m_d = m_f10;
        sub->vfn1(data);
    }
}
