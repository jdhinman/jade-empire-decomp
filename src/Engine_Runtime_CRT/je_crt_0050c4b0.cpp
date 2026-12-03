// Function: je_crt_0050c4b0
// Address:  0x0050c4b0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:14.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c4b0
/*
 * Notes:
 * Purpose: sub_0050c4b0 (je_crt_0050c4b0) in Engine_Runtime_CRT.cpp guards a pair of runtime/CRT helper calls behind three null/zero checks and returns a 4-byte global state value. Struct offsets: Arg1Obj has its vtable at +0x00 with virtual SubTarget* GetSub() at vtable offset +0x18 (slot 6), an unused 4-byte field at +0x04, and a 4-byte Handle4 wrapper at +0x08 whose copy constructor checks (this != &rhs) before copying its 32-bit payload. ABI and codegen rationale: HostClass::sub_0050c4b0 uses __thiscall with two stack arguments (ret 0x8) and does not reference ecx. Under MSVC 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), obj->GetSub()->Method(0x3d, 0, -1, 0x40000000) hoists the vtable read into edx, pushes the four arguments right-to-left, calls vtable slot +0x18, moves eax into ecx, and calls je_crt_004be030 (__thiscall, ret 0x10). Next, passing obj->m_handle8 by value to __cdecl helper_5039c0(Handle4, 0xae, 0) pushes 0 and 0xae, reserves 4 bytes with push ecx, and inlines Handle4's copy constructor at esp (cmp ecx, eax; je ...; mov eax, [eax]; mov [ecx], eax) before calling je_crt_005039c0 and cleaning 0xc bytes. Edge cases: If obj is null, obj->GetSub() returns null, or flag is zero, all three branches jump straight to loading and returning g_ret_val.
 */

#include "je_common.h"

struct Handle4 {
    uint32_t val;
    Handle4(const Handle4& rhs) {
        if (this != &rhs) {
            val = rhs.val;
        }
    }
};

struct SubTarget {
    void Method(int a, int b, int c, uint32_t d);
};

struct Arg1Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual SubTarget* GetSub();
    uint32_t m_pad4;
    Handle4 m_handle8;
};

extern "C" void helper_5039c0(Handle4 h, uint32_t a, uint32_t b);
extern int g_ret_val;

struct HostClass {
    int sub_0050c4b0(Arg1Obj* obj, int flag);
};

int HostClass::sub_0050c4b0(Arg1Obj* obj, int flag) {
    if (obj && obj->GetSub() && flag) {
        obj->GetSub()->Method(0x3d, 0, -1, 0x40000000);
        helper_5039c0(obj->m_handle8, 0xae, 0);
    }
    return g_ret_val;
}
