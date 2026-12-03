// Function: je_render_005d8900
// Address:  0x005d8900 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:20.927Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8900
/*
 * Notes:
 * Purpose: Member function of the D3D9 Aurora renderer (Aurora_Renderer_D3D9.cpp, called by je_render_005d8a00) that destroys all heap-allocated RenderEntry instances in the top-most list of a renderer stack and releases that list's backing array.
 * 
 * Struct offsets & types:
 * - AuroraRendererD3D9+0x38: CExoArrayList<CExoArrayList<RenderEntry*>*> m_entryStacks (+0x38 element, +0x3C num, +0x40 array_size).
 * - CExoArrayList<T> layout (12 bytes): +0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size.
 * 
 * Callees & ABI/codegen rationale:
 * - Standard MSVC 2003 __thiscall member function (this in ECX, 0 stack args, plain ret, callee-saved EBX/ESI/EDI).
 * - Iterates from pList->num down to 1 with while (i > 0) { --i; delete pList->element[i]; }, matching MSVC 2003 /O2 /G7 emission of test edi,edi / jle, indexed [edx+edi*4-0x4], immediate sub edi,0x1 before the NULL check, direct call to the non-virtual destructor RenderEntry::~RenderEntry() (je_render_005d7ec0) followed by operator delete (je_crt_006b2306), and bottom-tested test edi,edi / jg.
 * - Inlining CExoArrayList::SetSize(0) -> Allocate(0) explains the constant-folded branchless min(0, num) sequence (setg cl; sub ecx,1; and ecx,eax), the retained copy loop with 16-byte alignment padding (lea esp,[esp+0x0]) and per-iteration reload of pList->element due to potential pointer aliasing, the NULL-guarded delete[] pOld call (je_crt_006b2306), and the unconditional store pList->num = 0.
 * 
 * Edge cases:
 * - Assumes m_entryStacks.num >= 1 and that the top list pointer is non-NULL; callers must maintain stack invariants before invoking.
 * - Safely skips NULL element slots during deletion, handles empty lists (num <= 0) without dereferencing element, and avoids freeing a NULL backing buffer.
 */

#include "je_common.h"

struct RenderEntry {
    ~RenderEntry();
};

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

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

struct AuroraRendererD3D9 {
    uint8_t pad00[0x38];
    CExoArrayList<CExoArrayList<RenderEntry*>*> m_entryStacks;

    void sub_005d8900();
};

void AuroraRendererD3D9::sub_005d8900() {
    CExoArrayList<RenderEntry*>* pList = m_entryStacks.element[m_entryStacks.num - 1];
    int32_t i = pList->num;
    while (i > 0) {
        --i;
        delete pList->element[i];
    }
    pList->SetSize(0);
}
