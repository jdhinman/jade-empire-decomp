// Function: je_crt_0066bfd0
// Address:  0x0066bfd0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:28.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066bfd0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall dynamic array append method (VA 0x0066BFD0, 85 bytes, ret 0x4), matching CExoArrayList<uint32_t>::Add(const uint32_t&). Struct layout: +0x00 int32_t m_nNum (element count), +0x04 int32_t m_nArraySize (capacity), +0x08 uint32_t* m_pElement (4-byte element buffer). ABI & codegen: ECX holds this (preserved in ESI); the single 4-byte stack argument at [esp+0x8] is a const reference dereferenced before writing [eax+edx*4]. Ternary Allocate(m_nArraySize ? (m_nArraySize * 2) : 0x10) reproduces the exact branching (add eax, eax vs mov eax, 0x10), and separate m_nNum++ emits trailing add DWORD PTR [esi], 0x1. Edge cases: if m_nNum > m_nArraySize, reports assertion line 0x77c (1916) with null expr via [g_pAssertSystem+0x8]; if m_nNum == m_nArraySize, allocates 16 slots when empty or doubles capacity via je_crt_0066a8b0 before appending.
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

struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nArraySize;
    uint32_t *m_pElement;

    void Allocate(int32_t size);
    void sub_0066bfd0(const uint32_t &item);
};

void CExoArrayList::sub_0066bfd0(const uint32_t &item) {
    if (m_nNum > m_nArraySize) {
        g_pAssertSystem->logger->Report(0x77c, g_szAssertFile, 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize ? (m_nArraySize * 2) : 0x10);
    }
    m_pElement[m_nNum] = item;
    m_nNum++;
}
