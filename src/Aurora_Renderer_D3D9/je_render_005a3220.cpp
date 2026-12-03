// Function: je_render_005a3220
// Address:  0x005a3220 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:34.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3220
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall constructor (VA 0x005A3220, 79 bytes, ret 0x4) for a 0x44-byte (68-byte) polymorphic renderer object that returns `this` in EAX. Layout: +0x00 vtable pointer; +0x04 argument-initialized uint32_t (`[esp+0x8]`, loaded via ESI); +0x08..+0x10 three zero-initialized floats (`SubVec3` default ctor); +0x14..+0x20 four floats initialized to (1.0f, 0.0f, 0.0f, 0.0f) in reverse store order (`SubQuat` default ctor); +0x24 float 1.0f (`0x3f800000` shared via EDX); +0x28 uint8_t/bool cleared to 0 (with 3 bytes trailing padding to +0x2C); +0x2C..+0x30 two zeroed dwords (`SubPair` default ctor, stored +0x30 then +0x2C); +0x34..+0x40 four zeroed dwords. ABI & codegen rationale: C++ constructs the three member sub-objects before entering the body, keeping ECX=0 and EDX=0x3f800000 live across the sub-object phase and forcing MSVC 2003 to push/use ESI for the stack parameter `[esp+0x8]` at the start of the body, followed by a global active-instance counter increment (`add ds:<addr>, 1`). Edge cases: no null-pointer or argument validation is performed; callers must allocate at least 0x44 bytes, and the class has no EH unwind because sub-object ctors are trivial/non-throwing.
 */

#include "je_common.h"

extern int32_t g_nCount;

struct SubVec3 {
    float x, y, z;
    SubVec3() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct SubQuat {
    float w, x, y, z;
    SubQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

struct SubPair {
    uint32_t a, b;
    SubPair() { b = 0; a = 0; }
};

class RendererObj {
public:
    virtual void Destroy();
    uint32_t m_nArg;
    SubVec3 m_v08;
    SubQuat m_q14;
    float m_f24;
    uint8_t m_b28;
    SubPair m_p2c;
    uint32_t m_f34;
    uint32_t m_f38;
    uint32_t m_f3c;
    uint32_t m_f40;

    RendererObj(uint32_t arg);
};

RendererObj::RendererObj(uint32_t arg) {
    m_nArg = arg;
    m_f24 = 1.0f;
    m_b28 = 0;
    m_f34 = 0;
    m_f38 = 0;
    m_f3c = 0;
    m_f40 = 0;
    ++g_nCount;
}
