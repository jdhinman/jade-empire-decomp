// Function: je_crt_0045be90
// Address:  0x0045be90 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:44.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045be90
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall constructor sub_0045be90 (VA 0x0045be90, 90 bytes, 1 stack arg, ret 0x4, returns this in EAX). Sets the vtable pointer at +0x00, initializes +0x1c from a global DWORD (ds:<addr>), and zeroes 18 consecutive DWORD fields from +0x3c through +0x80 in ascending order via the member initializer list before calling the same-TU helper je_crt_0045bdc0 and then storing the constructor argument into +0x08. Key MSVC .NET 2003 (/O2 /Ob2) codegen behavior: because je_crt_0045bdc0 is defined earlier in the same translation unit and is non-inlined (due to loop control flow) without modifying ECX, the compiler's intra-TU register tracking preserves ECX across the call, avoiding esi prologue/epilogue spills and reading [esp+0x4] directly. Edge cases: assumes non-null `this` as a standard C++ constructor and relies on je_crt_0045bdc0 leaving +0x08..+0x80 intact or initialized prior to the +0x08 store.
 */

#include "je_common.h"

extern uint32_t g_defaultVal;

class CRuntimeObj {
public:
    virtual void Dummy();
    void InitInternal();
    CRuntimeObj(uint32_t arg);

    uint32_t m_field04;
    uint32_t m_field08;
    uint32_t m_pad0c[4];
    uint32_t m_field1c;
    uint32_t m_pad20[7];
    uint32_t m_z00, m_z01, m_z02, m_z03, m_z04, m_z05;
    uint32_t m_z06, m_z07, m_z08, m_z09, m_z10, m_z11;
    uint32_t m_z12, m_z13, m_z14, m_z15, m_z16, m_z17;
};

void CRuntimeObj::InitInternal() {
    for (int i = 0; i < 4; ++i) {
        m_pad0c[i] = m_field04 + i;
    }
    for (int j = 0; j < 7; ++j) {
        m_pad20[j] = m_field04 + j;
    }
}

CRuntimeObj::CRuntimeObj(uint32_t arg)
    : m_field1c(g_defaultVal)
    , m_z00(0), m_z01(0), m_z02(0), m_z03(0), m_z04(0), m_z05(0)
    , m_z06(0), m_z07(0), m_z08(0), m_z09(0), m_z10(0), m_z11(0)
    , m_z12(0), m_z13(0), m_z14(0), m_z15(0), m_z16(0), m_z17(0)
{
    InitInternal();
    m_field08 = arg;
}
