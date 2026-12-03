// Function: je_crt_00551170
// Address:  0x00551170 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:31.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551170
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method sub_00551170 (VA 0x00551170, 92 bytes, 0 stack arguments, this in ECX). Purpose: conditionally initializes or delegates state setup based on a global flag (g_nInitFlag). Struct offsets: this+0x60 holds a pointer to an owner/subsystem object whose embedded 0x58-offset subobject exposes je_crt_00526b70(const ResRef16&, int32_t); this+0xD8 holds a pointer to an object with a flags dword at +0x38; this+0x114 is a flags dword on the target object; and this+0x2CC is a float field assigned 4.0f (0x40800000). ABI and codegen rationale: testing g_nInitFlag == 0 with an early return lets MSVC 7.1 keep ECX intact into call sub_00550f30 without an extra mov ecx, esi and emit a 16-byte local stack frame (sub esp, 0x10) for the ResRef16 argument constructed via je_res_00656c00(g_szResName). Representing the 16-byte resource reference as uint32_t m_data[4] rather than a raw char[16] buffer suppresses /GS stack-cookie instrumentation (_$ArrayPad), matching the target prologue and epilogue exactly. Edge cases: when g_nInitFlag is zero, sub_00550f30 is called immediately and no member pointers (+0x60, +0xD8) or fields (+0x114, +0x2CC) are accessed; when non-zero, m_pField60 and m_pFieldD8 are assumed non-null and bit 1 (~2u / 0xFFFFFFFD) is cleared on both flag dwords.
 */

#include "je_common.h"

extern uint32_t g_nInitFlag;
extern const char g_szResName[];

struct ResRef16 {
    uint32_t m_data[4];
    ResRef16(const char* name);
};

struct SubObj58 {
    void SetResource(const ResRef16& res, int32_t param);
};

struct Field60Obj {
    uint8_t pad00[0x58];
    SubObj58 m_sub58;
};

struct FieldD8Obj {
    uint8_t pad00[0x38];
    uint32_t m_nFlags;
};

struct TargetClass {
    uint8_t pad00[0x60];
    Field60Obj* m_pField60;
    uint8_t pad64[0x74];
    FieldD8Obj* m_pFieldD8;
    uint8_t padDC[0x38];
    uint32_t m_nFlags114;
    uint8_t pad118[0x1B4];
    float m_fField2CC;

    void sub_00550f30();
    void sub_00551170();
};

void TargetClass::sub_00551170() {
    if (g_nInitFlag == 0) {
        sub_00550f30();
        return;
    }
    ResRef16 res(g_szResName);
    m_pField60->m_sub58.SetResource(res, 0);
    m_pFieldD8->m_nFlags &= ~2u;
    m_nFlags114 &= ~2u;
    m_fField2CC = 4.0f;
}
