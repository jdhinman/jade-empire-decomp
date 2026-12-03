// Function: je_render_0059be30
// Address:  0x0059be30 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:57.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059be30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp C++ __thiscall constructor (VA 0x0059BE30, 542 bytes, 126 instructions, ret 0x8, returning `this` in eax) for a D3D9 material/texture resource object derived from a polymorphic base class (`BaseObj` with an out-of-line `virtual ~BaseObj()`). Struct layout and offsets: +0x00 holds the vtable pointer; +0x04 and +0x08 are zero-initialized 32-bit base fields; +0x0C..+0x28 hold eight floats initialized to 1.0f (+0x0C, +0x10, +0x1C, +0x20, +0x24, +0x28) and -1.0f (+0x14, +0x18); +0x2C..+0x3C are five 32-bit fields where +0x30 stores a freshly allocated 0x30-byte `SubObj` (operator new via je_crt_006b27aa, constructed via je_render_0059af40) and the remaining four are zeroed; +0x40..+0x48 is a 3-float `Color3` member whose default constructor zeros (0,0,0) before the body assigns `Color3(1.0f, 1.0f, 1.0f)`; +0x4C..+0x68 are render state fields (+0x5C/+0x60 = 2, others 0, +0x54 is 1 byte); +0x6C..+0x8B is a 32-byte name buffer populated via `strncpy(m_szName, name, 32)` (je_crt_006b2db0) with explicit null termination `m_szName[31] = '\0'` (+0x8B); +0x8C..+0xA2 are 16-bit state words (+0x8C = 0xF, +0x96/+0x98 = 1, +0x9C/+0x9E = 2, others 0, +0xA2 holds the resource name ID); +0xA4..+0xC4 hold flags and metadata (+0xA5 copied from a global byte default, +0xAC/+0xAD/+0xB1/+0xBA/+0xC0/+0xC1 = 1, +0xB2 = 1 as uint16_t, +0xC4 = -1). ABI/SEH codegen rationale: MSVC 2003 /EHsc allocates a 0x10-byte local frame holding saved `this` at [esp+0x10] for `BaseObj::~BaseObj()` unwinding (EH state 0) and the 12-byte temporary `Color3(1.0f, 1.0f, 1.0f)` at [esp+0x14..0x1C]. `new SubObj()` transitions EH state 0 -> 1 -> 0 to release memory on constructor throw, reusing the dead `name` parameter slot [esp+0x30] for the returned pointer. Deferred stack cleanup merges `strncpy` (0x0C) and `operator new` (0x04) into a single `add esp, 0x10`. Edge cases: If `operator new(0x30)` returns null, `SubObj::SubObj()` is skipped and +0x30 is set to null. Names >= 32 bytes are safely clamped with `m_szName[31] = '\0'`. When `skipInit` (arg2) is false, the constructor resolves the 16-bit name ID via __cdecl je_render_00599500(m_szName) into +0xA2, invokes __thiscall je_render_0059b930() to complete initialization, and increments the global object counter; when `skipInit` is true, all three steps are bypassed and +0xA2 stays 0.
 */

#include "je_common.h"
#include <string.h>

struct SubObj {
    uint8_t pad[0x30];
    SubObj();
};

struct Color3 {
    float r, g, b;
    Color3() : r(0.0f), g(0.0f), b(0.0f) {}
    Color3(float x, float y, float z) : r(x), g(y), b(z) {}
};

struct BaseObj {
    int32_t m_field04;
    int32_t m_field08;
    BaseObj() {}
    virtual ~BaseObj();
};

extern uint8_t g_bDefaultFlagA5;
extern int32_t g_nObjectCount;
extern uint16_t __cdecl LookupNameId(char *name);

struct sub_0059be30 : BaseObj {
    float m_f0c;
    float m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    float m_f20;
    float m_f24;
    float m_f28;
    uint32_t m_u2c;
    SubObj *m_pSub30;
    uint32_t m_u34;
    uint32_t m_u38;
    uint32_t m_u3c;
    Color3 m_v40;
    uint32_t m_u4c;
    uint32_t m_u50;
    uint8_t m_b54;
    uint8_t m_pad55[3];
    uint32_t m_u58;
    int32_t m_n5c;
    int32_t m_n60;
    int32_t m_n64;
    int32_t m_n68;
    char m_szName[32];
    uint16_t m_w8c;
    uint16_t m_w8e;
    uint16_t m_w90;
    uint16_t m_w92;
    uint16_t m_w94;
    uint16_t m_w96;
    uint16_t m_w98;
    uint16_t m_w9a;
    uint16_t m_w9c;
    uint16_t m_w9e;
    uint16_t m_wa0;
    uint16_t m_wa2;
    uint8_t m_ba4;
    uint8_t m_ba5;
    uint8_t m_padA6[2];
    uint32_t m_ua8;
    uint8_t m_bac;
    uint8_t m_bad;
    uint8_t m_bae;
    uint8_t m_baf;
    uint8_t m_bb0;
    uint8_t m_bb1;
    uint16_t m_wb2;
    uint8_t m_bb4;
    uint8_t m_bb5;
    uint8_t m_bb6;
    uint8_t m_bb7;
    uint8_t m_bb8;
    uint8_t m_bb9;
    uint8_t m_bba;
    uint8_t m_bbb;
    uint32_t m_ubc;
    uint8_t m_bc0;
    uint8_t m_bc1;
    uint8_t m_padC2[2];
    int32_t m_nc4;

    sub_0059be30(const char *name, bool skipInit);
    void InitResource();
};

sub_0059be30::sub_0059be30(const char *name, bool skipInit) : BaseObj(), m_v40() {
    m_field04 = 0;
    m_field08 = 0;
    strncpy(m_szName, name, 32);
    m_f1c = 1.0f;
    m_f0c = 1.0f;
    m_f10 = 1.0f;
    m_f20 = 1.0f;
    m_f24 = 1.0f;
    m_f28 = 1.0f;
    m_szName[31] = '\0';
    m_n5c = 2;
    m_n60 = 2;
    m_f14 = -1.0f;
    m_f18 = -1.0f;
    m_w9c = 2;
    m_w9e = 2;
    m_w8c = 0xf;
    m_w8e = 0;
    m_w90 = 0;
    m_w92 = 0;
    m_n64 = 0;
    m_u4c = 0;
    m_w94 = 0;
    m_w96 = 1;
    m_w98 = 1;
    m_w9a = 0;
    m_wa0 = 0;
    m_b54 = 0;
    m_u50 = 0;
    m_u58 = 0;
    m_n68 = 0;
    m_ba5 = g_bDefaultFlagA5;
    m_baf = 0;
    m_ba4 = 0;
    m_bb0 = 0;
    m_bac = 1;
    m_bad = 1;
    m_bae = 0;
    m_bb1 = 1;
    m_wb2 = 1;
    m_bb4 = 0;
    m_bb5 = 0;
    m_bb7 = 0;
    m_bb6 = 0;
    m_bb8 = 0;
    m_bb9 = 0;
    m_ua8 = 0;
    m_bbb = 0;
    m_ubc = 0;
    m_bc0 = 1;
    m_bc1 = 1;
    m_v40 = Color3(1.0f, 1.0f, 1.0f);
    m_pSub30 = new SubObj();
    m_u38 = 0;
    m_u2c = 0;
    m_u34 = 0;
    m_u3c = 0;
    m_wa2 = 0;
    m_nc4 = -1;
    m_bba = 1;
    if (!skipInit) {
        m_wa2 = LookupNameId(m_szName);
        InitResource();
        g_nObjectCount++;
    }
}
