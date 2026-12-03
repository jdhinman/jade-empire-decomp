// Function: je_render_0061d5d0
// Address:  0x0061d5d0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:35.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d5d0
/*
 * Notes:
 * Purpose: je_render_0061d5d0 (sub_0061d5d0 in Aurora_Renderer_D3D9.cpp, 135 bytes) is BioWare's CExoArrayList<Vector3>::Allocate(int32_t newSize) method (or an identical 12-byte POD element specialization) used inside the D3D9 Aurora renderer to resize dynamic vertex/vector arrays.
 * 
 * Struct Layout (CExoArrayListVector3):
 * - +0x00 (Vector3* element): pointer to heap-allocated array of 12-byte elements (sizeof(Vector3) == 0xC).
 * - +0x04 (int32_t num): current logical element count.
 * - +0x08 (int32_t array_size): currently allocated element capacity.
 * 
 * ABI & Codegen Rationale: Compiled as an MSVC .NET 2003 __thiscall member function (ecx = this, 1 stack argument newSize at [esp+0x14] after preserving ebx/ebp/esi/edi, callee cleanup ret 0x4). Under /O2, new Vector3[newSize] strength-reduces newSize * 12 into lea eax,[edi+edi*2]; add eax,eax; add eax,eax before calling operator new[]. Checking if (element) on the fallthrough path with the rollback/return in the else branch reproduces the exact je L26 layout after test eax,eax; mov [esi],eax. Struct assignment element[i] = oldElement[i] emits a 3-DWORD copy loop with 0xC byte stride and reloads this->element each iteration due to aliasing; if (oldElement) delete[] oldElement; emits the explicit null check before calling je_crt_006b423a (operator delete[]).
 * 
 * Edge Cases:
 * - newSize == 0: clears array_size and element to 0, skips allocation and copy (when num >= 0), and frees oldElement if non-null; num itself is not updated here.
 * - Allocation failure (new[] returns NULL): restores element = oldElement and returns immediately without modifying array_size or freeing oldElement.
 * - Shrinking (newSize < num): clamps copyCount to min(newSize, num) using signed comparison (jl) so elements are not copied past the new allocation; copyCount <= 0 bypasses the copy loop.
 */

#include "je_common.h"

struct CExoArrayListVector3 {
    Vector3* element;
    int32_t num;
    int32_t array_size;

    void sub_0061d5d0(int32_t newSize);
};

void CExoArrayListVector3::sub_0061d5d0(int32_t newSize) {
    Vector3* oldElement = element;
    int32_t copyCount = (newSize < num) ? newSize : num;
    if (newSize != 0) {
        element = new Vector3[newSize];
        if (element) {
            array_size = newSize;
        } else {
            element = oldElement;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }
    for (int32_t i = 0; i < copyCount; i++) {
        element[i] = oldElement[i];
    }
    if (oldElement) {
        delete[] oldElement;
    }
}
