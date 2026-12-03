// Function: je_render_005b1e30
// Address:  0x005b1e30 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:33.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1e30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall derived-class constructor (VA 0x005B1E30, 88 bytes, ret 0x4, caller je_render_005b2820) for a 0x48-byte D3D9 renderer object (`Derived` inheriting from `Base`). The inlined `Base(void* p)` constructor first installs the base vftable at +0x00, runs embedded member constructors `m_mid08` (+0x08..+0x20: zeroes +0x08/+0x0C/+0x10 and +0x20/+0x1C/+0x18, then sets +0x14 to 1.0f = 0x3F800000) and `m_pair2C` (+0x2C..+0x30: zeroes +0x30 then +0x2C), then stores parameter `p` (`[esp+0x8]`) at +0x04, sets float +0x24 to 1.0f, clears byte flag +0x28, zeroes four 32-bit fields +0x34..+0x40, and increments global counter `g_nCount` (`add ds:<addr>, 1`). Finally `Derived` installs its vftable at +0x00 and zeroes `m_n44` (+0x44), returning `this` in `EAX`. ABI/codegen rationale: splitting `m_mid08` and `m_pair2C` into member sub-objects before `Base`'s body keeps `0x3F800000` live in `EDX` across `m_p04 = p`, forcing MSVC to defer `push esi; mov esi, [esp+0x8]` to instruction 14. Edge cases: no null check on `this` or `p`, and `g_nCount` is not thread-safe.
 */

#include "je_common.h"

extern int32_t g_nCount;

struct SubMid {
    float x0, y0, z0;
    float w0;
    float x1, y1, z1;
    SubMid() {
        x0 = 0.0f; y0 = 0.0f; z0 = 0.0f;
        z1 = 0.0f; y1 = 0.0f; x1 = 0.0f;
        w0 = 1.0f;
    }
};

struct SubPair {
    uint32_t a, b;
    SubPair() { b = 0; a = 0; }
};

class Base {
public:
    virtual void vfn0();
    void* m_p04;
    SubMid m_mid08;
    float m_f24;
    uint8_t m_b28;
    SubPair m_pair2C;
    uint32_t m_n34, m_n38, m_n3C, m_n40;

    Base(void* p) {
        m_p04 = p;
        m_f24 = 1.0f;
        m_b28 = 0;
        m_n34 = 0;
        m_n38 = 0;
        m_n3C = 0;
        m_n40 = 0;
        g_nCount++;
    }
};

class Derived : public Base {
public:
    uint32_t m_n44;
    virtual void vfn0();
    Derived(void* p);
};

Derived::Derived(void* p) : Base(p) { m_n44 = 0; }
