// Function: je_crt_00554650
// Address:  0x00554650 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:10.266Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554650
/*
 * Notes:
 * Purpose: Destructor of a polymorphic derived runtime/controller class (sub_00554650, called from je_crt_00554860). During teardown it resets its vtable pointer, checks a target interface pointer retrieved through the context provider at +0x28, and if non-null clears/detaches state by calling vtable slot 36 (+0x90) with argument 0 before unwinding its member subobjects and base class in reverse construction order.
 * 
 * Struct & Subobject Offsets:
 * - +0x00: vtable pointer (__vfptr) and base class subobject CBaseController (0x00..0xd3, destroyed by je_crt_0051e490).
 * - +0x28: IContextProvider* m_pProvider; virtual slot 0 (+0x00) returns CContextData*.
 * - CContextData+0x6c: ITargetObject* m_pTarget, returned by an inline accessor GetTarget(); when non-null, virtual slot 36 (+0x90) is called with 0.
 * - +0xd4: member subobject CSubObjectA (destroyed by je_game_00513df0).
 * - +0x2c4: member subobject CSubObjectB (destroyed by je_crt_00522120).
 * 
 * ABI & Codegen Rationale: Built with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), this __thiscall destructor establishes a 3-state SEH unwind frame (fs:0x0, this spilled at [esp+0x4], try-state at [esp+0x10] stepping 2 -> 1 -> 0 -> -1 with byte stores for states 1 and 0) covering the virtual calls and external non-throw() member/base destructors. Using an inline GetTarget() method on CContextData reproduces the exact instruction selection: it emits mov eax, [eax+0x6c] + test eax, eax instead of cmp [eax+0x6c], 0, and loads the second call's this pointer directly into ecx (mov ecx, [eax+0x6c]; mov eax, [ecx]) without an extra register move.
 * 
 * Edge Cases: m_pProvider (+0x28) and the CContextData* returned by GetContext() are dereferenced without null checks, so custom subclasses or teardown hooks must keep both valid until this destructor runs. GetContext() is invoked twice when m_pTarget is non-null (once for the null check and once before vtable+0x90), which any hook or mock on slot 0 must tolerate.
 */

#include "je_common.h"

class ITargetObject {
public:
    virtual void VFunc00() = 0;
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
    virtual void ClearState(int value) = 0;
};

struct CContextData {
    uint8_t m_pad00[0x6c];
    ITargetObject* m_pTarget;
    ITargetObject* GetTarget() { return m_pTarget; }
};

class IContextProvider {
public:
    virtual CContextData* GetContext() = 0;
};

class CSubObjectA {
public:
    ~CSubObjectA();
    uint8_t m_data[0x1f0];
};

class CSubObjectB {
public:
    ~CSubObjectB();
    uint8_t m_data[0x10];
};

class CBaseController {
public:
    virtual ~CBaseController();
    uint8_t m_pad04[0x24];
    IContextProvider* m_pProvider;
    uint8_t m_pad2c[0xa8];
};

class sub_00554650 : public CBaseController {
public:
    virtual ~sub_00554650();
    CSubObjectA m_subA;
    CSubObjectB m_subB;
};

sub_00554650::~sub_00554650() {
    if (m_pProvider->GetContext()->GetTarget() != 0) {
        m_pProvider->GetContext()->GetTarget()->ClearState(0);
    }
}
