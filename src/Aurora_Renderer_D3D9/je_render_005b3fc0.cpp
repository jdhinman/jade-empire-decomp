// Function: je_render_005b3fc0
// Address:  0x005b3fc0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:18.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3fc0
/*
 * Notes:
 * sub_005b3fc0 (VA 0x005b3fc0, 136 bytes, Aurora_Renderer_D3D9.cpp) is a derived Aurora renderer scene-graph node constructor (called from je_render_005bdf90) that constructs a node of type 0x11 (17). Struct layout: offset +0x00 is int m_nNodeType inside the 0x3c-byte base subobject CAuroraNodeBase (constructed via __thiscall je_render_005a2740(name) and then overwritten to 0x11); +0x3c..+0x5b is a 32-byte fixed string buffer m_szName1[0x20]; +0x5c..+0x5f is an untouched 4-byte field; +0x60..+0x7f is a second 32-byte fixed string buffer m_szName2[0x20]; +0x80, +0x84, and +0x88 are three 32-bit floats initialized to (0.0f, 0.0f, 1.0f) (default axis/scale triple); and +0x8c is a uint8_t flag initialized to 0. ABI and codegen rationale: MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) compiles this non-static constructor as __thiscall (this in ECX, 1 stack arg, ret 0x4, returning this in EAX). Because CAuroraNodeBase has a non-trivial destructor and CopyFixedString (je_render_005d5000) is a potentially throwing __cdecl C++ helper, /EHsc emits a standard fs:0x0 SEH frame starting at state -1, spills this for unwind, and transitions to state 0 after base construction. MSVC schedules m_nNodeType = 0x11 and the +0x80..+0x8c stores into the argument pushes for the two 0x20-byte string copies (ordered +0x60 then +0x3c), reuses xor ebx, ebx across EH state 0 and zeroed fields, and coalesces both __cdecl stack cleanups into add esp, 0x18. Edge cases: if either string copy throws, the SEH handler runs CAuroraNodeBase::~CAuroraNodeBase() on this; modders altering the node structure must preserve the 0x20-byte buffer limits at +0x3c and +0x60 and the base size of 0x3c.
 */

#include "je_common.h"

void __cdecl CopyFixedString(char* dst, const char* src, int maxLen);

struct CAuroraNodeBase {
    int m_nNodeType;
    uint8_t m_pad[0x38];
    CAuroraNodeBase(const char* name);
    ~CAuroraNodeBase();
};

struct sub_005b3fc0 : public CAuroraNodeBase {
    char m_szName1[0x20];
    uint32_t m_nField5C;
    char m_szName2[0x20];
    float m_fField80;
    float m_fField84;
    float m_fField88;
    uint8_t m_bField8C;

    sub_005b3fc0(const char* name);
};

sub_005b3fc0::sub_005b3fc0(const char* name)
    : CAuroraNodeBase(name)
{
    m_nNodeType = 0x11;
    CopyFixedString(m_szName2, "default2", 0x20);
    m_fField80 = 0.0f;
    m_fField84 = 0.0f;
    m_fField88 = 1.0f;
    m_bField8C = 0;
    CopyFixedString(m_szName1, "default1", 0x20);
}
