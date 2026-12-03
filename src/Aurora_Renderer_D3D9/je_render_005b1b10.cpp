// Function: je_render_005b1b10
// Address:  0x005b1b10 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:54.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1b10
/*
 * Notes:
 * Purpose: Destructor for a CExoArrayList-derived pointer list in Aurora_Renderer_D3D9.cpp (invoked by je_render_005b5840). Before releasing its backing array, it iterates backward through all active entries to clear each entry's back-pointer at offset +0x00, then resets the array size and capacity to zero.
 * 
 * Struct layout:
 * - Container (this in ECX, derives from CExoArrayList<RendererListEntry*>):
 *   +0x00: RendererListEntry** element (heap buffer freed via operator delete[] / je_crt_006b2306)
 *   +0x04: int32_t num (active element count)
 *   +0x08: int32_t array_size (allocated capacity)
 * - RendererListEntry (*element[i]):
 *   +0x00: void* m_owner (owner/container back-pointer cleared to NULL during teardown)
 * 
 * ABI and codegen rationale:
 * - Standard MSVC 2003 __thiscall destructor (this in ECX, 0 stack args, plain ret).
 * - Under /EHsc, MSVC emits an SEH frame (fs:0x0), saves this at [esp+0x4] for base-class unwind, sets EH state 0 across the derived body, and resets EH state to -1 while inlining ~CExoArrayList().
 * - Invoking an inline __thiscall method (element[i]->SetOwner(0)) gives MSVC an ECX register hint for the element pointer, matching mov ecx, [ecx+eax*4+4]; mov [ecx], 0 exactly.
 * - Inlining SetSize(0) -> Allocate(0) folds nSize=0 into the branchless (0 < num ? 0 : num) sequence (test/setg/sub/and), retains the guarded copy loop with reload of [esi] due to pointer aliasing, frees pOld via je_crt_006b2306, zeroes num, and then executes the inlined base destructor.
 * 
 * Edge cases:
 * - When num <= 0, the reverse loop exits immediately via js, while any reserved buffer in element is still safely freed by Allocate(0).
 * - Each element[i] for 0 <= i < num is dereferenced unconditionally without a null check.
 * - Allocate(0) nulls element before freeing pOld, ensuring the subsequent inlined ~CExoArrayList() check skips a redundant free.
 */

#include "je_common.h"

struct RendererListEntry {
    void* m_owner;

    void SetOwner(void* pOwner) {
        m_owner = pOwner;
    }
};

template <typename T>
class CExoArrayList {
public:
    T* element;
    int32_t num;
    int32_t array_size;

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int32_t nSize) {
        T* pOld = element;
        array_size = nSize;
        if (nSize > 0) {
            element = new T[nSize];
        } else {
            element = 0;
        }
        int32_t nCopy = (nSize < num) ? nSize : num;
        for (int32_t i = 0; i < nCopy; ++i) {
            element[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        num = nSize;
    }
};

class sub_005b1b10 : public CExoArrayList<RendererListEntry*> {
public:
    ~sub_005b1b10();
};

sub_005b1b10::~sub_005b1b10() {
    for (int32_t i = num - 1; i >= 0; --i) {
        element[i]->SetOwner(0);
    }
    SetSize(0);
}
