// Function: je_crt_00501000
// Address:  0x00501000 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:04.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501000
/*
 * Notes:
 * Purpose: sub_00501000 (je_crt_00501000) is the virtual destructor of a derived runtime class inheriting from a polymorphic base (CBaseRuntime). When destroyed, it shuts down and deletes an owned polymorphic sub-object stored at offset +0x90 if present; otherwise it notifies the base object via je_crt_004ff820(0xFE). On exit it runs the inlined base destructor, which resets the vtable pointer to the base class and invokes je_crt_004ff820(0xFF).
 * 
 * Struct Layout & Offsets:
 * - +0x00: vtable pointer (set to derived vtable on entry and restored to base vtable during inlined base destruction).
 * - +0x04..+0x8F: 0x8C bytes of inherited base-class state.
 * - +0x90: ISubObject* m_pSubObject, pointing to a polymorphic interface whose vtable defines a virtual destructor at +0x00 (invoked with scalar-deleting flag 1) and a 4-argument __thiscall method at +0x90 (vtable index 36), called as Shutdown(0, 0, 0, 3).
 * 
 * ABI & Codegen Rationale:
 * Compiled under MSVC .NET 2003 (/O2 /Ob2 /EHsc), the destructor uses __thiscall (this in ECX, 0 stack args) and installs a standard fs:0 SEH frame saving this to the stack slot. EH state transitions to 0 during the derived body so that any exception thrown by Shutdown, delete, or je_crt_004ff820(0xFE) unwinds into CBaseRuntime::~CBaseRuntime(). Defining CBaseRuntime::~CBaseRuntime() inline allows /Ob2 to inline the base teardown at the end of the function, transitioning EH state back to -1, restoring the base vtable, and scheduling push 0xFF / mov ecx, esi ahead of the state and vtable stores.
 * 
 * Edge Cases:
 * If m_pSubObject is NULL on entry, virtual calls are skipped and je_crt_004ff820(0xFE) is called instead. Because Shutdown(0, 0, 0, 3) is an indirect virtual call that could mutate object state, m_pSubObject is reloaded from [this+0x90] and null-checked again before calling the deleting destructor, then unconditionally zeroed to prevent dangling pointers during base teardown.
 */

#include "je_common.h"

class ISubObject {
public:
    virtual ~ISubObject();
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc31() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual void Shutdown(int a, int b, int c, int mode) = 0;
};

class CBaseRuntime {
public:
    uint8_t m_pad[0x8c];
    virtual ~CBaseRuntime() {
        je_crt_004ff820(0xff);
    }
    void je_crt_004ff820(int code);
};

class sub_00501000 : public CBaseRuntime {
public:
    ISubObject* m_pSubObject;
    virtual ~sub_00501000();
};

sub_00501000::~sub_00501000() {
    if (m_pSubObject != 0) {
        m_pSubObject->Shutdown(0, 0, 0, 3);
        delete m_pSubObject;
        m_pSubObject = 0;
    } else {
        je_crt_004ff820(0xfe);
    }
}
