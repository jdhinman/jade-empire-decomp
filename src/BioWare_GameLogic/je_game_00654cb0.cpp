// Function: je_game_00654cb0
// Address:  0x00654cb0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:42:57.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654cb0
/*
 * Notes:
 * Reconstructed sub_00654cb0 as NodeList::PopFront, a __thiscall doubly linked list pop-front used by the BioWare game-logic translation unit. The object layout it proves is three DWORDs at this+0x0 (head), this+0x4 (tail) and this+0x8 (element count), and each node carries prev at +0x0, next at +0x4 and a 32-bit value payload at +0x8; that layout is reusable for any caller in the same TU that walks or splices these lists. Two codegen details were decisive: the empty-list path must be the fallthrough so the branch on the new head stays a forward jne into the prev-pointer clearing block, and the tail store must go through a local variable holding node->next, otherwise the compiler folds it into a literal zero and the instruction form changes. The single early-out call is a member function reached as globals->field8 and is invoked as thiscall with line 0x155 plus two string literals, matching the engine assertion sink. The free helper is a plain cdecl taking the node pointer. Nothing outside the function was changed and the match is verified at 100% in the full translation unit with the /O2 /Ob2 /GS flag set and the authentic VC7.1 compiler.
 */

struct ListNode
{
    ListNode* m_prev;
    ListNode* m_next;
    int       m_value;
};

struct NodeList
{
    ListNode* m_head;
    ListNode* m_tail;
    int       m_count;

    int PopFront();
};

struct ErrorSink
{
    void Report(int line, const char* file, const char* text);
};

struct EngineGlobals
{
    char        m_pad0[8];
    ErrorSink*  m_pErrors;
};

extern EngineGlobals* g_pEngine;

void CExoMemFree(void* p);

int NodeList::PopFront()
{
    ListNode* node = m_head;
    if (!node)
    {
        g_pEngine->m_pErrors->Report(0x155, "list.cpp", "m_head");
        return 0;
    }

    ListNode* next = node->m_next;
    int value = node->m_value;
    m_head = next;
    if (!next)
        m_tail = next;
    else
        next->m_prev = 0;
    CExoMemFree(node);
    m_count--;
    return value;
}
