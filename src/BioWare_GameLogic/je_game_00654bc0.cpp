// Function: je_game_00654bc0
// Address:  0x00654bc0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:47:14.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654bc0
/*
 * Notes:
 * CExoLinkedListInternal::GetNext(CExoLinkedListNode*& pPosition) advances a doubly-linked list iterator node to its successor and returns the stored element pointer (`exolinkedlist.cpp`, line 239).
 * 
 * Parameters and data structures:
 * - Implicit `this` (`ECX`): unused by the body; `ECX` is immediately repurposed to hold `pPosition` (`[esp+0x4]`, reference/pointer to a `CExoLinkedListNode*`).
 * - `CExoLinkedListNode`: 12-byte node layout `{ CExoLinkedListNode* pPrev (+0x0); CExoLinkedListNode* pNext (+0x4); void* pObject (+0x8); }`.
 * - Global `g_pExoBase` (`0x76c588`): holds `m_pExoDebug` at `+0x8`, used for assertion reporting (`0x5a3290`).
 * 
 * Algorithm and edge cases:
 * 1. If `*pPosition == NULL`, logs an assertion via `g_pExoBase->m_pExoDebug->Assert(239, ".\\exolinkedlist.cpp", "CExoLinkedList::GetNext() Position paramter is NULL")` and returns `NULL`.
 * 2. Loads `pNext = (*pPosition)->pNext` (`[eax+0x4]`).
 * 3. If `pNext == NULL`, writes `NULL` back through `pPosition` and returns `NULL` (already `0` in `EAX`).
 * 4. Otherwise updates `*pPosition = pNext` and returns `pNext->pObject` (`[eax+0x8]`).
 * 
 * Codegen notes:
 * MSVC .NET 2003 (`/O2`) keeps `pPosition` in `ECX` and the node pointer in `EAX`, omitting a stack frame and emitting three inline `ret 0x4` epilogues with zero register spills.
 */

struct CExoLinkedListNode
{
    CExoLinkedListNode* pPrev;
    CExoLinkedListNode* pNext;
    void* pObject;
};

struct CExoDebug
{
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase
{
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoLinkedListInternal
{
public:
    void* GetNext(CExoLinkedListNode*& pPosition);
};

void* CExoLinkedListInternal::GetNext(CExoLinkedListNode*& pPosition)
{
    if (!pPosition)
    {
        g_pExoBase->m_pExoDebug->Assert(239, ".\\exolinkedlist.cpp", "CExoLinkedList::GetNext() Position paramter is NULL");
        return 0;
    }

    CExoLinkedListNode* pNext = pPosition->pNext;
    if (!pNext)
    {
        pPosition = 0;
        return 0;
    }

    pPosition = pNext;
    return pNext->pObject;
}
