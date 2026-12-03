// Function: je_game_004f5520
// Address:  0x004f5520 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:52.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5520
/*
 * Notes:
 * Purpose: Default constructor for derived game-logic object sub_004f5520 (size 0x4c bytes) inheriting from a 0x2c-byte polymorphic base class BaseObj in BioWare_GameLogic.cpp. Struct layout & offsets: +0x00 vtable pointer (set to BaseObj vtable during base construction, then updated to sub_004f5520 vtable); +0x04 zeroed uint32_t; +0x08..+0x10 zero-initialized 3-float vector (Vec3Init); +0x14, +0x18, +0x20 zeroed uint32_t fields in BaseObj body; +0x24 float initialized from extern global g_f1; +0x1c and +0x28 zeroed in derived constructor body; +0x2c..+0x34 zero-initialized 3-float vector; +0x3c float initialized from extern global g_f2; +0x40, +0x44, +0x48, and +0x38 zeroed in derived body. ABI & codegen rationale: Uses __thiscall (this in ECX, preserved/returned in EAX, plain ret). Reading extern globals g_f1/g_f2 via ds:<addr> prevents MSVC 2003 /O2 from dead-store eliminating BaseObj's [eax] vtable write because potential aliasing between `this` and external globals forces the first vptr store to remain live. Member initializer order places the 3-dword vector and ds:<addr> load before body zero-stores in both BaseObj and sub_004f5520. Edge cases: No branches, no stack frame, no SEH, and no callee calls; assumes `this` is non-null.
 */

#include "je_common.h"

extern float g_f1;
extern float g_f2;

struct Vec3Init {
    float x, y, z;
    Vec3Init() : x(0.0f), y(0.0f), z(0.0f) {}
};

class BaseObj {
public:
    virtual void vfunc0() {}
    uint32_t m_04;
    Vec3Init m_08;
    uint32_t m_14;
    uint32_t m_18;
    uint32_t m_1c;
    uint32_t m_20;
    float m_24;
    uint32_t m_28;

    BaseObj() : m_24(g_f1) {
        m_04 = 0;
        m_14 = 0;
        m_18 = 0;
        m_20 = 0;
    }
};

class sub_004f5520 : public BaseObj {
public:
    virtual void vfunc0() {}
    Vec3Init m_2c;
    uint32_t m_38;
    float m_3c;
    uint32_t m_40;
    uint32_t m_44;
    uint32_t m_48;

    sub_004f5520();
};

sub_004f5520::sub_004f5520() : BaseObj(), m_3c(g_f2) {
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_38 = 0;
    m_1c = 0;
    m_28 = 0;
}
