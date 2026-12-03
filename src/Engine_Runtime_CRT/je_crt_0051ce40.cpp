// Function: je_crt_0051ce40
// Address:  0x0051ce40 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:44.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ce40
/*
 * Notes:
 * Purpose: Reverse-iterates an embedded pointer list on the container (`this` in ECX) and synchronizes bit 5 (mask 0x20) of each element's bitfield at +0x48 with the result of its virtual method at vtable offset +0x40 (slot 16). Struct Offsets: Container+0x30 is CExoArrayList<ListElement*>::num (int32_t count), +0x34 is array_size, +0x38 is element (ListElement**). ListElement+0x00 is the vptr (slot 16 at +0x40), and +0x48 is a uint32_t bitfield where bits 0..4 precede the 1-bit flag at bit 5 (0x20). GlobalContext* -> +0x8 holds the debug/assert object used by je_res_006531f0(0x72b, file, 0). ABI & Codegen: Standard __thiscall (ECX = this, 0 stack args, plain ret). A reverse for-loop triggers shrink-wrapped push esi after the initial count-1 sign check, loop-header alignment (lea ecx, [ecx+0x0]), inlined CExoArrayList::operator[] signed bounds check, bitfield xor-masking at +0x48, and sub edi, 1 / jns loop tail. Edge Cases: Empty or negative num exits immediately before pushing esi; out-of-bounds indices trigger the inlined debug reporter call before indexing element[i], which assumes element and each entry pointer are non-null.
 */

#include "je_common.h"

struct DebugReporter {
    void Report(int32_t line, const char* file, int32_t unused);
};

struct GlobalContext {
    uint8_t pad_00[0x8];
    DebugReporter* reporter;
};

extern GlobalContext* g_pGlobalContext;

template <typename T>
struct CExoArrayList {
    int32_t num;
    int32_t array_size;
    T* element;

    T& operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pGlobalContext->reporter->Report(0x72b, "Engine_Runtime_CRT.cpp", 0);
        }
        return element[index];
    }
};

struct ListElement {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual int32_t v16() { return 0; }

    uint8_t pad_04[0x44];
    uint32_t m_bits_0_4 : 5;
    uint32_t m_bFlag : 1;
};

struct Container {
    uint8_t pad_00[0x30];
    CExoArrayList<ListElement*> m_items;

    void sub_0051ce40();
};

void Container::sub_0051ce40() {
    for (int32_t i = m_items.num - 1; i >= 0; --i) {
        ListElement* item = m_items[i];
        item->m_bFlag = item->v16();
    }
}
