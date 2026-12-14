// Function: je_crt_004e4360
// Address:  0x004e4360 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:54:41.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4360
/*
 * Notes:
 * Subsystem & Role:
 * Aurora action/event queue management method (`CActionQueue::RequeueIdleEntryByType`). Scans the queue's intrusive linked list for the first idle entry (`m_nState == 0`) matching the requested 16-bit type code; if found, removes it from the list, clears its active state via `SetActive(0)`, and reinserts it according to its priority byte.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `ebx`): `CActionQueue` instance.
 *   - `+0x04`: `CEntryLinkedList m_entries` (`m_pHead` at `+0x04`, `GetNext` at `0x654BC0`).
 * - `nType` (`[esp+0x18]` after pushes, cached in `bp`): 16-bit entry type filter (`ret 0x4`).
 * - `CEntryListNode`: `m_pData` (`CQueueEntry*`) resides at `+0x08`.
 * - `CQueueEntry` (`esi`):
 *   - `+0x6C`: `int m_nState` (must equal `0`).
 *   - `+0x70`: `unsigned short m_nType` (compared against `nType`).
 *   - `+0x85`: `unsigned char m_nPriority` (forwarded to `ReinsertEntry` at `0x4E3BA0`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pPos = m_entries.m_pHead` and `pEntry = m_entries.GetHead()`.
 * 2. While `pPos != NULL`:
 *    - If `pEntry->m_nType == nType && pEntry->m_nState == 0`, calls `RemoveEntry(pEntry)` (`0x4E3C90`), `pEntry->SetActive(0)` (`0x513710`), and `ReinsertEntry(pEntry->m_nPriority, pEntry)` (`0x4E3BA0`), returning `1`.
 *    - Advances via `pEntry = m_entries.GetNext(pPos)`.
 * 3. Returns `0` if no matching idle entry is found.
 * 
 * Compiler Codegen Details:
 * - Inlining `GetHead()` with `if (m_pHead == 0) return 0; return m_pHead->m_pData;` preserves the separate `test eax, eax; jne; xor esi, esi; jmp` before the `test ecx, ecx; je` loop guard.
 */

class CQueueEntry {
public:
    unsigned char m_pad00[0x6C];
    int m_nState;
    unsigned short m_nType;
    unsigned char m_pad72[0x13];
    unsigned char m_nPriority;

    void SetActive(int nActive);
};

struct CEntryListNode {
    CEntryListNode* m_pPrev;
    CEntryListNode* m_pNext;
    CQueueEntry* m_pData;
};

class CEntryLinkedList {
public:
    CEntryListNode* m_pHead;

    CQueueEntry* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pData;
    }
    CQueueEntry* GetNext(CEntryListNode*& pPos);
};

class CActionQueue {
public:
    unsigned char m_pad00[0x04];
    CEntryLinkedList m_entries;

    void RemoveEntry(CQueueEntry* pEntry);
    void ReinsertEntry(unsigned char nPriority, CQueueEntry* pEntry);
    int RequeueIdleEntryByType(unsigned short nType);
};

int CActionQueue::RequeueIdleEntryByType(unsigned short nType) {
    CEntryListNode* pPos = m_entries.m_pHead;
    CQueueEntry* pEntry = m_entries.GetHead();
    while (pPos != 0) {
        if (pEntry->m_nType == nType && pEntry->m_nState == 0) {
            RemoveEntry(pEntry);
            pEntry->SetActive(0);
            ReinsertEntry(pEntry->m_nPriority, pEntry);
            return 1;
        }
        pEntry = m_entries.GetNext(pPos);
    }
    return 0;
}
