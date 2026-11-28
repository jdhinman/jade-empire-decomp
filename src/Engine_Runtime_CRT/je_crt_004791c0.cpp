// Function: je_crt_004791c0
// Address:  0x004791c0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:40:29.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004791c0
/*
 * Notes:
 * Purpose: Performs SetAtGrow-style assignment into an embedded dynamic array of 12-byte elements on a container object (`this->m_arr[idx] = val`).
 * 
 * Struct Offsets: On the outer container (`ECX`), `m_arr` starts at offset `+0x1c`. Inside `ElemArray` (`EDI`), `+0x00` is the current element count (`num`), `+0x04` is capacity/allocation (`alloc`), and `+0x08` is the contiguous `Elem12* data` buffer. The global context pointer holds a debug reporter pointer at offset `+0x08` (`m_pDebug`).
 * 
 * ABI & Codegen Rationale: Uses `__thiscall` with two 4-byte stack parameters (`int32_t idx`, `const Elem12& val`), returning with `ret 0x8`. MSVC 2003 evaluates `idx >= m_arr.num` directly via `[ecx+0x1c]`, then hoists `&this->m_arr` (`lea edi, [ecx+0x1c]`) across the growth call (`je_crt_00478eb0`), the inlined `operator[]` bounds check (`je_res_006531f0` at line `0x72b`), and the `12`-byte indexed assignment (`lea eax, [esi+esi*2]; lea ecx, [ecx+eax*4]; call je_crt_00653700`).
 * 
 * Edge Cases: If `idx < 0`, the initial signed comparison `idx >= num` may be false (when `num >= 0`), so growth is skipped and the inlined `operator[]` catches `idx < 0 || idx >= num` and invokes the debug assertion reporter before indexing into `data[idx]`.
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
