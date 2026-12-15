// Function: je_render_005ddf00
// Address:  0x005ddf00 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:29:50.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddf00
/*
 * Notes:
 * CAurRenderResourceList::CAurRenderResourceList (0x005ddf00, 29 bytes, Aurora_Renderer_D3D9.cpp) is a __thiscall constructor (1 stack parameter, ret 0x4) that initializes a polymorphic D3D9 renderer list object with an embedded dynamic array member and an owner handle/parameter.
 * 
 * Object layout (0x14 bytes):
 * - +0x00 (vftable*): initialized to 0x0070a568 (first virtual entry 0x005defa0).
 * - +0x04..+0x0c (CExoListInner m_List): embedded array triple (void* m_pElements at +0x04, int32_t m_nCount at +0x08, int32_t m_nAllocated at +0x0c), zero-initialized by its inline default constructor in order +0x08, +0x0c, +0x04.
 * - +0x10 (int32_t m_nOwner): initialized from the single constructor argument.
 * 
 * Compiler codegen:
 * Using a real C++ constructor with an embedded member struct constructor causes MSVC 7.1 (/O2) to emit mov eax, ecx; xor ecx, ecx BEFORE the vftable store mov DWORD PTR [eax], vftable, then store the zeroed fields (+0x08, +0x0c, +0x04) and finally load/store m_nOwner at +0x10. Returns this in eax.
 */

#include "je_common.h"

struct CExoListInner {
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    inline CExoListInner() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }
};

class CAurRenderResourceList {
public:
    virtual ~CAurRenderResourceList() {}
    CExoListInner m_List;
    int32_t m_nOwner;

    CAurRenderResourceList(int32_t nOwner);
};

CAurRenderResourceList::CAurRenderResourceList(int32_t nOwner)
    : m_nOwner(nOwner)
{
}
