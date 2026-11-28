// Function: je_crt_00457dc0
// Address:  0x00457dc0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:43:55.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457dc0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x00457DC0, 83 bytes, this in ECX, plain ret) that frees every element pointer in a dynamic pointer array container and resets its element count to zero without deallocating the backing buffer. Struct layout: offset +0x10 holds signed int32_t m_nCount, and offset +0x18 holds void** m_pData. Codegen rationale: caching m_nCount into a local int32_t count before the loop keeps the loop bound in EBX across the __cdecl free helper call (je_crt_006b2306), while inlining GetAt(i) emits the signed bounds check (i < 0 || i >= m_nCount) inside the loop body aligned with mov edi, edi; out-of-bounds indices invoke AssertLogger::Report(0x72b, g_szAssertFile, 0) via [g_pAssertSystem+0x8] (je_res_006531f0). Edge cases: if m_nCount <= 0, the loop is skipped and m_nCount is written as 0; individual element pointers are passed directly to je_crt_006b2306 without null-checking or zeroing slots.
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
extern "C" void __cdecl je_crt_006b2306(void *ptr);

struct PtrArray {
    uint32_t pad00[4];
    int32_t m_nCount;
    uint32_t pad14;
    void **m_pData;

    void *GetAt(int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[idx];
    }

    void sub_00457dc0();
};

void PtrArray::sub_00457dc0() {
    int32_t count = m_nCount;
    for (int32_t i = 0; i < count; ++i) {
        je_crt_006b2306(GetAt(i));
    }
    m_nCount = 0;
}
