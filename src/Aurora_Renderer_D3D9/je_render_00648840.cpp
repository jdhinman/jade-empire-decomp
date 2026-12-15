// Function: je_render_00648840
// Address:  0x00648840 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:14:42.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648840
/*
 * Notes:
 * CAurTextureHandle::BindTextureEntry resolves a resource index via a virtual lookup, releases any currently bound reference-counted entry, and binds either an existing cached entry or a newly allocated 0x24-byte CAurTextureEntry in the Aurora D3D9 renderer.
 * 
 * Parameters & Layout:
 * - __thiscall method taking (const char* sName, int32_t nFlags), cleaning 0x08 bytes on return.
 * - Uses vtable slot +0x28 (ResolveTextureIndex) on this and stores CAurTextureEntry* m_pEntry at +0x08.
 * - CAurTextureEntry (size 0x24) has int32_t m_nCacheSlot at +0x04 and int32_t m_nRefCount at +0x18; constructor CAurTextureEntry(int32_t nIndex, int32_t nFlags) is at 0x005d9f90.
 * - References global CExoArrayList<CAurTextureEntry*> g_aTextureEntries (m_pElements at 0x0079be50, m_nNum at 0x0079be54).
 * 
 * Algorithm & Side Effects:
 * - Calls ResolveTextureIndex(sName) to obtain nIndex.
 * - If m_pEntry != nullptr, decrements m_pEntry->m_nRefCount and clears m_pEntry.
 * - If g_aTextureEntries[nIndex]->m_nCacheSlot != 0, binds m_pEntry to that entry, increments m_nRefCount, and returns m_nCacheSlot.
 * - Otherwise allocates a new CAurTextureEntry(nIndex, nFlags) (guarded by an SEH frame for operator delete on throw), increments m_nRefCount, records g_aTextureEntries.m_nNum - 1 in g_aTextureEntries[nIndex]->m_nCacheSlot, and returns g_aTextureEntries.m_nNum - 1.
 * 
 * Codegen:
 * - Compiled with MSVC 7.1 /G7 (Pentium 4 tuning), emitting add reg/mem, 1 and add reg/mem, -1 instead of inc/dec, and reloading g_aTextureEntries fields across potentially aliasing int32_t stores.
 */

#include "je_common.h"

class CAurTextureEntry {
public:
    uint32_t m_pad00;
    int32_t m_nCacheSlot;
    uint32_t m_pad08[4];
    int32_t m_nRefCount;
    uint32_t m_pad1C[2];

    CAurTextureEntry(int32_t nIndex, int32_t nFlags);
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;
};

extern CExoArrayList<CAurTextureEntry*> g_aTextureEntries;

class CAurTextureHandle {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int32_t ResolveTextureIndex(const char* sName);

    uint32_t m_pad04;
    CAurTextureEntry* m_pEntry;

    int32_t BindTextureEntry(const char* sName, int32_t nFlags);
};

int32_t CAurTextureHandle::BindTextureEntry(const char* sName, int32_t nFlags) {
    int32_t nIndex = ResolveTextureIndex(sName);
    if (m_pEntry != 0) {
        m_pEntry->m_nRefCount--;
        m_pEntry = 0;
    }
    if (g_aTextureEntries.m_pElements[nIndex]->m_nCacheSlot != 0) {
        m_pEntry = g_aTextureEntries.m_pElements[nIndex];
        m_pEntry->m_nRefCount++;
        return g_aTextureEntries.m_pElements[nIndex]->m_nCacheSlot;
    }
    m_pEntry = new CAurTextureEntry(nIndex, nFlags);
    m_pEntry->m_nRefCount++;
    g_aTextureEntries.m_pElements[nIndex]->m_nCacheSlot = g_aTextureEntries.m_nNum - 1;
    return g_aTextureEntries.m_nNum - 1;
}
