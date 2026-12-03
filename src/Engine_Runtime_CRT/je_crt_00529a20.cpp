// Function: je_crt_00529a20
// Address:  0x00529a20 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:43.487Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529a20
/*
 * Notes:
 * Purpose: Copy constructor (__thiscall, 1 stack parameter `const sub_00529a20& other`, `ret 0x4`, returning `this` in `eax`) for a 0x38-byte UI/resource-backed class in Jade Empire (`Engine_Runtime_CRT.cpp`, paired with `je_ui_005291d0`).
 * 
 * Struct layout and offsets:
 * - 0x00..0x0B: 12-byte base subobject (`BaseObj`, e.g. managed array/list) default-constructed via `je_crt_00653480` with a non-trivial destructor and copy-assigned via `je_crt_00653700`.
 * - 0x0C..0x0F: 32-bit scalar field (`m_field0c`), copied directly from `other` right after base assignment.
 * - 0x10..0x1F: 16-byte resource reference (`ResRef16` / `CResRef`), default-constructed via `je_res_00654d20` (trivial destructor, so EH state stays 0) and updated from `other` via member setter `je_ui_005291d0(this, &other.m_resRef)`.
 * - 0x20..0x2B: 12-byte 3-float vector (`Vec3`), default-initialized to (0.0f, 0.0f, 0.0f) during member initialization and then overwritten by compiler-generated 12-byte assignment.
 * - 0x2C..0x2F: 32-bit scalar field (`m_field2c`), copied between the two bitfield copies.
 * - 0x30..0x33: Bitfield word holding a 6-bit field (bits 0..5, mask 0x3f) and a 1-bit flag (bit 6, mask 0x40), copied with MSVC's `dst ^= (dst ^ src) & mask` idiom.
 * - 0x34..0x37: 32-bit pointer/handle (`m_field34`), zero-initialized in the member initializer list and deliberately not copied from `other` to avoid aliasing per-instance runtime state.
 * 
 * ABI/codegen and edge cases: Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-`), `BaseObj`'s destructor establishes the single SEH unwind state (`0` at `[esp+0x14]`, with `this` homed at `[esp+0x8]`), ensuring `~BaseObj()` runs if `je_res_00654d20`, `je_crt_00653700`, or `je_ui_005291d0` throws. Relying on the compiler-generated `Vec3::operator=` (instead of a manual inline assignment) produces `lea edx, [edi+0x20]` and matches MSVC's register scheduling across the bitfield updates. Note that bits 7..31 of offset 0x30 are preserved uninitialized and `m_field34` always starts as null on copy.
 */

#include "je_common.h"

struct BaseObj {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    BaseObj();
    ~BaseObj();
    BaseObj& operator=(const BaseObj& other);
};

struct ResRef16 {
    char m_name[16];
    ResRef16();
};

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct sub_00529a20 : public BaseObj {
    uint32_t m_field0c;
    ResRef16 m_resRef;
    Vec3 m_vec;
    uint32_t m_field2c;
    uint32_t m_bf0 : 6;
    uint32_t m_bf1 : 1;
    void* m_field34;

    void SetResRef(const ResRef16& res);
    sub_00529a20(const sub_00529a20& other);
};

sub_00529a20::sub_00529a20(const sub_00529a20& other)
    : m_field34(0)
{
    BaseObj::operator=(other);
    m_field0c = other.m_field0c;
    SetResRef(other.m_resRef);
    m_vec = other.m_vec;
    m_bf0 = other.m_bf0;
    m_field2c = other.m_field2c;
    m_bf1 = other.m_bf1;
}
