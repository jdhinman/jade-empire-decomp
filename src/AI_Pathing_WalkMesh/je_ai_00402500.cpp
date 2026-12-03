// Function: je_ai_00402500
// Address:  0x00402500 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:21:04.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00402500
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp __thiscall removal method (VA 0x00402500, 197 bytes, ret 0x4) on WalkMeshManager. Purpose: iterates through the intrusive/wrapper linked list of walkmesh entries embedded at offset +0x50 (`m_entries`, with head pointer at `+0x50`) and removes and frees every entry whose 32-bit identifier at `+0x0C` (`m_nKey`) equals `*pKey`. For each matching entry, it first calls `entry->Unlink()` (callee `0x00401380`), which returns an 8-byte handle/reference struct (`ObjectRef`) by value via hidden stack pointer; because `ObjectRef` defines a non-trivial destructor setting `{m_nType = 6, m_nMagic = 0xABACADAB}`, the temporary is returned via hidden stack slot (`[esp+0x18]`) and destroyed immediately before `m_entries.Remove(curPos)` (`0x00654C40`). It then executes `delete entry`, whose inlined `~WalkMeshEntry()` invokes `m_data.Cleanup()` (`0x00401C00`) on the `WalkMeshEntryData` member at `+0x14` inside an MSVC `/EHsc` try-level 0 frame (spilling `entry` to `[esp+0x14]` for unwind cleanup of `ObjectRef`), resets the base `ObjectRef` fields at `entry+0x14` and `entry+0x18` to `6` and `0xABACADAB`, and calls `operator delete` (`0x006B2306`). ABI and edge-case notes: `GetNext(&pos)` (`0x00654BC0`) advances the iterator before removal so unlinking the current list node is safe during traversal; the loop continues after a match rather than breaking, cleanly handling duplicate keys; an empty list (`[ecx+0x50] == NULL`) short-circuits directly to the SEH epilogue without pushing `ebp`/`esi`/`edi`, and `0xABACADAB` is hoisted into `ebp` across the loop.
 */

#include "je_common.h"

struct ObjectRef {
    uint32_t m_nType;
    uint32_t m_nMagic;
    ~ObjectRef() {
        m_nType = 6;
        m_nMagic = 0xabacadab;
    }
};

struct WalkMeshEntryData : public ObjectRef {
    void Cleanup();
};

struct WalkMeshEntry {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    uint32_t m_nKey;
    uint32_t m_nPad10;
    WalkMeshEntryData m_data;

    ObjectRef Unlink();
    ~WalkMeshEntry() {
        m_data.Cleanup();
    }
};

struct LinkedListNode;

struct WalkMeshEntryList {
    LinkedListNode *m_pHead;

    LinkedListNode *GetHeadPos() { return m_pHead; }
    WalkMeshEntry *GetAtPos(LinkedListNode *pos);
    void GetNext(LinkedListNode **pos);
    void Remove(LinkedListNode *pos);
};

struct WalkMeshManager {
    uint8_t m_pad00[0x50];
    WalkMeshEntryList m_entries;

    void sub_00402500(const uint32_t *pKey);
};

void WalkMeshManager::sub_00402500(const uint32_t *pKey) {
    LinkedListNode *pos = m_entries.GetHeadPos();
    while (pos != 0) {
        WalkMeshEntry *entry = m_entries.GetAtPos(pos);
        LinkedListNode *curPos = pos;
        m_entries.GetNext(&pos);
        if (entry->m_nKey == *pKey) {
            entry->Unlink();
            m_entries.Remove(curPos);
            delete entry;
        }
    }
}
