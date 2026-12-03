// Function: je_crt_0051eba0
// Address:  0x0051eba0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:43.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051eba0
/*
 * Notes:
 * Purpose: Member function (sub_0051eba0, 188 bytes) of a composite engine object that dispatches two 32-bit parameters (arg1, arg2) to two embedded polymorphic subobjects before delegating to a base/member helper routine (je_crt_0051ea70). Struct layout & offsets: The owning class contains two embedded virtual subobjects at byte offsets +0x98 (m_first) and +0x15c (m_second), separated by 0xC4 bytes. Both subobjects expose a virtual method at vtable offset +0x10 (vtable slot index 4) with signature VFunc4(int32_t, int32_t, const CResourceKey&). Calling order invokes m_second at +0x15c first, then m_first at +0x98, and finally calls the non-virtual member method on this (ECX = ESI). ABI & codegen rationale: Uses MSVC 2003 __thiscall with two stack arguments cleaned by callee (ret 0x8) and a 0x18-byte local stack frame holding two 12-byte CResourceKey temporaries at [esp+0x0c] and [esp+0x18] under /EHsc SEH states 0 and 1. Passing string literals via implicit converting constructor (je_crt_006534b0) into const CResourceKey& causes VC7.1 to materialize each temporary on the stack, load the vtable into EAX, push the temporary address via LEA EDX + PUSH EDX, and invoke the destructor (je_render_005a1a50) immediately after each virtual call once the EH state resets to -1. Edge cases: Neither subobject pointer is null-checked because both are value-embedded members rather than heap pointers; any exception thrown inside VFunc4 unwinds only the currently active 12-byte CResourceKey temporary via the fs:0x0 handler.
 */

#include "je_common.h"

struct CResourceKey {
    uint32_t m_fields[3];
    CResourceKey(const char* name);
    ~CResourceKey();
};

struct CSubObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4(int32_t arg1, int32_t arg2, const CResourceKey& key);
};

struct CBaseObject {
    void Helper(int32_t arg1, int32_t arg2);
};

struct CTargetObject : public CBaseObject {
    uint8_t m_pad0[0x98];
    CSubObject m_first;
    uint8_t m_pad1[0x15c - 0x98 - sizeof(CSubObject)];
    CSubObject m_second;

    void sub_0051eba0(int32_t arg1, int32_t arg2);
};

void CTargetObject::sub_0051eba0(int32_t arg1, int32_t arg2) {
    m_second.VFunc4(arg1, arg2, "KeyA");
    m_first.VFunc4(arg1, arg2, "KeyB");
    Helper(arg1, arg2);
}
