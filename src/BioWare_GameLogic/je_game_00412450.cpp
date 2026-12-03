// Function: je_game_00412450
// Address:  0x00412450 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:56.466Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412450
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall derived class constructor (VA 0x00412450, 85 bytes, ret 0x4), invoked by je_render_00417260 and several je_game_* initialization paths. It forwards its single 32-bit stack argument to the base class constructor je_render_005ddf00 (20-byte base object spanning +0x00 vtable through +0x10), installs the derived class vtable pointer at +0x00, and returns `this` in EAX (preserved in ESI across the base call). Struct layout (56 bytes total): +0x00 vtable pointer; +0x04..+0x10 base fields; +0x14..+0x1c 12-byte embedded subobject whose default constructor runs first and zeroes +0x1c, +0x18, and +0x14 in reverse field order; +0x20, +0x24, +0x28 three 32-bit scalar fields zeroed in order +0x24, +0x20, +0x28; +0x2c..+0x34 12-byte 3D vector subobject (x, y, z floats) default-constructed to zero and then overwritten in the constructor body via `m_2c = Vec3(0.0f, 0.0f, 0.0f)`. ABI/codegen notes: under /O2 /EHsc, assigning +0x24/+0x20/+0x28 before `m_2c = Vec3(0.0f, 0.0f, 0.0f)` prompts MSVC's scheduler to interleave those three stores between the unrolled struct copy (`ecx -> +0x2c`, `edx -> +0x30`) and `eax -> +0x34`, while retaining the 12-byte stack temporary stores at `[esp+0x4..0xc]` (`sub esp, 0xc` / `add esp, 0xc`). Edge cases: neither member subobject nor base class declares a destructor, avoiding any `fs:0x0` SEH unwind state under `/EHsc`.
 */

#include "je_common.h"

struct Struct14 {
    uint32_t a, b, c;
    Struct14() { c = 0; b = 0; a = 0; }
};

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BaseObj {
    uint32_t m_04, m_08, m_0c, m_10;
    BaseObj(uint32_t arg);
    virtual void vfn0();
};

struct DerivedObj : public BaseObj {
    Struct14 m_14;
    uint32_t m_20, m_24, m_28;
    Vec3 m_2c;
    DerivedObj(uint32_t arg);
    virtual void vfn0();
};

DerivedObj::DerivedObj(uint32_t arg) : BaseObj(arg) {
    m_24 = 0;
    m_20 = 0;
    m_28 = 0;
    m_2c = Vec3(0.0f, 0.0f, 0.0f);
}
