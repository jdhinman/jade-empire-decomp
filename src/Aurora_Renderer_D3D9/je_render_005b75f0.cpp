// Function: je_render_005b75f0
// Address:  0x005b75f0 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:37.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b75f0
/*
 * Notes:
 * Purpose: CExoArrayList<T>::Allocate(int32_t nSize) template instantiation in Aurora_Renderer_D3D9.cpp that resizes the backing heap buffer for a 56-byte (0x38, 14-dword) POD element type used by the D3D9 renderer. Struct layout: CExoArrayList has three 4-byte fields: +0x00 element (T* heap array pointer), +0x04 num (int32_t active element count, preserved unchanged by Allocate), and +0x08 array_size (int32_t allocated element capacity). ABI and codegen rationale: Compiled as a __thiscall member function (this in ecx, nSize at [esp+0x10] after saving ebx/ebp/esi, callee cleanup ret 0x4). MSVC .NET 2003 lowers nSize * 56 to shift-subtract-double arithmetic (esi*7*8) and invokes operator new[] (je_crt_006b27aa) and operator delete[] (je_crt_006b2306). Each element copy in the loop emits mov ecx, 0xe; rep movsd while reloading [ebx] each iteration due to potential aliasing. Structuring the allocation check as if (element != 0) { array_size = nSize; } else { element = pOld; return; } matches the exact je branch polarity and fall-through layout. Edge cases: nSize == 0 clears array_size and element to 0, skips the copy loop because nCopyCount = min(0, num) <= 0, and frees the previous buffer if non-null; allocation failure restores element to pOld without modifying array_size or num and returns immediately without freeing pOld; negative nSize skips copying (jle) after attempting allocation.
 */

#include "je_common.h"

struct D3D9ArrayElement56 {
    uint32_t data[14];
};

class CExoArrayList_D3D9_56 {
public:
    D3D9ArrayElement56* element;
    int32_t num;
    int32_t array_size;

    void sub_005b75f0(int32_t nSize);
};

void CExoArrayList_D3D9_56::sub_005b75f0(int32_t nSize) {
    D3D9ArrayElement56* pOld = element;
    int32_t nCopyCount = (nSize < num) ? nSize : num;
    if (nSize != 0) {
        element = new D3D9ArrayElement56[nSize];
        if (element != 0) {
            array_size = nSize;
        } else {
            element = pOld;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }
    for (int32_t i = 0; i < nCopyCount; ++i) {
        element[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}
