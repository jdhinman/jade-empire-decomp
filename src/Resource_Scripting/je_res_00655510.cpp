// Function: je_res_00655510
// Address:  0x00655510 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:14:36.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655510
/*
 * Notes:
 * CResourceTable::FindEntryByName (VA 0x00655510, 95 bytes, Resource_Scripting.cpp) performs a linear search over a CExoLinkedList embedded at offset +0x34 of the owning resource table, returning the first non-null entry whose CExoString field at offset +0x2C equals the requested name, or NULL if no match is found.
 * 
 * Parameters and object layout:
 * - this (ECX): CResourceTable* instance containing a CExoLinkedList (m_lEntries) at offset +0x34 (head node pointer at +0x34).
 * - sName ([esp+0x4] on entry, callee-cleaned via ret 0x4): const CExoString& target name to match against each entry's m_sName (+0x2C).
 * - Return value (EAX): matching CResourceListEntry*, or NULL if the list is empty or no entry matches.
 * 
 * Algorithm and side effects:
 * 1. Reads the head node pointer pPos = m_lEntries.m_pHead (+0x34).
 * 2. If pPos is non-null, calls CExoLinkedList::GetAtPos(pPos) (VA 0x00654b90) to fetch the initial entry pointer.
 * 3. Loops while pPos != NULL: if pEntry is non-null and pEntry->m_sName == sName (VA 0x00654780), immediately returns pEntry. Otherwise advances via pEntry = m_lEntries.GetNext(pPos) (VA 0x00654bc0), which updates pPos in place through a reference parameter.
 * 4. Returns NULL when traversal reaches the end of the list.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Structuring the traversal inside if (pPos != 0) { ... } return 0; (rather than an early if (pPos == 0) return 0;) prevents MSVC from shrink-wrapping the ebx/esi saves, placing all callee-saved pushes at the prologue and branching both null-head and end-of-list exits to a single shared zero-return epilogue.
 * - Because &pPos is passed to GetNext(pPos), pPos is address-taken in a 4-byte stack slot (push ecx; [esp+0xc]) and re-tested after GetAtPos(pPos) at the while header.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const CExoString& sOther) const;
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

struct CResourceListEntry {
    unsigned char m_pad00[0x2c];
    CExoString m_sName;
};

class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    unsigned int m_nCount;

    CResourceListEntry* GetAtPos(CExoLinkedListNode* pPosition);
    CResourceListEntry* GetNext(CExoLinkedListNode*& pPosition);
};

class CResourceTable {
public:
    unsigned char m_pad00[0x34];
    CExoLinkedList m_lEntries;

    CResourceListEntry* FindEntryByName(const CExoString& sName);
};

CResourceListEntry* CResourceTable::FindEntryByName(const CExoString& sName)
{
    CExoLinkedListNode* pPos = m_lEntries.m_pHead;
    if (pPos != 0) {
        CResourceListEntry* pEntry = m_lEntries.GetAtPos(pPos);
        while (pPos != 0) {
            if (pEntry != 0 && pEntry->m_sName == sName) {
                return pEntry;
            }
            pEntry = m_lEntries.GetNext(pPos);
        }
    }
    return 0;
}
