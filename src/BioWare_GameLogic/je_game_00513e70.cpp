// Function: je_game_00513e70
// Address:  0x00513e70 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:54.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513e70
/*
 * Notes:
 * Purpose: Virtual destructor for a derived game logic/UI class in BioWare_GameLogic.cpp that releases an owned polymorphic heap object and tears down its embedded subobjects, fixed-size array, and base class.
 * 
 * Struct Layout & Offsets:
 * - 0x000 (0xd4 bytes): Polymorphic base class (vtable pointer at +0x000; destructor je_crt_0051e490).
 * - 0x0d4 (0x1f0 bytes): Embedded member m_memberD4 (destructor je_game_00513df0).
 * - 0x2c4 (0x54c bytes): Embedded member m_member2C4 (destructor je_crt_00523870).
 * - 0x810 (0x098 bytes): Embedded member m_member810 (destructor je_ui_00527350), notably the same 0x98-byte stride as each element in the trailing array.
 * - 0x8a8 (0x004 bytes): Owned polymorphic pointer m_pObj; deleted via vtable slot 0 with deleting flag 1.
 * - 0x8ac (0x980 bytes): Inline array m_array[16] of 0x98-byte objects destroyed in reverse via MSVC CRT eh vector destructor iterator (je_crt_006b2816).
 * 
 * ABI & Codegen Rationale: Compiled as an MSVC .NET 2003 __thiscall virtual destructor (this in ECX, 0 stack args, ESI preserved) with /O2 /EHsc. The compiler sets up an fs:0x0 SEH frame, installs this class's vtable pointer at [esi], sets EH state to 4 during the body (delete m_pObj), then decrements the EH state byte (3 -> 2 -> 1 -> 0) before each member teardown and writes dword -1 before invoking the base class destructor.
 * 
 * Edge Cases: delete m_pObj automatically emits a null check (test ecx, ecx; je) and leaves [esi+0x8a8] unmodified after deletion. Mods extending this class or intercepting destruction should ensure m_pObj points to a valid polymorphic type with a virtual destructor at vtable slot 0 and avoid double-freeing m_pObj if manually cleared before destruction.
 */

#include "je_common.h"

struct DeletableObj {
    virtual ~DeletableObj();
};

struct BaseObj {
    uint8_t m_baseData[0xd0];
    virtual ~BaseObj();
};

struct MemberD4 {
    uint8_t m_data[0x1f0];
    ~MemberD4();
};

struct Member2C4 {
    uint8_t m_data[0x54c];
    ~Member2C4();
};

struct Member810 {
    uint8_t m_data[0x98];
    ~Member810();
};

struct ArrayElem {
    uint8_t m_data[0x98];
    ~ArrayElem();
};

class sub_00513e70 : public BaseObj {
public:
    MemberD4 m_memberD4;
    Member2C4 m_member2C4;
    Member810 m_member810;
    DeletableObj* m_pObj;
    ArrayElem m_array[16];

    virtual ~sub_00513e70();
};

sub_00513e70::~sub_00513e70() {
    delete m_pObj;
}
