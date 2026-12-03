// Function: je_render_005ade30
// Address:  0x005ade30 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:33.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ade30
/*
 * Notes:
 * Purpose: AuroraRendererD3D9::sub_005ade30 collects render nodes reachable from the renderer's root node into a temporary stack-allocated CExoArrayList<AuroraRenderNode*> via the helper je_render_005ad430, then iterates over all collected nodes and assigns the supplied 32-bit value to each node's field at offset 0x78 before releasing the temporary array buffer.
 * 
 * Struct offsets: On AuroraRendererD3D9 (this in ecx), offset +0x6c holds AuroraRenderNode* m_pRootNode (4 bytes). On AuroraRenderNode, offset +0x78 holds a 32-bit integer/state field (m_nValue, 4 bytes). The local 12-byte CExoArrayList<AuroraRenderNode*> sits at [esp+0x4..0xf] with layout: +0x0 element (T*), +0x4 num (int32_t), +0x8 array_size (int32_t).
 * 
 * ABI and codegen rationale: This is a __thiscall member function taking one 4-byte stack argument (ret 0x4). Under MSVC .NET 2003 (/O2 /EHsc), the inlined CExoArrayList constructor zeroes num (+0x4), array_size (+0x8), and element (+0x0) in that exact order, then advances the fs:0x0 SEH unwind state to 0 before calling the C++-linkage __cdecl helper je_render_005ad430. Because &nodes escapes and the loop writes through an arbitrary node pointer, the compiler hoists the value argument into ecx while reloading nodes.element and nodes.num on each iteration with signed int32_t comparisons (jle/jl). On scope exit, the inlined destructor resets the SEH state to -1 and conditionally calls operator delete[] (je_crt_006b2306) if element is non-null.
 * 
 * Edge cases: When je_render_005ad430 returns zero entries (num <= 0), the loop is skipped via jle and a null element buffer bypasses deallocation cleanly. If je_render_005ad430 throws an exception, the active SEH frame invokes ~CExoArrayList to free any allocated backing array. Modders hooking this method can intercept or override the propagated node+0x78 state across the entire collected render hierarchy.
 */

#include "je_common.h"

struct AuroraRenderNode {
    uint8_t pad_00[0x78];
    int32_t m_nValue;
};

template <class T>
class CExoArrayList {
public:
    T* element;
    int32_t num;
    int32_t array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }
};

void je_render_005ad430(AuroraRenderNode* pRoot, CExoArrayList<AuroraRenderNode*>* pList);

class AuroraRendererD3D9 {
public:
    uint8_t pad_00[0x6c];
    AuroraRenderNode* m_pRootNode;

    void sub_005ade30(int32_t value);
};

void AuroraRendererD3D9::sub_005ade30(int32_t value) {
    CExoArrayList<AuroraRenderNode*> nodes;
    je_render_005ad430(m_pRootNode, &nodes);
    for (int32_t i = 0; i < nodes.num; ++i) {
        nodes.element[i]->m_nValue = value;
    }
}
