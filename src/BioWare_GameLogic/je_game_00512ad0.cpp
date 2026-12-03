// Function: je_game_00512ad0
// Address:  0x00512ad0 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:31.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00512ad0
/*
 * Notes:
 * Purpose: sub_00512ad0 is a teardown/reset member function (BioWare_GameLogic.cpp) that releases up to three owned polymorphic sub-objects on the host controller instance and nulls their pointers.
 * 
 * Struct layout (this in ECX, saved to ESI):
 * - +0x4c (CSubObject4C*): Polymorphic sub-object with virtual destructor at vtable slot 0 (+0x0). Only destroyed and nulled when the guard field at +0x134 is 0.
 * - +0x50 (CSubObject50*): Polymorphic sub-object with virtual destructor at vtable slot 0 (+0x0), a 2-argument virtual method at slot 35 (+0x8c) called with (0, 3), and a 4-argument virtual method at slot 36 (+0x90) called with (0, 0, 0, 3).
 * - +0x130 (CSubObject130*): Polymorphic sub-object whose virtual destructor resides at vtable slot 1 (+0x4, preceded by one virtual method at slot 0) and whose 1-argument virtual method at slot 19 (+0x4c) is invoked with 0xff prior to deletion.
 * - +0x134 (int32_t): Preservation/ownership guard flag; when non-zero, deletion of the +0x4c pointer is skipped.
 * 
 * ABI & Codegen Rationale: Compiled as a standard MSVC .NET 2003 __thiscall member function with 0 stack arguments and void return (pop esi; ret). Because the virtual calls on +0x50 and +0x130 can theoretically alias this, the compiler reloads each member pointer and emits the null guard inside operator delete before invoking the scalar deleting destructor with flag 1. For +0x4c, no call intervenes between the null check and delete, so the optimizer merges the null check and skips both the destructor call and null assignment when +0x4c is already null.
 * 
 * Edge Cases & Modding Notes: Safe to call repeatedly once pointers are nulled; if +0x134 is non-zero, +0x4c remains untouched (likely borrowed or externally owned). Mods hooking or overriding the +0x50 (+0x90/+0x8c) or +0x130 (+0x4c) shutdown hooks should expect immediate scalar deletion afterward and avoid dangling back-references.
 */

#include "je_common.h"

class CSubObject4C {
public:
    virtual ~CSubObject4C();
};

class CSubObject50 {
public:
    virtual ~CSubObject50();
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void ShutdownPhase2(int a, int b) = 0;
    virtual void ShutdownPhase1(int a, int b, int c, int d) = 0;
};

class CSubObject130 {
public:
    virtual void Reserved00() = 0;
    virtual ~CSubObject130();
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void StopChannel(int flags) = 0;
};

class CGameLogicController {
public:
    uint8_t m_pad00[0x4c];
    CSubObject4C* m_pSubObject4C;
    CSubObject50* m_pSubObject50;
    uint8_t m_pad54[0xdc];
    CSubObject130* m_pSubObject130;
    int32_t m_bPreserveSubObject4C;

    void sub_00512ad0();
};

void CGameLogicController::sub_00512ad0() {
    if (m_pSubObject50 != 0) {
        m_pSubObject50->ShutdownPhase1(0, 0, 0, 3);
        m_pSubObject50->ShutdownPhase2(0, 3);
        delete m_pSubObject50;
        m_pSubObject50 = 0;
    }
    if (m_pSubObject130 != 0) {
        m_pSubObject130->StopChannel(0xff);
        delete m_pSubObject130;
        m_pSubObject130 = 0;
    }
    if (m_bPreserveSubObject4C == 0 && m_pSubObject4C != 0) {
        delete m_pSubObject4C;
        m_pSubObject4C = 0;
    }
}
