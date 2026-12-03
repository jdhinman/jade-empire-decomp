// Function: je_crt_0055ab50
// Address:  0x0055ab50 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:38:06.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ab50
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall dynamic array grow-and-reserve helper (VA 0x0055AB50, 80 bytes, plain ret) on a CExoArray-style container (this in ECX). Reads signed element count m_nNum at +0x00 and signed capacity m_nAllocatedSize at +0x04. If m_nNum > m_nAllocatedSize, it reports an assertion at source line 0x798 (1944) via the global assertion logger ([g_pAssertSystem+0x8]->Report(0x798, g_szAssertFile, 0)). When m_nNum == m_nAllocatedSize, it invokes the reallocation method (je_crt_0040a9c0, __thiscall taking one int32_t capacity argument) with (m_nAllocatedSize > 0) ? (m_nAllocatedSize * 2) : 0x10, doubling positive capacity or initializing zero/negative capacity to 16 slots. Finally, it increments m_nNum at +0x00 by 1. Writing the capacity choice as a ternary argument causes MSVC to emit add eax, eax vs mov eax, 0x10 and duplicate the push eax / call / increment / pop esi / ret tail, matching all 30 target instructions.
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

struct CExoArray {
    int32_t m_nNum;
    int32_t m_nAllocatedSize;

    void Allocate(int32_t nSize);
    void sub_0055ab50();
};

void CExoArray::sub_0055ab50() {
    if (m_nNum > m_nAllocatedSize) {
        g_pAssertSystem->logger->Report(0x798, g_szAssertFile, 0);
    }
    if (m_nNum == m_nAllocatedSize) {
        Allocate(m_nAllocatedSize > 0 ? m_nAllocatedSize * 2 : 0x10);
    }
    m_nNum++;
}
