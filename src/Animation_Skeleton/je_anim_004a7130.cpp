// Function: je_anim_004a7130
// Address:  0x004a7130 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:38:09.122Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7130
/*
 * Notes:
 * Role: Animation skeleton resource servicing method in Animation_Skeleton.cpp (CResSkeleton::ServiceSkeletonResource, VA 0x004a7130, 92 B). Finalizes loading of a skeleton resource once raw bytes are available in the CRes-derived object.
 * 
 * ABI & Struct Layout (`this` in ECX, __thiscall, 0 stack args):
 * - +0x00: vtable; slot 7 (+0x1C) is ParseSkeletonBuffer(void* pData).
 * - +0x08: m_nFlags (bits 30-31 mask 0xC0000000 encode buffer ownership; 0x40000000 marks a shared/non-owned buffer that is not freed).
 * - +0x10: m_pData (raw loaded resource buffer).
 * - +0x18: m_nDataSize (raw buffer byte size).
 * - +0x94: m_pSkeletonData (parsed skeleton handle; non-null means already serviced).
 * 
 * Algorithm & Side Effects:
 * Returns 0 if m_pData is null, or 1 if m_pSkeletonData is already set. Calls base __thiscall helper OnResourceServicedBase (0x006502D0) and returns 0 on failure. Invokes virtual ParseSkeletonBuffer(m_pData). If (m_nFlags & 0xC0000000) != 0x40000000, frees m_pData via CRT free (0x006B2306) and zeroes m_nDataSize and m_pData. Returns 1.
 * 
 * Codegen: MSVC 7.1 (/O2 /Oy) shares the `xor eax, eax; pop esi; ret` epilogue across both failure paths, preserving `xor eax, eax` because EAX is unknown on the m_pData == 0 jump edge.
 */

#include "je_common.h"

extern "C" void __cdecl FreeResourceBuffer(void* pData);

class CResSkeletonBase {
public:
    virtual ~CResSkeletonBase();
    virtual int OnResourceFreed();
    virtual int OnResourceServiced();
    virtual unsigned int GetFixedResourceSize();
    virtual unsigned int GetFixedResourceDataOffset();
    virtual int IsResourceLoaded();
    virtual void ResetResourceState();
    virtual void ParseSkeletonBuffer(void* pData);

    unsigned int m_nRefCount;
    unsigned int m_nFlags;
    unsigned int m_nStatus;
    void* m_pData;
    unsigned int m_nReserved14;
    unsigned int m_nDataSize;
    unsigned char m_pad1C[0x94 - 0x1C];
    void* m_pSkeletonData;

    int OnResourceServicedBase();
};

class CResSkeleton : public CResSkeletonBase {
public:
    int ServiceSkeletonResource();
};

int CResSkeleton::ServiceSkeletonResource() {
    if (m_pData == 0) {
        return 0;
    }
    if (m_pSkeletonData != 0) {
        return 1;
    }
    if (!OnResourceServicedBase()) {
        return 0;
    }
    ParseSkeletonBuffer(m_pData);
    if ((m_nFlags & 0xC0000000) != 0x40000000) {
        FreeResourceBuffer(m_pData);
        m_nDataSize = 0;
        m_pData = 0;
    }
    return 1;
}
