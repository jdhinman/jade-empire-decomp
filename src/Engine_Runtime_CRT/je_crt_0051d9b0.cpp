// Function: je_crt_0051d9b0
// Address:  0x0051d9b0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:28.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d9b0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall pop-back method (VA 0x0051D9B0, 83 bytes, 0 stack arguments) on an object containing an embedded dynamic pointer array at offset +0x3C (`num` int32_t at +0x3C, `array_size` at +0x40, `element` pointer array at +0x44). If `m_stack.num == 0`, the method immediately returns null (reusing EAX=0 from the count load). Otherwise it computes `idx = m_stack.num - 1` and accesses `m_stack[idx]` via an inlined `operator[]` that asserts `idx >= 0 && idx < num` through `[g_pAssertSystem + 0x8]` at line 0x72B (1835). Inlining `operator[]` rather than writing the bounds check inline in the caller is critical for MSVC register allocation (`ebx` for `this`, `esi` for `&m_stack`, `edi` for `idx`, `ebp` for the popped element, and reloading `[esi]` in `cmp`). After reading the tail element, it calls `DelIndex(idx)` (`je_crt_0057ebe0`), notifies the owner via `OnChanged()` (`je_crt_0051ce40`), and returns the popped pointer in EAX. Edge case: an empty array returns 0 cleanly without invoking `DelIndex` or the post-pop hook.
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

struct PtrArray {
    int32_t num;
    int32_t array_size;
    void **element;

    void *operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return element[index];
    }
    void DelIndex(int32_t index);
};

struct CRuntimeStack {
    uint8_t pad00[0x3c];
    PtrArray m_stack;

    void OnChanged();
    void *sub_0051d9b0();
};

void *CRuntimeStack::sub_0051d9b0() {
    if (m_stack.num == 0) {
        return 0;
    }
    int32_t idx = m_stack.num - 1;
    void *item = m_stack[idx];
    m_stack.DelIndex(idx);
    OnChanged();
    return item;
}
