// Function: je_crt_00479100
// Address:  0x00479100 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:08.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479100
/*
 * Notes:
 * Purpose: Bounds-growing indexed setter on an owner object containing a 12-byte dynamic array (BioWare CExoArrayList/Array layout) at offset +0x4. Struct offsets: COwner+0x0 is a 4-byte field; COwner+0x4 is CIntArray (num at +0x0 / owner+0x4, capacity array_size at +0x4 / owner+0x8, 4-byte element pointer at +0x8 / owner+0xC). Global environment pointer holds a logging/assert object pointer at +0x8. ABI & codegen: Uses __thiscall (this in ECX, 2 stack arguments index and value, callee-cleanup ret 0x8). When index >= m_array.num, SetSize(index + 1) (je_crt_00457e20) is called with ECX=&m_array. Inlining operator[] introduces the post-resize check (index < 0 || index >= num), invoking the 3-arg __thiscall assert logger (je_res_006531f0) with line 0x72b (1835), source string literal, and 0, while MSVC 2003 /O2 tail-duplicates the final element[index] = value write across both paths. Edge cases: Negative indices bypass the initial signed comparison (index >= num) without resizing and trigger the assertion before writing to element[index]; if SetSize fails to grow num to index + 1, the assertion also fires.
 */

#include "je_common.h"

struct CAssertLog {
    void Report(int32_t line, const char* file, int32_t flags);
};

struct CGlobalEnv {
    uint32_t unk0;
    uint32_t unk4;
    CAssertLog* m_pAssertLog;
};

extern CGlobalEnv* g_pGlobalEnv;

struct CIntArray {
    int32_t num;
    int32_t array_size;
    int32_t* element;

    void SetSize(int32_t size);

    int32_t& operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pGlobalEnv->m_pAssertLog->Report(0x72b, "Array.h", 0);
        }
        return element[index];
    }
};

struct COwner {
    uint32_t m_unk0;
    CIntArray m_array;

    void sub_00479100(int32_t index, int32_t value);
};

void COwner::sub_00479100(int32_t index, int32_t value) {
    if (index >= m_array.num) {
        m_array.SetSize(index + 1);
    }
    m_array[index] = value;
}
