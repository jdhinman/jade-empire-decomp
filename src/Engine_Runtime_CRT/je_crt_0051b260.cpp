// Function: je_crt_0051b260
// Address:  0x0051b260 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:39.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b260
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall pointer-array iteration method (VA 0x0051B260, 79 bytes, ret 0x4) taking a single __cdecl callback `void (*callback)(void *)`. Struct layout: `m_nCount` (int32_t) at +0x0C and `m_pData` (void**) at +0x14. Codegen caches `m_nCount` in a local `count` (EBX) before testing `count <= 0`; when empty or negative it skips pushing EBP and returns immediately. Inside the loop, an inlined `GetAt(i)` checks `i < 0 || i >= m_nCount`, calling `[g_pAssertSystem+0x8]->Report(0x72b, g_szAssertFile, 0)` (line 1835, null expr) on bounds failure before loading `m_pData[i]` and calling `callback` via EBP with `add esp, 0x4` cleanup. Note that `count` is cached before the loop so callbacks mutating `m_nCount` will still run `count` iterations and trigger the bounds assertion if `m_nCount` shrinks.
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

struct PointerArray {
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    int32_t m_nCount;
    uint32_t pad10;
    void **m_pData;

    void *GetAt(int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[index];
    }

    void sub_0051b260(void (__cdecl *callback)(void *));
};

void PointerArray::sub_0051b260(void (__cdecl *callback)(void *)) {
    int32_t count = m_nCount;
    for (int32_t i = 0; i < count; ++i) {
        callback(GetAt(i));
    }
}
