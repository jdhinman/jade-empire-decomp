// Function: je_crt_004e5700
// Address:  0x004e5700 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:58.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5700
/*
 * Notes:
 * Engine runtime dynamic array resize method (SetSize) at VA 0x004e5700 (Engine_Runtime_CRT.cpp, 129 bytes). Purpose: Resizes a BioWare dynamic array container (similar to CExoArrayList<T>) whose element type T has a virtual destructor. If nSize < 0, it triggers an assertion/diagnostic callback via g_pDebugSystem->m_pAssert->AssertFailed(0x75f, file, 0) (je_res_006531f0). If nSize == 0 and m_pData is non-null, it frees the array with delete[] m_pData and zeroes m_pData and m_nArraySize. Otherwise (nSize != 0), it delegates storage allocation to DynamicArray::Allocate(nSize) (je_crt_004e5460). Finally, it updates m_nNum = nSize. Calling convention: 32-bit x86 __thiscall (this in ECX, 1 stack argument nSize, callee cleans 4 bytes via ret 0x4). Struct layout (DynamicArray): offset 0x00 int32_t m_nNum (logical element count), offset 0x04 int32_t m_nArraySize (allocated capacity), offset 0x08 ArrayElement* m_pData (heap array pointer). MSVC .NET 2003 codegen idiom: delete[] on a class with a virtual destructor checks the prepended element-count cookie at [ptr - 4]; if non-zero it invokes the virtual vector deleting destructor vtable[0](ptr, 3), otherwise it calls operator delete(ptr - 4) (je_crt_006b2306), and the compiler tail-duplicates the trailing m_nNum = nSize and epilogue into both branches.
 */

#include "je_common.h"

struct DebugAssertHandler {
    void AssertFailed(int32_t line, const char* file, int32_t flag);
};

struct DebugSystem {
    uint8_t pad00[0x08];
    DebugAssertHandler* m_pAssert;
};

extern DebugSystem* g_pDebugSystem;

struct ArrayElement {
    virtual ~ArrayElement();
};

struct DynamicArray {
    int32_t m_nNum;
    int32_t m_nArraySize;
    ArrayElement* m_pData;

    void Allocate(int32_t nSize);
    void sub_004e5700(int32_t nSize);
};

void DynamicArray::sub_004e5700(int32_t nSize) {
    if (nSize < 0) {
        g_pDebugSystem->m_pAssert->AssertFailed(0x75f, "array.cpp", 0);
    }
    if (nSize == 0) {
        if (m_pData != 0) {
            delete[] m_pData;
            m_pData = 0;
            m_nArraySize = 0;
        }
    } else {
        Allocate(nSize);
    }
    m_nNum = nSize;
}
