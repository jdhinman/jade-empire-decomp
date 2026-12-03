// Function: je_crt_0051cc10
// Address:  0x0051cc10 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:54.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cc10
/*
 * Notes:
 * Purpose: Linearly searches an embedded array list on TargetClass for a 32-bit element value (e.g., an ID or handle) and returns its zero-based index, or -1 if not found. Struct layout and offsets: TargetClass embeds a 12-byte CExoArrayList<uint32_t> at offset 0x3c, with m_list.num (int32_t element count) at +0x3c, m_list.array_size (allocated capacity) at +0x40, and m_list.element (uint32_t* buffer) at +0x44. The global assertion/logging singleton g_pGlobalState holds an AssertLogger* at offset +0x08 whose __thiscall Report(int line, const char* file, int flags) helper (je_res_006531f0) is invoked with line 0x72b (1835) on out-of-range indexing. ABI and codegen rationale: TargetClass::sub_0051cc10 uses implicit __thiscall (this in ECX, 1 stack arg cleaned via ret 0x4). Caching m_list.num in a local variable count before the loop lets MSVC 2003 keep the loop bound in EBX across the non-pure Report call inside the inlined operator[], while operator[] re-reads [edi+0x3c] for the signed bounds check (i < 0 || i >= num) and defers loading the needle argument into EBP until count > 0. Edge cases: Empty or negative counts (count <= 0) skip the loop immediately and return -1 via 'or eax, -1'; out-of-bounds access logs via Report and still indexes element[i] afterwards.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int line, const char* file, int flags);
};

struct GlobalState {
    uint8_t pad_00[0x8];
    AssertLogger* m_pLogger;
};

extern GlobalState* g_pGlobalState;

template <class T>
struct CExoArrayList {
    int32_t num;
    int32_t array_size;
    T* element;

    T& operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pGlobalState->m_pLogger->Report(0x72b, "ExoArrayList", 0);
        }
        return element[index];
    }
};

class TargetClass {
public:
    uint8_t pad_00[0x3c];
    CExoArrayList<uint32_t> m_list;

    int32_t sub_0051cc10(uint32_t value);
};

int32_t TargetClass::sub_0051cc10(uint32_t value) {
    int32_t count = m_list.num;
    for (int32_t i = 0; i < count; ++i) {
        if (m_list[i] == value) {
            return i;
        }
    }
    return -1;
}
