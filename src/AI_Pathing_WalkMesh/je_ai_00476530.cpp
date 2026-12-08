// Function: je_ai_00476530
// Address:  0x00476530 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:28:30.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476530
/*
 * Notes:
 * ItemList::InsertSorted (AI_Pathing_WalkMesh.cpp, VA 0x476530, 109 bytes) is the ordered insert of a walk-mesh bookkeeping list. Item layout: +0x0 and +0x2 are two unsigned short fields whose 16-bit sum is the sort key (the addition is done in 16 bits with dx, so the key wraps mod 65536, then movzx zero-extends it for an int comparison that uses jle); +0x4 is an int payload; +0x8 is the next pointer; +0xC is an int sentinel that the out-of-line constructor at 0x476510 sets to -1. ItemList layout: +0x0 head pointer, +0x4 node counter, incremented on every insert regardless of outcome. Semantics: when the list is empty or the force-front flag (second argument, stack) is non-zero, the node is linked in front of the old head (s->pNext = head; head = s). Otherwise the list is scanned from the head and the node is spliced in after the first node whose key is smaller, i.e. before the first node whose key is >= the new key, which keeps the list ascending; if every node has a smaller key the node is appended with a null next pointer. Two exit blocks exist because the head case stores through ECX still holding 'this' (mov [ecx],esi) while the splice case stores through ECX holding the previous node (mov [ecx+0x8],esi); both share the leading store to the new node's next pointer, which is why the target has two 'ret 0x8' epilogues. Calling convention: __thiscall member, this in ECX, two stack arguments consumed by the callee (ret 0x8). Callers je_ai_004770d0 and je_game_00477b90 rely on the return-less void signature.
 */

#include "je_common.h"

struct Item {
    unsigned short w0;    // +0x0
    unsigned short w2;    // +0x2
    int            n4;    // +0x4
    Item*          pNext; // +0x8
    int            nC;    // +0xC
};

struct ItemList {
    Item* pHead;   // +0x0
    int   nCount;  // +0x4

    void InsertSorted(Item* s, int bFront);
};

void ItemList::InsertSorted(Item* s, int bFront)
{
    Item* n = pHead;
    ++nCount;
    if (n != 0 && bFront == 0) {
        unsigned short key = s->w2 + s->w0;
        if (key > n->w2 + n->w0) {
            Item* prev = n;
            n = n->pNext;
            while (n != 0) {
                if (key <= n->w2 + n->w0)
                    break;
                prev = n;
                n = n->pNext;
            }
            s->pNext = n;
            prev->pNext = s;
            return;
        }
    }
    s->pNext = n;
    pHead = s;
}
