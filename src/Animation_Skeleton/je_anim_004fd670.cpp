// Function: je_anim_004fd670
// Address:  0x004fd670 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:12:07.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd670
/*
 * Notes:
 * Semantics: this is the slot-detach path of the animation skeleton host. It forwards the caller's mode value to the host preparation routine, then operates on a cached holder object found at host+0x1b8. A null holder means only the free-list compaction at host+0x198 runs. Otherwise the routine snapshots the holder's entry pointer (+0x00) and its entry reference/lock count (+0x24), clears both fields, and branches on the entry pointer: with a live entry it releases the slot with flag 1, flushes it, compacts the free list and returns early; with a dead entry it only records pending state by writing 1 into +0x0c when the old count was nonzero, then falls through into the shared compaction tail. Calling convention: __thiscall, this in ECX, one stack dword, ret 0x4, void return. Register roles in the original: EDI keeps this alive across all four calls, ESI holds the slot holder, EAX carries the forwarded argument and then the entry pointer, ECX carries the reference-count snapshot and is reloaded as each callee's this. Codegen details that matter when rebuilding this by hand: the entry test appears before the two clearing stores with its branch deferred behind them, which falls out naturally when the pointer is snapshotted into a local and tested after the stores; the early return inside the live-entry branch earns that branch its own duplicated epilogue while the null-holder and dead-entry paths merge into one trailing epilogue; and the free-list is addressed as a genuine member subobject so the compiler emits lea ecx,[edi+0x198] rather than an absolute load. All accessed offsets (+0x0c pending state, +0x24 lock count, +0x198 free list, +0x1b8 holder link) are laid out with plain padding arrays so they land where the shipped binary reads them. Because the holder is zeroed through two separate stores in descending order, the correct source order is the higher offset first; reversing them reorders the stores and breaks the match. This routine is what a modder would hook to observe or veto skeleton slot teardown, and the pending-state byte at +0x0c is the cheapest place to detect that a slot was dropped while still locked.
 */

struct SkeletonSlot {
    void* m_pEntry;      // +0x00
    char m_pad04[8];     // +0x04
    int m_nState;        // +0x0c
    char m_pad10[0x14];  // +0x10
    int m_nRefCount;     // +0x24

    void Release(int flag);
    void Flush();
};

struct SkeletonFreeList {
    void Compact();
};

struct SkeletonHost {
    char m_pad00[0x198];
    SkeletonFreeList m_freeList;  // +0x198
    char m_pad199[0x1f];
    SkeletonSlot* m_pSlot;        // +0x1b8

    void Prepare(int mode);
    void DetachSlot(int mode);
};

void SkeletonHost::DetachSlot(int mode) {
    Prepare(mode);
    SkeletonSlot* slot = m_pSlot;
    if (slot != 0) {
        void* entry = slot->m_pEntry;
        int refCount = slot->m_nRefCount;
        slot->m_nRefCount = 0;
        slot->m_pEntry = 0;
        if (entry != 0) {
            slot->Release(1);
            slot->Flush();
            m_freeList.Compact();
            return;
        }
        if (refCount != 0)
            slot->m_nState = 1;
    }
    m_freeList.Compact();
}
