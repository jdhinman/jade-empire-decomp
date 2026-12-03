// Function: je_crt_004791c0
// Address:  0x004791c0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:29.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004791c0
/*
 * Notes:
 * Purpose: OuterObj::sub_004791c0 implements a SetAtGrow-style indexed element assignment into an embedded dynamic array at offset 0x1c of the owning object.
 * Struct Offsets: OuterObj+0x1c holds Array12 (m_nCount at +0x00 / OuterObj+0x1c, m_nCapacity at +0x04 / OuterObj+0x20, m_pData at +0x08 / OuterObj+0x24). Each array element (Elem12) is 12 bytes (indexed via esi*3*4 = esi*12). GlobalCtx+0x08 holds AssertMgr*.
 * ABI & Codegen Rationale: Uses __thiscall (ecx = OuterObj*, 2 stack arguments: int32_t idx and const Elem12& val, callee cleanup ret 0x8). Comparing idx against m_arr.m_nCount before caching &m_arr in edi matches the delayed push edi and lea edi, [ecx+0x1c]. Calling Array12::Resize(idx + 1) (je_crt_00478eb0) when idx >= m_nCount, followed by an inlined Array12::operator[] bounds check (idx < 0 || idx >= m_nCount) invoking AssertMgr::Log(0x72b, ..., 0) (je_res_006531f0) and Elem12::operator=(val) (je_crt_00653700), reproduces the exact 29-instruction sequence.
 * Edge Cases: Negative idx skips Resize (since signed idx < m_nCount when m_nCount >= 0) and triggers the bounds-check assertion at line 1835 (0x72b) before attempting element assignment; if Resize fails to grow m_nCount past idx, the assertion also fires.
 */

#include "je_common.h"

struct DebugAssert {
    void Report(int32_t line, const char* file, int32_t flags);
};

struct GlobalContext {
    uint32_t pad[2];
    DebugAssert* m_pDebug;
};

extern GlobalContext* g_pContext;

struct Elem12 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem12& operator=(const Elem12& other);
};

struct ElemArray {
    int32_t num;
    int32_t alloc;
    Elem12* data;

    void SetSize(int32_t size);
    Elem12& operator[](int32_t idx) {
        if (idx < 0 || idx >= num) {
            g_pContext->m_pDebug->Report(0x72b, "carray.h", 0);
        }
        return data[idx];
    }
};

struct Container {
    uint32_t pad[7];
    ElemArray m_arr;

    void sub_004791c0(int32_t idx, const Elem12& val);
};

void Container::sub_004791c0(int32_t idx, const Elem12& val) {
    if (idx >= m_arr.num) {
        m_arr.SetSize(idx + 1);
    }
    m_arr[idx] = val;
}
