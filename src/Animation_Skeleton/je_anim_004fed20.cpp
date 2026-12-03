// Function: je_anim_004fed20
// Address:  0x004fed20 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:12.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fed20
/*
 * Notes:
 * Purpose: CAnimSkeleton::sub_004fed20 (Animation_Skeleton.cpp) acquires and demands the backing skeleton resource (resource type 0x80a) for a skeleton instance. First it queries the global resource manager (g_pExoResMan->GetResObject) using the embedded CResRef at this+0x0c and stores the returned CRes* in this+0x1c. If no cached resource exists, it allocates a 0xa0-byte CResSkeleton via operator new, constructs the CRes base subobject and installs the CResSkeleton vtable, writes a 4-byte tag into offset +0x8d using strncpy, and registers the new resource with g_pExoResMan->SetResObject. Finally, on both fast and slow paths, it invokes the virtual method at vtable offset +0x04 (Demand / resource acquisition) on this->m_pRes. Struct layout: CAnimSkeleton has CResRef m_cResRef at +0x0c (16 bytes) and CRes* m_pRes at +0x1c; CRes/CResSkeleton is 0xa0 bytes total with vptr at +0x00 and a 4-byte char tag at +0x8d. ABI and codegen: Standard __thiscall member function (this in ECX, 0 stack arguments). Because CRes::CRes() can throw under /EHsc, MSVC .NET 2003 emits an fs:0x0 SEH registration record around new CResSkeleton() to invoke operator delete on construction failure, lazily pushes ebx only on the allocation branch, and schedules the EH state reset to -1 right before calling strncpy. Edge cases: if operator new returns NULL, the constructor is skipped and eax becomes 0, after which strncpy((char*)0 + 0x8d, ..., 4) would dereference near-null just as in the original binary; modders overriding skeleton resources via type 0x80a can intercept GetResObject/SetResObject or replace the skeleton ResRef prior to this call.
 */

#include "je_common.h"
#include <string.h>

struct CRes {
    CRes();
    virtual ~CRes();
    virtual void Demand();
    uint8_t m_pad[0x89];
    char m_sTag[4];
    uint8_t m_pad2[0x0f];
};

struct CResSkeleton : public CRes {
    virtual ~CResSkeleton();
};

struct CExoResMan {
    CRes* GetResObject(const CResRef& resRef, uint16_t resType);
    void SetResObject(const CResRef& resRef, uint16_t resType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CAnimSkeleton {
    uint8_t m_pad0[0x0c];
    CResRef m_cResRef;
    CRes* m_pRes;

    void sub_004fed20();
};

void CAnimSkeleton::sub_004fed20() {
    m_pRes = g_pExoResMan->GetResObject(m_cResRef, 0x80a);
    if (!m_pRes) {
        m_pRes = new CResSkeleton();
        strncpy(m_pRes->m_sTag, "SKEL", 4);
        g_pExoResMan->SetResObject(m_cResRef, 0x80a, m_pRes);
    }
    m_pRes->Demand();
}
