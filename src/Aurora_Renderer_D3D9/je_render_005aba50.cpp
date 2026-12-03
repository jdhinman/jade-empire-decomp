// Function: je_render_005aba50
// Address:  0x005aba50 (614 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:21.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aba50
/*
 * Notes:
 * Purpose: Destructor for a 0x9c-byte D3D9 renderer container object in Aurora_Renderer_D3D9.cpp that owns thirteen 12-byte CExoArrayList<T> members (layout: +0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size).
 * 
 * Struct offsets and cleanup order:
 * - +0x00, +0x84, +0x0c, +0x18, +0x24, +0x30, +0x3c: Seven POD CExoArrayList members cleared in that exact sequence via SetSize(0), calling shared out-of-line Allocate(0) (0x0059a1d0) and zeroing num.
 * - +0x54: CExoArrayList of 0x20-byte non-trivial elements cleared via out-of-line Allocate(0) (0x005a1cd0); its destructor invokes MSVC's eh vector destructor iterator (0x006b2816) with stride 0x20 and frees element - 4.
 * - +0x48: POD CExoArrayList cleared via out-of-line Allocate(0) (0x005a1a60).
 * - +0x60, +0x6c, +0x78: Three POD CExoArrayList members not cleared in the destructor body, released solely during automatic member destruction.
 * - +0x90: CExoArrayList of heap-allocated POD pointers; iterates i from 0 to num-1 calling delete on each entry, then executes an inlined SetSize(0).
 * 
 * ABI and codegen rationale: Compiled as a __thiscall member destructor (this in ecx, 0 stack args) under /EHsc. The frame allocates 8 local bytes: [esp+0x14] saves this for EH unwind funclets, and [esp+0x10] spills the old buffer pointer during m_arr90.Allocate(0). The EH state starts at 0xc (all 13 members live) and decrements sequentially from 0xb down to 0 and 0xffffffff as members +0x90 through +0x00 are destroyed in reverse declaration order. Reversing the clamp in Allocate to (num > s) ? s : num produces the exact branchless setg cl / sub ecx,1 / and ecx,eax sequence when s is constant-folded to 0.
 * 
 * Edge cases: Empty or unallocated lists (num <= 0 or element == NULL) skip element deletion loops and guard delete[] on non-null pointers. Because m_arr90 deletes each element[i] directly without a null check before operator delete, null entries rely on operator delete(NULL) being a safe no-op.
 */

#include "je_common.h"

struct RenderElem20 {
    uint8_t m_data[0x20];
    ~RenderElem20();
};

struct RenderElemOther {
    uint32_t m_a;
    uint32_t m_b;
};

struct RenderNode {
    uint32_t m_data;
};

template <class T>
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

    void Allocate(int32_t s);
    void SetSize(int32_t s) {
        Allocate(s);
        num = s;
    }
};

template <>
inline void CExoArrayList<RenderNode*>::Allocate(int32_t s) {
    RenderNode** temp = element;
    array_size = s;
    if (s > 0) {
        element = new RenderNode*[s];
    } else {
        element = 0;
    }
    int32_t count = (num > s) ? s : num;
    for (int32_t i = 0; i < count; i++) {
        element[i] = temp[i];
    }
    if (temp) {
        delete[] temp;
    }
}

class sub_005aba50 {
public:
    CExoArrayList<uint32_t> m_arr00;
    CExoArrayList<uint32_t> m_arr0c;
    CExoArrayList<uint32_t> m_arr18;
    CExoArrayList<uint32_t> m_arr24;
    CExoArrayList<uint32_t> m_arr30;
    CExoArrayList<uint32_t> m_arr3c;
    CExoArrayList<RenderElemOther> m_arr48;
    CExoArrayList<RenderElem20> m_arr54;
    CExoArrayList<uint32_t> m_arr60;
    CExoArrayList<uint32_t> m_arr6c;
    CExoArrayList<uint32_t> m_arr78;
    CExoArrayList<uint32_t> m_arr84;
    CExoArrayList<RenderNode*> m_arr90;

    ~sub_005aba50();
};

sub_005aba50::~sub_005aba50() {
    m_arr00.SetSize(0);
    m_arr84.SetSize(0);
    m_arr0c.SetSize(0);
    m_arr18.SetSize(0);
    m_arr24.SetSize(0);
    m_arr30.SetSize(0);
    m_arr3c.SetSize(0);
    m_arr54.SetSize(0);
    m_arr48.SetSize(0);
    for (int32_t i = 0; i < m_arr90.num; i++) {
        delete m_arr90.element[i];
    }
    m_arr90.SetSize(0);
}
