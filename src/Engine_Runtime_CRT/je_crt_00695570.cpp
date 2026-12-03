// Function: je_crt_00695570
// Address:  0x00695570 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:57:52.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695570
/*
 * Notes:
 * Aurora/Odyssey engine container teardown routine (sub_00695570, VA 0x00695570, 129 bytes) in Engine_Runtime_CRT.cpp. Uses 32-bit x86 __thiscall convention (`this` in ECX, 0 stack args, 0x10-byte local stack frame for a 16-byte CResRef temporary). Operates on a CExoArrayList<ManagedItem*> with layout `+0x00 count (int32_t)`, `+0x04 capacity (int32_t)`, `+0x08 elements (ManagedItem**)`. While `count > 0`, it fetches `(*this)[count - 1]` using the inlined bounds-checked `operator[]` (which asserts via `g_exoBase->logger->Assert(0x72b, file, 0)` on out-of-range index). If the element pointer is non-null, it calls vtable slot +0x18 (index 6) on the subobject at `item+0x08`, constructs a 16-byte stack `CResRef` from a string literal, passes `&emptyRef` and `0` to `item->ClearResource`, and destroys `item` via its virtual scalar deleting destructor (`vtable[0](1)`). Finally, it pops the last entry via `DelIndex(count - 1)`. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the `while (count > 0)` loop emits the exact 3-byte `lea ecx, [ecx+0x0]` loop alignment NOP and `dec eax` decrement.
 */

#include "je_common.h"

struct DebugLogger {
    void Assert(int32_t line, const char* file, int32_t flag);
};

struct ExoBase {
    uint8_t pad00[0x8];
    DebugLogger* logger;
};

extern ExoBase* g_exoBase;

struct ResRefHolder {
    uint32_t data[4];
    ResRefHolder(const char* name);
};

struct SubResource {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void Release();
};

struct ManagedItem {
    virtual ~ManagedItem();
    uint32_t field04;
    SubResource* subResource;

    void ClearResource(ResRefHolder* ref, int32_t flag);
};

struct ManagedItemArray {
    int32_t count;
    int32_t capacity;
    ManagedItem** elements;

    ManagedItem*& operator[](int32_t idx) {
        if (idx < 0 || idx >= count) {
            g_exoBase->logger->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return elements[idx];
    }

    void DelIndex(int32_t idx);
    void sub_00695570();
};

void ManagedItemArray::sub_00695570() {
    while (count > 0) {
        ManagedItem* item = (*this)[count - 1];
        if (item != 0) {
            item->subResource->Release();
            ResRefHolder emptyRef("");
            item->ClearResource(&emptyRef, 0);
            delete item;
        }
        DelIndex(count - 1);
    }
}
