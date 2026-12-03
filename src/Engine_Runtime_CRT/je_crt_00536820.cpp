// Function: je_crt_00536820
// Address:  0x00536820 (623 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:53.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536820
/*
 * Notes:
 * Purpose: Non-virtual C++ destructor (sub_00536820::~sub_00536820) that destroys a large composite object composed of 36 subobjects in strict reverse declaration order with full MSVC /EHsc exception-unwinding protection. Struct layout and offsets: +0x0000 (size 0x3250) holds BaseObj, inherited as the base subobject and destroyed last at EH state 0xffffffff; +0x3250 (size 0x02c4) holds MidObj, destroyed at EH state 0x00; +0x3514 through +0x7504 hold 34 distinct ItemObj members (stride 0x01f0 each, total object size 0x76f4), destroyed from +0x7504 (EH state 0x22) down to +0x3514 (EH state 0x01) via je_game_00513df0. ABI and codegen rationale: Uses MSVC 7.1 __thiscall convention (this in ECX, preserved in ESI and spilled to [esp+0x4] for SEH unwind funclets) under /O2 /Oy /EHsc with frame-pointer omission and an fs:0x0 EH frame whose state at [esp+0x10] decrements by 1 before each subobject teardown. Declaring the 34 ItemObj fields as individual members rather than a C array avoids _ehvec_dtor and produces the exact 34 inline call sequence and scheduler ordering. Edge cases: No vtable pointer write is emitted because the destructor is non-virtual; mods altering member sizes or insertion order must update the entire 0x3250/0x3514/0x76f4 layout consistently to prevent misaligned teardown or corrupt EH unwinding.
 */

#include "je_common.h"

struct BaseObj {
    uint8_t pad[0x3250];
    ~BaseObj();
};

struct MidObj {
    uint8_t pad[0x2c4];
    ~MidObj();
};

struct ItemObj {
    uint8_t pad[0x1f0];
    ~ItemObj();
};

struct sub_00536820 : BaseObj {
    MidObj m_mid;
    ItemObj m_item00;
    ItemObj m_item01;
    ItemObj m_item02;
    ItemObj m_item03;
    ItemObj m_item04;
    ItemObj m_item05;
    ItemObj m_item06;
    ItemObj m_item07;
    ItemObj m_item08;
    ItemObj m_item09;
    ItemObj m_item10;
    ItemObj m_item11;
    ItemObj m_item12;
    ItemObj m_item13;
    ItemObj m_item14;
    ItemObj m_item15;
    ItemObj m_item16;
    ItemObj m_item17;
    ItemObj m_item18;
    ItemObj m_item19;
    ItemObj m_item20;
    ItemObj m_item21;
    ItemObj m_item22;
    ItemObj m_item23;
    ItemObj m_item24;
    ItemObj m_item25;
    ItemObj m_item26;
    ItemObj m_item27;
    ItemObj m_item28;
    ItemObj m_item29;
    ItemObj m_item30;
    ItemObj m_item31;
    ItemObj m_item32;
    ItemObj m_item33;
    ~sub_00536820();
};

sub_00536820::~sub_00536820() {}
