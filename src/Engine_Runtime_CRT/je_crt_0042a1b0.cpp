// Function: je_crt_0042a1b0
// Address:  0x0042a1b0 (508 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:47:01.925Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042a1b0
/*
 * Notes:
 * CServerObjectTagMap::AddObjectTag inserts a game object ID and its uppercased tag string into a hash-sorted pointer array with deterministic collision resolution for fast tag lookup.
 * 
 * Parameters & Struct Layout:
 * - this (CServerObjectTagMap*): m_ppEntries (CObjectTagEntry** at +0x14C), m_nNumEntries (uint32 at +0x150), m_nAllocEntries (uint32 at +0x154).
 * - CObjectTagEntry (0x14 bytes): m_nHash (uint32 +0x00), m_nObjectId (uint32 +0x04), m_sTag (12-byte CExoString +0x08).
 * - pTag (CExoString*): source object tag; nObjectId: game object ID (0xFFFFFFFF invalid); nGrowSize: allocation increment when full.
 * 
 * Algorithm & Edge Cases:
 * - Converts pTag via AsUpperCase() into local sUpperTag; returns immediately if sUpperTag is empty, nObjectId == 0xFFFFFFFF, or nGrowSize == 0.
 * - When m_nNumEntries == m_nAllocEntries, grows m_ppEntries by nGrowSize, zero-fills the new tail with memset, copies existing pointers with memcpy, and frees the old array.
 * - Allocates a new CObjectTagEntry, copies sUpperTag and nObjectId, and computes m_nHash = ComputeTagHash(sUpperTag.CStr(), -1).
 * - Shifts larger-hash entries right via insertion sort; if a duplicate hash is encountered, increments m_nHash and advances right past consecutive colliding entries to keep all hashes strictly unique and sorted, then stores pEntry and increments m_nNumEntries.
 * 
 * Codegen: MSVC 7.1 (/O2 /Oi /EHsc) emits 2 SEH states (sUpperTag and new CObjectTagEntry), inlined rep stos/rep movs for memset/memcpy, and a 0xC-byte local frame.
 */

#include <stddef.h>
#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    const char* CStr() const;
    CExoString AsUpperCase() const;

    inline bool IsEmpty() const {
        return m_sString == 0 || m_sString[0] == '\0';
    }
};

struct CObjectTagEntry {
    unsigned int m_nHash;
    unsigned int m_nObjectId;
    CExoString m_sTag;
};

extern unsigned int ComputeTagHash(const char* pString, int nLength);

class CServerObjectTagMap {
public:
    unsigned char m_pad00[0x14C];
    CObjectTagEntry** m_ppEntries;
    unsigned int m_nNumEntries;
    unsigned int m_nAllocEntries;

    void AddObjectTag(CExoString* pTag, unsigned int nObjectId, unsigned int nGrowSize);
};

void CServerObjectTagMap::AddObjectTag(CExoString* pTag, unsigned int nObjectId, unsigned int nGrowSize) {
    CExoString sUpperTag = pTag->AsUpperCase();

    if (sUpperTag.IsEmpty() || nObjectId == 0xFFFFFFFF || nGrowSize == 0) {
        return;
    }

    if (m_nNumEntries == m_nAllocEntries) {
        m_nAllocEntries += nGrowSize;
        CObjectTagEntry** ppNew = new CObjectTagEntry*[m_nAllocEntries];
        memset(ppNew + m_nNumEntries, 0, (m_nAllocEntries - m_nNumEntries) * sizeof(CObjectTagEntry*));
        memcpy(ppNew, m_ppEntries, m_nNumEntries * sizeof(CObjectTagEntry*));
        delete[] m_ppEntries;
        m_ppEntries = ppNew;
    }

    CObjectTagEntry* pEntry = new CObjectTagEntry;
    pEntry->m_sTag = sUpperTag;
    pEntry->m_nObjectId = nObjectId;
    pEntry->m_nHash = ComputeTagHash(sUpperTag.CStr(), -1);

    unsigned int nIndex = m_nNumEntries;
    while (nIndex > 0) {
        if (pEntry->m_nHash < m_ppEntries[nIndex - 1]->m_nHash) {
            m_ppEntries[nIndex] = m_ppEntries[nIndex - 1];
            nIndex--;
        } else {
            if (pEntry->m_nHash <= m_ppEntries[nIndex - 1]->m_nHash) {
                pEntry->m_nHash++;
                while (nIndex < m_nNumEntries &&
                       m_ppEntries[nIndex + 1] != 0 &&
                       pEntry->m_nHash == m_ppEntries[nIndex + 1]->m_nHash) {
                    m_ppEntries[nIndex] = m_ppEntries[nIndex + 1];
                    pEntry->m_nHash++;
                    nIndex++;
                }
            }
            break;
        }
    }

    m_ppEntries[nIndex] = pEntry;
    m_nNumEntries++;
}
