// Function: je_game_0041bb90
// Address:  0x0041bb90 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:20:15.362Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041bb90
/*
 * Notes:
 * CAIPendingQueue::AddObjectEntry(uint32_t oidObject, int nParam) allocates a 12-byte pending queue entry, initializes its fields for an object-targeted entry (type 0), and appends it to the queue's `CExoLinkedList` in BioWare_GameLogic.cpp.
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CAIPendingQueue` instance, which embeds a `CExoLinkedList m_lstEntries` at offset `0x18`.
 * - `oidObject` (`[esp+0x4]`): 32-bit Aurora object ID stored at offset `0x04` of the new entry.
 * - `nParam` (`[esp+0x8]`): 32-bit integer parameter stored at offset `0x08` of the new entry.
 * - `CAIPendingEntry` (12 bytes / `0x0C`): `uint8_t m_nEntryType` at `+0x00` (with 3 bytes alignment padding), `uint32_t m_oidObject` at `+0x04`, and `int m_nParam` at `+0x08`. Its default constructor initializes `m_oidObject` from the global `g_oidObjectInvalid` (`0xFFFFFFFF`).
 * 
 * Algorithm and side effects:
 * Allocates a new `CAIPendingEntry` via `operator new(0x0C)`. After the inlined default constructor runs (guarded by the compiler's null check), sets `m_nEntryType = 0`, `m_oidObject = oidObject`, and `m_nParam = nParam`, then inserts the pointer at the tail of `m_lstEntries` via `CExoLinkedList::AddTail(pEntry)`.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), `new CAIPendingEntry` emits the standard null-guarded inline construction (`test eax, eax; je null_branch; mov ecx, ds:g_oidObjectInvalid; mov [eax+4], ecx; jmp merge; xor eax, eax`), even though `m_oidObject` is immediately overwritten after the merge. `this` is preserved in ESI across `operator new` and `AddTail`, and the function cleans 8 bytes of stack arguments (`ret 0x8`).
 */

#include "je_common.h"

extern uint32_t g_oidObjectInvalid;

struct CAIPendingEntry {
    uint8_t m_nEntryType;
    uint32_t m_oidObject;
    int m_nParam;

    CAIPendingEntry() {
        m_oidObject = g_oidObjectInvalid;
    }
};

class CExoLinkedList {
public:
    void* AddTail(void* pData);
};

class CAIPendingQueue {
public:
    uint8_t m_pad00[0x18];
    CExoLinkedList m_lstEntries;

    void AddObjectEntry(uint32_t oidObject, int nParam);
};

void CAIPendingQueue::AddObjectEntry(uint32_t oidObject, int nParam) {
    CAIPendingEntry* pEntry = new CAIPendingEntry;
    pEntry->m_nEntryType = 0;
    pEntry->m_oidObject = oidObject;
    pEntry->m_nParam = nParam;
    m_lstEntries.AddTail(pEntry);
}
