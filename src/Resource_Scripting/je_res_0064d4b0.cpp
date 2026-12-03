// Function: je_res_0064d4b0
// Address:  0x0064d4b0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:55.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d4b0
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (VA 0x0064D4B0, 130 bytes, 0 stack arguments, plain ret) on a polymorphic container object with a vtable pointer at +0x00 and an embedded 12-byte CExoArrayList<void*> member (`element`, `num`, `array_size`) at offset +0x3C. To safely iterate while virtual callbacks may mutate the container's own list, it first constructs a stack-local snapshot `CExoArrayList<void*> copy(m_items)` via the non-inlined COMDAT copy constructor (callee at 0x005EB780). It then iterates `i` from 0 to `copy.num - 1`, invoking vtable slot 11 (`+0x2C`, 1 pointer/handle argument) on `this` for each element, followed by vtable slot 15 (`+0x3C`, 0 arguments) after the loop completes. Finally, the inlined `~CExoArrayList()` destructor checks whether `copy.element` is non-null and frees the backing array via CRT `operator delete` (0x006B2306). Codegen & ABI rationale: standard MSVC /EHsc unwind frame (`fs:0x0`, 0xC-byte local frame, EH state 0 after copy construction and -1 entering destruction). Crucially, because `CExoArrayList<T>::CExoArrayList(const CExoArrayList<T>&)` is a header-defined template too large to inline, MSVC .NET 2003 still sees its body and proves `copy` does not escape, allowing `copy.num` (EBX) and `copy.element` (EBP) to remain register-cached across both virtual calls and directly reused by the inlined destructor without stack reloads. Edge cases: when `copy.num <= 0`, the loop is skipped entirely (still calling vtable `+0x3C`); when `copy.element` is null (empty list snapshot), the destructor skips the delete call.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* element;
    int32_t num;
    int32_t array_size;

    CExoArrayList(const CExoArrayList<T>& other) {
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
    ~CExoArrayList() {
        if (element != 0) {
            delete[] element;
        }
    }
};

class ScriptResourceList {
public:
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
    virtual void RemoveItem(void* item);
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void FinishClear();

    uint32_t m_pad[14];
    CExoArrayList<void*> m_items;

    void sub_0064d4b0();
};

void ScriptResourceList::sub_0064d4b0() {
    CExoArrayList<void*> copy(m_items);
    for (int32_t i = 0; i < copy.num; ++i) {
        RemoveItem(copy.element[i]);
    }
    FinishClear();
}
