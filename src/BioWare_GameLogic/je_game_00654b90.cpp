// Function: je_game_00654b90
// Address:  0x00654b90 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:51:54.176Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654b90
/*
 * Notes:
 * CExoLinkedListInternal::GetAtPos (BioWare_GameLogic.cpp / exolinkedlist.cpp:220, 47 bytes, __thiscall) retrieves the payload object pointer stored in a doubly-linked list node handle (CExoLinkedListNode*), asserting through CExoDebug if a NULL position handle is supplied.
 * 
 * Parameters & Layout:
 * - this (ECX): Unused CExoLinkedListInternal* receiver (standard BioWare Exo container internal implementation).
 * - pNode ([esp+0x4]): Pointer to a CExoLinkedListNode struct:
 *   - +0x00 (m_pPrev): Previous node pointer.
 *   - +0x04 (m_pNext): Next node pointer.
 *   - +0x08 (m_pObject): Stored element void* payload returned to the caller.
 * - Globals: g_pExoBase (0x0076c588), whose m_pExoDebug pointer at +0x08 provides the Assert(line, file, message) method (0x005a3290).
 * 
 * Behavior & Invariants:
 * If pNode is NULL, logs an assertion via g_pExoBase->m_pExoDebug->Assert(220, ".\\exolinkedlist.cpp", "CExoLinkedList::GetAtPos() Position paramter is NULL.") and returns NULL. Otherwise returns pNode->m_pObject directly without validating list membership. Widely called across AI, CRT, and game-logic container traversals.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 tests pNode in EAX and branches over the cold assert path (jne), keeping the fast path to a single mov eax, [eax+0x8]; ret 0x4 with no callee-saved registers touched.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

class CExoLinkedListInternal {
public:
    void* GetAtPos(CExoLinkedListNode* pNode);
};

void* CExoLinkedListInternal::GetAtPos(CExoLinkedListNode* pNode) {
    if (pNode == 0) {
        g_pExoBase->m_pExoDebug->Assert(220, ".\\exolinkedlist.cpp",
            "CExoLinkedList::GetAtPos() Position paramter is NULL.");
        return 0;
    }
    return pNode->m_pObject;
}
