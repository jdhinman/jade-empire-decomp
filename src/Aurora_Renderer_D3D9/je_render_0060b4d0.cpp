// Function: je_render_0060b4d0
// Address:  0x0060b4d0 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:03.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b4d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall destructor (VA 0x0060B4D0, 179 bytes, 0 stack args) for a renderer registry/observer container whose sole or leading member at offset +0x00 is a BioWare CExoArrayList<Entry*> (+0x00 Entry** element, +0x04 int32_t num, +0x08 int32_t array_size). On entry, MSVC /EHsc installs a standard fs:0x0 SEH frame, saves this at [esp+0x4], and sets trylevel 0 to unwind m_list if deallocation throws. It first iterates backward from m_list.num - 1 down to 0, invoking Entry::Detach() (inlined __thiscall, hinting ECX) to clear the 32-bit back-pointer/handle at [entry+0x00] without modifying the array; an empty list (num <= 0) skips the loop cleanly. Next, m_list.SetSize(0) inlines Allocate(0): it zeroes array_size (+0x08) and element (+0x00), computes copy_count = (num > 0) ? 0 : num branchlessly via setg/sub/and (leaving a dead-but-retained copy loop for non-positive num, which is skipped because copy_count <= 0), frees the old backing array via je_crt_006b2306 (operator delete[]) if non-null, and sets num (+0x04) to 0. Finally, the implicit member destructor ~CExoArrayList() reloads [this+0x00], resets SEH trylevel to -1, guards against null, frees element if non-null, and restores fs:0x0.
 */

#include "je_common.h"

struct Entry {
    void* m_pOwner;
    void Detach() { m_pOwner = 0; }
};

template <class T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int32_t s) {
        T* old_element = element;
        array_size = s;
        if (s > 0) {
            element = new T[s];
        } else {
            element = 0;
        }
        int32_t n = (num > s) ? s : num;
        for (int32_t i = 0; i < n; ++i) {
            element[i] = old_element[i];
        }
        if (old_element) {
            delete[] old_element;
        }
    }

    void SetSize(int32_t s) {
        if (s == 0) {
            Allocate(0);
        } else if (s > array_size) {
            Allocate(s);
        }
        num = s;
    }
};

struct sub_0060b4d0 {
    CExoArrayList<Entry*> m_list;
    ~sub_0060b4d0();
};

sub_0060b4d0::~sub_0060b4d0() {
    for (int32_t i = m_list.num - 1; i >= 0; --i) {
        m_list.element[i]->Detach();
    }
    m_list.SetSize(0);
}
