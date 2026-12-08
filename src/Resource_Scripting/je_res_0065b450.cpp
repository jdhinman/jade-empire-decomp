// Function: je_res_0065b450
// Address:  0x0065b450 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:32:43.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b450
/*
 * Notes:
 * CNameTable::Find resolves a name to a table entry. m_pHead (+0x00) is the bucket chain head, m_default (+0x04) is an embedded empty name returned for misses. Each node carries its own key (+0x00), a hash (+0x08), the stored name (+0x0c), a ref count (+0x14) and the chain link (+0x18). The second parameter is a precomputed length: callers pass 0 to have it derived from the key via Length(). Match() compares the node key against the query and returns 1 on equality. Both failure paths return the address of the embedded default, which is why they end with lea eax,[ebp+4]. The loop layout matters: a plain while/for rotates into a bottom test, but the flag-first form keeps the pointer test at the head with one unconditional jump back, exactly as the original.
 */

// Resource_Scripting: lookup of a named entry in the engine string table.

#include "je_common.h"

struct CNameKey {
    char* m_sString;        // +0x00
    uint32_t m_nLength;     // +0x04
    int Compare(const char* pszOther) const;
    int Length() const;
};

struct CNameNode {
    CNameKey m_key;         // +0x00
    int m_nHash;            // +0x08
    CNameKey m_name;        // +0x0c
    int m_nRefs;            // +0x14
    CNameNode* m_pNext;     // +0x18
    int Match(const CNameKey* pKey, int nLength) const;
};

class CNameTable {
    CNameNode* m_pHead;     // +0x00
    CNameKey m_default;     // +0x04
public:
    CNameKey* Find(const CNameKey* pKey, int nLength);
};

extern char g_sLookupName[];

CNameKey* CNameTable::Find(const CNameKey* pKey, int nLength)
{
    if (pKey->Compare(g_sLookupName))
        return &m_default;
    if (!nLength)
        nLength = pKey->Length();
    CNameNode* pNode = m_pHead;
    int found = 0;
    while (!found && pNode) {
        if (pNode->Match(pKey, nLength) == 1)
            found = 1;
        else
            pNode = pNode->m_pNext;
    }
    if (found)
        return &pNode->m_name;
    return &m_default;
}
