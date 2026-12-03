// Function: je_res_0064d540
// Address:  0x0064d540 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:37.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d540
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall member function (VA 0x0064D540, 130 bytes, this in ECX, 0 stack args, plain ret) on a polymorphic scripting resource/container class. Layout: vtable pointer at +0x00, 0x38 bytes of preceding fields at +0x04..+0x3B, and a 12-byte CExoArrayList<uint32_t> member m_list at +0x3C (T* element at +0x3C, int32_t num at +0x40, int32_t array_size at +0x44). Purpose: snapshots m_list into a stack-allocated CExoArrayList<uint32_t> copy via the template copy constructor (je_render_005eb780) so that callbacks invoked during traversal can safely mutate this->m_list without invalidating iteration. It then iterates i from 0 to copy.num - 1, calling vtable slot 12 ([vtable+0x30]) on each 32-bit element, followed unconditionally by vtable slot 15 ([vtable+0x3C]) as a post-pass notification/finalize hook, and finally destroys copy via the inlined destructor (null-checked delete[] calling je_crt_006b2306). ABI & codegen rationale: under /EHsc, MSVC sets up a standard fs:[0] C++ EH frame with a 0x0C-byte local frame for copy (state 0 active after copy-construction, state -1 before destructor cleanup). Defining CExoArrayList<T>::CExoArrayList(const CExoArrayList<T>&) in the same translation unit (as in the original template header) keeps the constructor out-of-line while allowing MSVC 2003's intra-TU escape analysis to prove &copy does not escape; this promotes copy.num into EBX and copy.element into EBP across both virtual dispatches and directly into the destructor's null check and delete[] call. Edge cases: when copy.num <= 0, the loop is bypassed via jle while vtable+0x3C still executes; when copy.element is null, delete[] is skipped; if either virtual call throws, the EH unwind handler cleanly frees copy.element.
 */

#include "je_common.h"

template <typename T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    CExoArrayList(const CExoArrayList &other);
    ~CExoArrayList() {
        if (element != 0) {
            delete[] element;
        }
    }
};

template <typename T>
CExoArrayList<T>::CExoArrayList(const CExoArrayList<T> &other) {
    element = 0;
    num = 0;
    array_size = 0;
    if (other.num > 0) {
        element = new T[other.array_size];
        array_size = other.array_size;
        num = other.num;
        for (int32_t i = 0; i < num; ++i) {
            element[i] = other.element[i];
        }
    }
}

struct ScriptResource {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30(uint32_t item);
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();

    uint8_t m_pad04[0x38];
    CExoArrayList<uint32_t> m_list;

    void sub_0064d540();
};

void ScriptResource::sub_0064d540() {
    CExoArrayList<uint32_t> copy(m_list);
    for (int32_t i = 0; i < copy.num; ++i) {
        vfn_30(copy.element[i]);
    }
    vfn_3c();
}
