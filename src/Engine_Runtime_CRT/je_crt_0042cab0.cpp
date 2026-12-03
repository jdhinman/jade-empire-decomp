// Function: je_crt_0042cab0
// Address:  0x0042cab0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:09.628Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042cab0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x0042CAB0, 90 bytes, 0 stack args) that appends and initializes a new element in a dynamic array of 60-byte (15-dword) structures. Struct layout: +0x00 int32_t m_nCount (signed element count), +0x04 int32_t m_nAllocated (signed capacity), +0x08 Elem60 *m_pData (contiguous element buffer). First, it checks the invariant m_nCount > m_nAllocated using a signed comparison (jle) and reports an assertion at line 0x77C (1916) via [g_pAssertSystem+0x08]->Report(0x77c, g_szAssertFile, nullptr). Next, if m_nCount == m_nAllocated, it grows capacity via SetSize(m_nAllocated ? m_nAllocated * 2 : 16), starting at 16 entries when empty and doubling thereafter (compiled with add eax,eax). Finally, it computes &m_pData[m_nCount] using (idx << 4) - idx scaled by 4 (60-byte stride), post-increments m_nCount, restores ESI, and tail-jumps directly to Elem60::Init() (je_crt_00426400 handles SetSize; je_res_006531f0 handles assert reporting). Edge cases: if m_nCount exceeds m_nAllocated prior to the call, the equality check will not trigger reallocation, so the assert indicates corrupted bounds.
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

struct Elem60 {
    uint32_t data[15];
    void Init();
};

struct Array60 {
    int32_t m_nCount;
    int32_t m_nAllocated;
    Elem60 *m_pData;

    void SetSize(int32_t nSize);
    void sub_0042cab0();
};

void Array60::sub_0042cab0() {
    if (m_nCount > m_nAllocated) {
        g_pAssertSystem->logger->Report(0x77c, g_szAssertFile, 0);
    }
    if (m_nCount == m_nAllocated) {
        SetSize(m_nAllocated ? m_nAllocated * 2 : 16);
    }
    m_pData[m_nCount++].Init();
}
