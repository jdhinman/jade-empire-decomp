// Function: je_render_005d8560
// Address:  0x005d8560 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:18:02.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8560
/*
 * Notes:
 * Subsystem & Purpose: CShaderCache::ReleaseEntry (VA 0x005d8560, 293 bytes, 107 instructions, Aurora_Renderer_D3D9.cpp / Aurora D3D9 sorted render resource cache, sibling of FindItemIndex at 0x005d8420 and LookupEntry at 0x005d8500) decrements the reference count of a cached renderer entry by key and, when the reference count reaches zero, unlinks it from all three internal pointer arrays (fallback/primary list, sorted/secondary list, and master all-entries list) before invoking its destructor and freeing the object.
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall taking CShaderCache* this in ECX (preserved in ESI) and one 32-bit stack parameter void* pKey at [esp+0x4] (callee-cleaned via ret 0x4). Allocates a 4-byte local frame (push ecx) holding bool bFound at [esp+0x6] and bool bInPrimary at [esp+0x7]. Uses EDI for CShaderRecord* pRec, EBP for constant -1 (or ebp, 0xffffffff), and EBX as shift-loop scratch.
 * 
 * Struct Layouts & Callees:
 * - CShaderCache (this in ECX): embeds three 12-byte dynamic pointer lists (CExoArrayList / TightList layout: m_pData, m_nLength, m_nCapacity): m_aPrimary (+0x08..+0x13), m_aSecondary (+0x14..+0x1f), and m_aAllEntries (+0x20..+0x2b).
 * - CShaderRecord: holds int32_t m_nRefCount at +0x5c; non-virtual destructor at 0x005d7ec0 followed by operator delete at 0x006b2306.
 * - Callees: FindEntry (0x005d8420), FindInPrimary (0x005d8390), CShaderRecordList::RemoveAt (0x00617840).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: Returns immediately if pKey == NULL, entry is not found, or decremented m_nRefCount != 0. When removing from m_aSecondary/m_aAllEntries, the template Remove(pItem) method is inlined twice (L48..L71 and L72..L95). Under cl.exe 13.10 (/O2 /Ob2 /Oy), using while (!bRemoved && i < ReadLength()) with a const volatile read helper on m_nLength for both the outer and inner shift-loop bounds prevents CSE from caching m_nLength into EAX/ECX while keeping m_nLength-- as non-volatile add [esi+0x18/0x24], ebp, preserving ebp=-1 and al=bRemoved and matching all 107/107 instructions (293/293 bytes, stack_delta=0).
 */

#include "je_common.h"

class CShaderRecord {
public:
    unsigned char m_pad00[0x5C];
    int32_t m_nRefCount;

    ~CShaderRecord();
};

struct CShaderRecordList {
    CShaderRecord** m_pData;
    int32_t m_nLength;
    int32_t m_nCapacity;

    void RemoveAt(int32_t nIndex);

    __forceinline int32_t ReadLength() const {
        return *(const volatile int32_t*)&m_nLength;
    }

    __forceinline void Remove(CShaderRecord* pItem) {
        int32_t i = 0;
        bool bRemoved = false;
        while (!bRemoved && i < ReadLength()) {
            if (m_pData[i] == pItem) {
                m_nLength--;
                for (int32_t j = i; j < ReadLength(); j++) {
                    m_pData[j] = m_pData[j + 1];
                }
                bRemoved = true;
            }
            i++;
        }
    }
};

class CShaderCache {
public:
    unsigned char m_pad00[0x08];
    CShaderRecordList m_aPrimary;
    CShaderRecordList m_aSecondary;
    CShaderRecordList m_aAllEntries;

    int32_t FindEntry(void* pKey, bool* pFound, bool* pInPrimary);
    int32_t FindInPrimary(CShaderRecord* pRecord, bool* pFound);
    void ReleaseEntry(void* pKey);
};

void CShaderCache::ReleaseEntry(void* pKey) {
    bool bFound = false;
    bool bInPrimary = false;
    if (!pKey) {
        return;
    }

    int32_t nIndex = FindEntry(pKey, &bFound, &bInPrimary);
    if (!bFound) {
        return;
    }

    bool bInPrim = bInPrimary;
    CShaderRecord* pRec = (!bInPrim) ? m_aSecondary.m_pData[nIndex] : m_aPrimary.m_pData[nIndex];
    pRec->m_nRefCount--;
    if (pRec->m_nRefCount != 0) {
        return;
    }

    if (!bInPrim) {
        m_aSecondary.RemoveAt(nIndex);
        int32_t nPrimaryIdx = FindInPrimary(pRec, &bFound);
        if (bFound) {
            m_aPrimary.RemoveAt(nPrimaryIdx);
        }
    } else {
        m_aPrimary.RemoveAt(nIndex);
        m_aSecondary.Remove(pRec);
    }

    m_aAllEntries.Remove(pRec);
    delete pRec;
}
