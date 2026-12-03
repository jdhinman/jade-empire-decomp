// Function: je_render_005a2350
// Address:  0x005a2350 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:36:28.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2350
/*
 * Notes:
 * Purpose: Reallocates the backing buffer of a BioWare Aurora CExoArrayList<Vector3> (12-byte element dynamic array) used in Aurora_Renderer_D3D9.cpp, corresponding to CExoArrayList<Vector3>::Allocate(int32_t newSize). Struct layout (this in ecx): +0x00 Vector3* element (heap buffer pointer), +0x04 int32_t num (current logical element count, read but not mutated here), +0x08 int32_t array_size (allocated capacity in elements). ABI & Codegen: __thiscall method with one 4-byte stack argument (newSize at [esp+0x14] after pushing ebx/ebp/esi/edi) and callee stack cleanup (ret 0x4). Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), new Vector3[newSize] scales newSize by 12 via lea [edi+edi*2] and two add eax,eax instructions before calling operator new[] (je_crt_006b27aa). Placing array_size = newSize in the if (element) branch and the rollback/return in the else branch reproduces the exact je fallthrough layout. The copy loop reloads [esi] each iteration due to potential aliasing and copies each 12-byte Vector3 as three DWORD moves. Edge cases: (1) newSize == 0 sets array_size and element to 0 and frees the old buffer if non-null via operator delete[] (je_crt_006b2306); (2) allocation failure restores element = oldElement and returns without modifying array_size or freeing oldElement; (3) shrinking (newSize < num) clamps copyCount to newSize so the copy does not overrun the new buffer, leaving num unchanged for the caller.
 */

#include "je_common.h"

struct CExoArrayListVector3 {
    Vector3* element;
    int32_t num;
    int32_t array_size;

    void sub_005a2350(int32_t newSize);
};

void CExoArrayListVector3::sub_005a2350(int32_t newSize) {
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
