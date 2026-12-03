// Function: je_crt_00457e20
// Address:  0x00457e20 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:05.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457e20
/*
 * Notes:
 * Purpose: CExoArrayList::SetSize(int32_t nNewSize) (sub_00457e20, 93 bytes, Engine_Runtime_CRT.cpp) resizes a dynamic array container to nNewSize elements.
 * Struct Offsets: On CExoArrayList (this in ecx/esi), +0x00 is int32_t m_nCount (current element count), +0x04 is int32_t m_nAllocated (allocated capacity), and +0x08 is void* m_pData (heap buffer pointer). On the global debug root pointer loaded from ds:<addr>, +0x08 holds CExoDebugSub* m_pSub.
 * ABI & Codegen Rationale: Non-static C++ member function using MSVC __thiscall (this in ecx, single int32_t argument on stack at [esp+0xc], callee cleans 4 bytes via ret 0x4). When nNewSize < 0, it invokes CExoDebugSub::Assert(0x75f, ..., 0) (__thiscall, 3 args), clobbering EFLAGS and causing the compiler to re-emit test edi,edi before the zero check. Placing m_nCount = nNewSize after the if (nNewSize == 0) ... else ... block causes MSVC 2003 to duplicate mov [esi],edi into the free() epilogue alongside clearing m_pData and m_nAllocated to 0, while the null-pointer path jumps directly to the shared tail after Allocate(nNewSize) (je_crt_00514680). free() (je_crt_006b2306) is __cdecl with caller cleanup add esp,0x4.
 * Edge Cases: Passing nNewSize < 0 triggers the line 0x75f (1887) assertion and then falls through to Allocate(nNewSize) because nNewSize != 0. Passing nNewSize == 0 with m_pData == NULL avoids calling free() and leaves m_pData/m_nAllocated untouched while setting m_nCount = 0.
 */

#include "je_common.h"

extern "C" void __cdecl free(void* p);

struct CExoDebugSub {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoDebugRoot {
    uint32_t m_unk0;
    uint32_t m_unk4;
    CExoDebugSub* m_pSub;
};

extern CExoDebugRoot* g_pDebugRoot;

class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    void* m_pData;

    void Allocate(int32_t nSize);
    void SetSize(int32_t nNewSize);
};

void CExoArrayList::SetSize(int32_t nNewSize) {
    if (nNewSize < 0) {
        g_pDebugRoot->m_pSub->Assert(0x75f, "ExoArrayList.h", 0);
    }
    if (nNewSize == 0) {
        if (m_pData != 0) {
            free(m_pData);
            m_pData = 0;
            m_nAllocated = 0;
        }
    } else {
        Allocate(nNewSize);
    }
    m_nCount = nNewSize;
}
