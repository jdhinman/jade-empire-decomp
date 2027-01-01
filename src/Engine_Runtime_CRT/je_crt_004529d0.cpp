// Function: je_crt_004529d0
// Address:  0x004529d0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:43.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004529d0
/*
 * Notes:
 * This destructor tears down a CExoArrayList-style grappling entry table used by creature combat. Layout: +0x00 entry count, +0x04 allocated capacity, +0x08 pointer to the heap element array. The body first calls ClearAll with a null owner so every live grapple entry is detached and deleted, then the embedded pointer wrapper frees the array block if it is still non-null. The count and capacity fields are not cleared here, so a destroyed list must not be reused. Callers that pass a live owner into ClearAll elsewhere can still decrement AI lock counters; this destructor always passes null and therefore skips that owner path. Because the free is inlined from the member destructor, a hook on the list destructor must preserve the EH frame and the null check or a double-destroy will call free on a dangling pointer. The function is thiscall with no stack arguments and returns with a plain ret.
 */

extern void __cdecl je_free(void* ptr);

struct HeapPtr {
    void* m_p;
    ~HeapPtr() { if (m_p) je_free(m_p); }
};

class CGrappleEntryList {
public:
    int m_nNum;
    int m_nAlloc;
    HeapPtr m_pElement;
    void ClearAll(void* pOwner);
    ~CGrappleEntryList();
};

CGrappleEntryList::~CGrappleEntryList() {
    ClearAll(0);
}
