// Function: je_res_00658b90
// Address:  0x00658b90 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:45.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658b90
/*
 * Notes:
 * Purpose: Constructor (0x00658b90, Resource_Scripting.cpp) for a multiply-inherited scripting resource class deriving from two polymorphic base classes (Base1 at +0x00 and Base2 at +0x1c). It initializes both base subobjects, constructs three 12-byte container members via je_crt_00653480, and invokes je_res_00657f30 on `this` to initialize the remaining object state.
 * 
 * Struct Layout & Offsets:
 * - +0x00 (4 B): Base1 vftable pointer (set to Base1::vftable in inlined Base1::Base1, then overwritten with the derived primary vftable).
 * - +0x04 (4 B): Base1 dword field, zeroed after the je_res_00655210 call.
 * - +0x08 (4 B): Base1 dword field, zeroed before the je_res_00655210 call.
 * - +0x0c (16 B): Base1 embedded subobject constructed by je_res_00654d20, then configured by je_res_00655210 with a static tag pointer and a discarded 16-byte by-value return temporary.
 * - +0x1c (4 B): Base2 vftable pointer (set to Base2::vftable in inlined Base2::Base2, then overwritten with the derived secondary vftable).
 * - +0x20 (12 B): First container member (constructed by je_crt_00653480, non-trivial destructor).
 * - +0x2c..+0x63 (56 B): Deferred/POD fields not initialized in the member initializer list (handled by je_res_00657f30 or later).
 * - +0x64 (12 B): Second container member (constructed by je_crt_00653480, non-trivial destructor).
 * - +0x70 (12 B): Third container member (constructed by je_crt_00653480, non-trivial destructor).
 * 
 * ABI & Codegen Rationale: Uses standard MSVC .NET 2003 __thiscall constructor ABI (this in ECX, returns this in EAX). The 0x14-byte local frame holds the spilled `this` pointer at [esp+0x8] (required by `/EHsc` unwind funclets) and the 16-byte hidden sret buffer at [esp+0xc] passed as the leftmost stack argument to je_res_00655210. Inlining Base1 and Base2 constructors preserves the intermediate vftable stores and emits five EH state transitions (states 0..4) corresponding to Base1, Base2, and the three container members.
 * 
 * Edge Cases & Exception Safety: Because the +0x0c subobject has a trivial destructor, no EH state transition occurs between je_res_00654d20 and je_res_00655210. If any subsequent member constructor or je_res_00657f30 throws, the MSVC `/EHsc` handler unwinds already-constructed containers and both polymorphic bases in reverse construction order before propagating the exception.
 */

#include "je_common.h"

struct Ret16 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
};

extern const char g_resTag[];

struct SubObj {
    uint32_t m_data[4];
    SubObj();
    Ret16 SetTag(const char* tag);
};

struct CrtObj {
    uint32_t m_data[3];
    CrtObj();
    ~CrtObj();
};

struct Base1 {
    uint32_t m_field04;
    uint32_t m_field08;
    SubObj m_sub;

    Base1() {
        m_field08 = 0;
        m_sub.SetTag(g_resTag);
        m_field04 = 0;
    }
    virtual ~Base1();
};

struct Base2 {
    Base2() {}
    virtual ~Base2();
};

struct sub_00658b90 : public Base1, public Base2 {
    CrtObj m_obj20;
    uint32_t m_pad[14];
    CrtObj m_obj64;
    CrtObj m_obj70;

    sub_00658b90();
    virtual ~sub_00658b90();
    void InitFields();
};

sub_00658b90::sub_00658b90() {
    InitFields();
}
