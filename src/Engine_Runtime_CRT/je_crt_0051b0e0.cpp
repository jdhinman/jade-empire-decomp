// Function: je_crt_0051b0e0
// Address:  0x0051b0e0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:34.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b0e0
/*
 * Notes:
 * Purpose: sub_0051b0e0 (Engine_Runtime_CRT.cpp, 197 bytes) is the virtual destructor of a polymorphic container object that owns an embedded bounds-checked CExoArrayList<ListItem*> of heap-allocated polymorphic items. It iterates from 0 up to the initial element count, deletes each non-null item through its virtual scalar deleting destructor (vtable slot +0x00 with flag 1), clears each array slot to NULL, and then releases the backing pointer buffer via delete[] (je_crt_006b2306) inside the inlined CExoArrayList destructor.
 * 
 * Struct layout and offsets:
 * - +0x00 (void **vftable): restored to this class's vtable at destructor entry before tearing down owned elements.
 * - +0x04..+0x08: two 32-bit fields (untouched by this destructor).
 * - +0x0c (int32_t m_list.num): active element count in the embedded CExoArrayList<ListItem*>.
 * - +0x10 (int32_t m_list.array_size): allocated capacity of the embedded array.
 * - +0x14 (ListItem **m_list.element): heap-allocated pointer array freed if non-null during member destruction.
 * - Global assert reporter: [g_pAssertSystem+0x08]->Report(0x72b, file, 0) (je_res_006531f0) invoked by CExoArrayList::operator[] when index < 0 or index >= num.
 * 
 * ABI and codegen rationale:
 * - MSVC .NET 2003 __thiscall (this in ECX, 0 stack args, plain ret) under /O2 /Ob2 /Oy /EHsc.
 * - Because the class owns a member with a non-trivial destructor (CExoArrayList), /EHsc installs an fs:0 SEH frame, saves this at [esp+0xc], sets EH state to 0 during the destructor body, and resets EH state to -1 right before calling delete[] in the inlined member destructor (which requires C++ operator delete[] rather than extern "C" free, since extern "C" is implicitly nothrow under /EHsc and elides the state -1 store).
 * - Caching int32_t count = m_list.num in EBX before the loop prevents reloading [edi+0x0c] in the loop-back comparison across virtual destructor calls, while each inlined operator[] still performs the full signed bounds check against [edi+0x0c].
 * 
 * Edge cases:
 * - If m_list.num <= 0, the loop is skipped completely and execution jumps directly to freeing m_list.element if non-null.
 * - Null element pointers skip the virtual destructor call but still execute the bounds-checked m_list[i] = 0 store.
 * - If any element's destructor shrinks m_list.num below the cached count, subsequent iterations trigger the line 0x72b assertion via operator[] before indexing m_list.element[i].
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, int32_t flags);
};

struct AssertSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    AssertLogger *m_pLogger;
};

extern AssertSystem *g_pAssertSystem;
static const char g_szSourceFile[] = "Engine_Runtime_CRT.cpp";

template <typename T>
struct CExoArrayList {
    int32_t num;
    int32_t array_size;
    T *element;

    ~CExoArrayList() {
        if (element != 0) {
            delete[] element;
        }
    }

    T &operator[](int32_t index) {
        if (index < 0 || index >= num) {
            g_pAssertSystem->m_pLogger->Report(0x72b, g_szSourceFile, 0);
        }
        return element[index];
    }
};

struct ListItem {
    virtual ~ListItem();
};

struct sub_0051b0e0 {
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    CExoArrayList<ListItem *> m_list;

    virtual ~sub_0051b0e0();
};

sub_0051b0e0::~sub_0051b0e0() {
    int32_t count = m_list.num;
    for (int32_t i = 0; i < count; ++i) {
        delete m_list[i];
        m_list[i] = 0;
    }
}
