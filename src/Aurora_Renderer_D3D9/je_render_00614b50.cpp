// Function: je_render_00614b50
// Address:  0x00614b50 (1167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:28.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614b50
/*
 * Notes:
 * CAuroraRendererD3D9::sub_00614b50 (VA 0x00614b50, Aurora_Renderer_D3D9.cpp, 1167 bytes, __thiscall with 0 stack args) tears down and resets D3D9 renderer state and temporary draw/resource lists.
 * 
 * Struct layout (CAuroraRendererD3D9, this in ECX/ESI):
 * - +0x00: vtable pointer
 * - +0x04: CSubObject* m_pSubObj (active device/resource manager; passed to this->je_render_00613f20 at entry, iterated for per-entry cleanup via je_render_005ef650 when non-null, then nulled)
 * - +0x08: int32_t m_field08 (cleared to 0 before the m_pSubObj check)
 * - +0x0c: CExoArrayList<void*>* m_pList0c (pointer to active entry list; entries released through m_pSubObj->je_render_005ef650, then reset to &g_defaultList)
 * - +0x10..+0x4b: five 12-byte CExoArrayList<void*> members at +0x10, +0x1c, +0x28, +0x34, +0x40 (each layout: +0x0 element*, +0x4 num, +0x8 array_size), cleared in order +0x28, +0x34, +0x40, +0x10, +0x1c.
 * 
 * Execution flow & ABI/codegen rationale:
 * 1. Invokes this->je_render_00613f20(m_pSubObj) (__thiscall, 1 stack arg).
 * 2. Calls SetSize(0) (which inlines Allocate(0) followed by num = 0) on 7 standalone global CExoArrayList<void*> lists, 2 global arrays of CExoArrayList<void*> (iterated via signed int index lowered by MSVC 2003 to pointer induction with stride 0xC and signed jl), and the 5 member lists.
 * 3. Inside CExoArrayList::Allocate(int32_t s), using count = (num > s) ? s : num reproduces VC7.1's exact branchless clamp (cmp eax, ebp; setg cl; sub ecx, 1; and ecx, eax), whereas (num < s) ? num : s produces setge cl. Assigning directly to this->element before the copy loop forces MSVC to reload element on each iteration due to pointer aliasing, matching the original loop body and alignment padding exactly.
 * 4. Edge cases: if m_pSubObj is null or m_pList0c->num <= 0, the per-entry release loop is skipped safely; m_field08, m_pList0c, m_pSubObj, two global helper singletons (je_render_005a2000(0) and je_render_0059a1d0(0)), and two global status flags are still unconditionally reset.
 */

#include "je_common.h"

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t s) {
        T* old_element = element;
        array_size = s;
        if (s > 0) {
            element = new T[s];
        } else {
            element = 0;
        }
        int32_t count = (num > s) ? s : num;
        for (int32_t i = 0; i < count; ++i) {
            element[i] = old_element[i];
        }
        if (old_element) {
            delete[] old_element;
        }
    }

    void SetSize(int32_t s) {
        Allocate(s);
        num = s;
    }
};

struct CSubObject {
    void je_render_005ef650(void* item);
};

struct CGlobalHelperA {
    void je_render_005a2000(int32_t val);
};

struct CGlobalHelperB {
    void je_render_0059a1d0(int32_t val);
};

static CExoArrayList<void*> g_list1;
static CExoArrayList<void*> g_list2;
static CExoArrayList<void*> g_list3;
static CExoArrayList<void*> g_list4;
static CExoArrayList<void*> g_list5;
static CExoArrayList<void*> g_list6;
static CExoArrayList<void*> g_list7;
static CExoArrayList<void*> g_arr1[16];
static CExoArrayList<void*> g_arr2[16];
static CExoArrayList<void*> g_defaultList;
static CGlobalHelperA g_helperA;
static CGlobalHelperB g_helperB;
static int32_t g_flag1;
static int32_t g_flag2;

struct CAuroraRendererD3D9 {
    void* m_vtable;
    CSubObject* m_pSubObj;
    int32_t m_field08;
    CExoArrayList<void*>* m_pList0c;
    CExoArrayList<void*> m_list10;
    CExoArrayList<void*> m_list1c;
    CExoArrayList<void*> m_list28;
    CExoArrayList<void*> m_list34;
    CExoArrayList<void*> m_list40;

    void je_render_00613f20(CSubObject* obj);
    void sub_00614b50();
};

void CAuroraRendererD3D9::sub_00614b50() {
    je_render_00613f20(m_pSubObj);

    g_list1.SetSize(0);
    g_list2.SetSize(0);
    g_list3.SetSize(0);
    g_list4.SetSize(0);
    g_list5.SetSize(0);
    g_list6.SetSize(0);
    g_list7.SetSize(0);

    for (int32_t i = 0; i < 16; ++i) {
        g_arr1[i].SetSize(0);
    }
    for (int32_t i = 0; i < 16; ++i) {
        g_arr2[i].SetSize(0);
    }

    m_list28.SetSize(0);
    m_list34.SetSize(0);
    m_list40.SetSize(0);
    m_list10.SetSize(0);
    m_list1c.SetSize(0);

    m_field08 = 0;
    if (m_pSubObj != 0) {
        for (int32_t i = 0; i < m_pList0c->num; ++i) {
            m_pSubObj->je_render_005ef650(m_pList0c->element[i]);
        }
    }

    m_pList0c = &g_defaultList;
    m_pSubObj = 0;
    g_helperA.je_render_005a2000(0);
    g_flag1 = 0;
    g_helperB.je_render_0059a1d0(0);
    g_flag2 = 0;
}
