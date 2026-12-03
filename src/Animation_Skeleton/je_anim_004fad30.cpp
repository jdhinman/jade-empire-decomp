// Function: je_anim_004fad30
// Address:  0x004fad30 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:04.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fad30
/*
 * Notes:
 * Purpose: CAnimationSkeleton::sub_004fad30 resolves and demands the skeleton resource (resource type 0x7ef / 2031) owned by a CAnimationSkeleton instance. It constructs a temporary 16-byte resource reference from this->m_resRef (+0x0c) via je_res_00656c00 and queries the global resource manager g_pExoResMan (je_res_006559c0). On a cache miss, it allocates a 0x16c-byte CResSkeleton via operator new (je_crt_006b27aa) and constructs it (je_anim_004a78f0), copies a 4-byte tag into offset +0x8d via strncpy (je_crt_006b2db0), and registers the new object under this->m_resRef and type 0x7ef via g_pExoResMan->SetResObject (je_res_00655a10). Finally, on both hit and miss paths, it invokes virtual method slot 1 (vtable +0x04) on this->m_pResource (+0x1c) to demand/retain the resource.
 * 
 * Struct Layout: CAnimationSkeleton (__thiscall, this in ECX, 0 stack args) stores a 16-byte SkeletonResRef at +0x0c and CResSkeleton* m_pResource at +0x1c. CResSkeleton is 0x16c bytes with its vtable pointer at +0x00 (slot 1 at +0x04) and a 4-byte character tag at +0x8d.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), the SEH frame (fs:0x0) and 0x14-byte local frame arise naturally from the 16-byte local SkeletonResRef at [esp+0x0c] plus the 4-byte EH allocation temporary at [esp+0x08] generated for the potentially-throwing new CResSkeleton() expression. Representing the 16-byte key with uint32_t words avoids VC7.1 /GS stack cookies while matching the exact size and alignment. Declaring strncpy as extern "C" keeps it as a non-intrinsic cdecl call with add esp, 0xc and matches the exact EH state -1 scheduling.
 * 
 * Edge Cases: If the resource is already cached, allocation, tag initialization, and registration are bypassed. If operator new returns null, the constructor is skipped per standard MSVC null-guarded new lowering, though the subsequent tag copy and virtual dispatch assume a non-null resource pointer in normal operation.
 */

#include "je_common.h"

extern "C" char* strncpy(char* dst, const char* src, unsigned int count);

struct SkeletonResRef {
    uint32_t m_words[4];
    SkeletonResRef(const char* name);
    const char* GetResRefStr();
};

struct CResSkeleton {
    uint8_t m_pad0[0x89];
    char m_tag[4];
    uint8_t m_pad1[0x16c - 0x91];
    CResSkeleton();
    virtual ~CResSkeleton();
    virtual void Demand();
};

struct CExoResMan {
    CResSkeleton* GetResObject(const SkeletonResRef& resRef, uint16_t resType);
    void SetResObject(const SkeletonResRef& resRef, uint16_t resType, CResSkeleton* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CAnimationSkeleton {
    uint32_t m_pad[3];
    SkeletonResRef m_resRef;
    CResSkeleton* m_pResource;

    void sub_004fad30();
};

void CAnimationSkeleton::sub_004fad30() {
    SkeletonResRef resRef(m_resRef.GetResRefStr());
    m_pResource = g_pExoResMan->GetResObject(resRef, 0x7ef);
    if (!m_pResource) {
        m_pResource = new CResSkeleton();
        strncpy(m_pResource->m_tag, "SKEL", 4);
        g_pExoResMan->SetResObject(m_resRef, 0x7ef, m_pResource);
    }
    m_pResource->Demand();
}
