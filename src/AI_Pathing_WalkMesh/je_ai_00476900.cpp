// Function: je_ai_00476900
// Address:  0x00476900 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:15:36.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476900
/*
 * Notes:
 * List-splice helper used by the AI walkmesh pathing code. Data layout recovered from the target: a container block is 16 bytes with the first node at +0x0, an element counter at +0x4, the forward link used for insertion at +0x8 and a second counter at +0xC; a node has an unused dword at +0x0, a back link at +0x4, the chain link at +0x8 and an extra dword at +0xC. The __thiscall member (ret 0x4) receives a pointer to a two-slot array of container pointers and empties slot 0 and then slot 1 into the container stored at this+0x0. For each node it advances the source head to node->next (+0x8) and decrements the source counter, clears node->prev (+0x4), links node in front of the destination's +0x8 pointer, decrements the destination +0xC counter and finally publishes node at the destination +0x8 slot. Because each node is inserted at the front, the destination order is the reverse of the source order. Counters are signed and this routine happily goes negative if the bookkeeping was already off, so a mod that manually manipulates these lists must keep both the +0x4 and +0xC counters in step with the actual chain length or later logic that tests them will misbehave. The pair argument is read again from the stack for the second list, which is why the second loop starts with a reload of the argument pointer rather than reusing the first list pointer in a register.
 */

struct Node {
    void*   pUnk0;   // +0x0
    Node*   pPrev;   // +0x4
    Node*   pNext;   // +0x8
    int     nExtra;  // +0xC
};

struct List {
    Node*   pHead;   // +0x0
    int     nCount;  // +0x4
    Node*   pTail;   // +0x8
    int     nUnkC;   // +0xC

    Node* TakeHead() {
        Node* n = pHead;
        if (n) {
            Node* nx = n->pNext;
            --nCount;
            pHead = nx;
        }
        return n;
    }

    void AddFront(Node* n) {
        n->pPrev = 0;
        n->pNext = pTail;
        --nUnkC;
        pTail = n;
    }
};

struct SrcPair {
    List* pA;   // +0x0
    List* pB;   // +0x4
};

class C {
public:
    List* m_pDst;   // +0x0
    void MoveAll(SrcPair* p);
};

void C::MoveAll(SrcPair* p)
{
    List* src = p->pA;
    while (src->pHead)
        m_pDst->AddFront(src->TakeHead());

    src = p->pB;
    while (src->pHead)
        m_pDst->AddFront(src->TakeHead());
}
