// Function: je_crt_004e24f0
// Address:  0x004e24f0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:14.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e24f0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method sub_004e24f0 (VA 0x004E24F0, 85 bytes, ret 0x8) drains an array-backed container of 8-byte elements into a target handler object. It receives `this` in ECX and two 4-byte stack arguments: `target` at `[esp+0x10]` (cached in EBX) and an unused second 32-bit parameter. On `this`, offset +0x04 holds the signed element count (`m_nCount`) and offset +0x0C holds the backing array pointer (`m_pData`, 8-byte stride `[ecx+esi*8]`). If `m_nCount <= 0`, it skips the loop and writes 0 to +0x04. Otherwise, each iteration executes an inlined signed bounds check (`i < 0 || i >= m_nCount`) that logs an assertion at line 0x72B (1835) with expression 0 via `[g_pAssertSystem+0x8]` (`je_res_006531f0`), then passes `&m_pData[i]` to `target->Process` (`je_crt_004e22b0`). Because the call may alias `this`, MSVC reloads `[edi+0x4]` on every check and iteration. Finally, `m_nCount` (+0x04) is cleared to 0 without deallocating `m_pData`.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct Elem8 {
    uint32_t m_a;
    uint32_t m_b;
};

struct Target {
    void Process(Elem8 *elem);
};

struct Container {
    uint32_t m_pad00;
    int32_t m_nCount;
    uint32_t m_pad08;
    Elem8 *m_pData;

    Elem8 &GetAt(int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[idx];
    }

    void sub_004e24f0(Target *target, int32_t unused);
};

void Container::sub_004e24f0(Target *target, int32_t unused) {
    for (int32_t i = 0; i < m_nCount; ++i) {
        target->Process(&GetAt(i));
    }
    m_nCount = 0;
}
