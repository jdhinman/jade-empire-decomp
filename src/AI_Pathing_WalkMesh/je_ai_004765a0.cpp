// Function: je_ai_004765a0
// Address:  0x004765a0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:09.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004765a0
/*
 * Notes:
 * ItemList::RemoveByKey unlinks the first node whose +0xc field equals the caller key and decrements the live count at +4. It does not free the node; callers such as 0x00477b90 own node lifetime. An empty list returns immediately without saving esi. A head match rewrites the head pointer; a later match stitches prev->next to match->next. The search walks +8 until null. InsertSorted at 0x00476530 uses the same 16-byte Item layout, with +0xc initialised to -1 by the node constructor. Changing the key offset or freeing inside this routine would desynchronise every walk-mesh bookkeeping list that currently treats unlink and destroy as separate steps.
 */

struct Item {
    unsigned short w0;
    unsigned short w2;
    int n4;
    Item* pNext;
    int nC;
};

struct ItemList {
    Item* pHead;
    int nCount;
    void RemoveByKey(int key);
};

void ItemList::RemoveByKey(int key)
{
    Item* n = pHead;
    if (n == 0)
        return;
    if (n->nC != key) {
        Item* prev = n;
        n = n->pNext;
        while (n != 0) {
            if (n->nC == key) {
                prev->pNext = n->pNext;
                nCount = nCount - 1;
                return;
            }
            prev = n;
            n = n->pNext;
        }
        return;
    }
    pHead = n->pNext;
    nCount = nCount - 1;
}
