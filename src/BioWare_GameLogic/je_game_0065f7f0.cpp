// Function: je_game_0065f7f0
// Address:  0x0065f7f0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:30.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f7f0
/*
 * Notes:
 * BioWare_GameLogic.cpp constructor sub_0065f7f0 (VA 0x0065F7F0, 79 bytes, __thiscall returning this in EAX with 0 stack arguments). Constructs a derived game logic object (minimum size 0x34 bytes) whose inlined base constructor first installs the base vtable pointer at +0x00 and constructs a 20-byte resource object at +0x0c via je_res_00654d20. It then zeroes +0x08 and invokes je_res_00655210 on the +0x0c subobject with a global resource name string and a hidden 16-byte stack sret buffer (sub esp, 0x10) for an unused CResRef return value—accounting for the uninitialized [esp+0x10] temporary and absence of a /GS stack cookie. Afterward it zeroes +0x04 and +0x24, +0x28, +0x2c, +0x20, +0x30 using EDI=0 across the call, overwrites +0x00 with the derived vtable pointer, and returns this. Edge cases: no SEH frame is emitted because ResObj has no destructor, and caller/modding hooks must preserve the two-stage vptr initialization if subclassing.
 */

#include "je_common.h"

struct ResObj {
    uint32_t data[5];
    ResObj();
    CResRef Load(const char *name);
};

extern const char g_szResName[];

struct BaseObj {
    uint32_t m_f04;
    uint32_t m_f08;
    ResObj m_res;
    uint32_t m_f20;
    uint32_t m_f24;
    uint32_t m_f28;
    uint32_t m_f2c;
    uint32_t m_f30;

    virtual void vfn0();
    BaseObj() {
        m_f08 = 0;
        m_res.Load(g_szResName);
        m_f04 = 0;
        m_f24 = 0;
        m_f28 = 0;
        m_f2c = 0;
        m_f20 = 0;
        m_f30 = 0;
    }
};

struct DerivedObj : public BaseObj {
    virtual void vfn0();
    DerivedObj();
};

DerivedObj::DerivedObj() {}
