// Function: je_ai_00476710
// Address:  0x00476710 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:08:28.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476710
/*
 * Notes:
 * Purpose: intrusive free-list push in the AI 00476710 (27 bytes) — recycles node n onto the owner's free list: stamps n->link (+0x4) to null as the new list terminator, chains the previous head into n->payload (+0x8), decrements the live-allocation counter at +0xc with add-imm, and installs n as the new head at +0x8. The same node slot therefore carries both the next-pointer and the recycled payload link, a classic Troika/BioWare pool recycle where the two list roles are written in the order link-clear, payload-stitch, count-decrement, head-swap. ABI: __thiscall (this in ECX) with one stack argument (node pointer) and ret 0x4; no return value, EAX holds the arg as an incidental scratch, EDX the stale head — callers must not rely on either. Invariants: n must not already be on the free list (pushing twice creates a cycle); count tracks outstanding allocations and is allowed to go negative only under the pool's signed accounting. Codegen notes (MSVC .NET 2003 /O2): writing the four statements in target memory order keeps the emitted stream byte-identical — mov eax,[esp+4] arg materialization first, immediate zero store, then the head load into edx feeding [eax+8], the add-imm count decrement interleaved before the final head store, plain ret 4.
 */

#include "je_common.h"
struct Node {
    uint8_t hdr[0x4];
    struct Node* link;   // +0x4
    void* payload;       // +0x8
};
struct FreeList {
    uint8_t hdr[0x8];
    Node* head;          // +0x8
    int32_t count;       // +0xc
    void recycle(Node* n);
};
void FreeList::recycle(Node* n) {
    n->link = 0;
    n->payload = head;
    count = count - 1;
    head = n;
}
