// Function: je_crt_004e0bc0
// Address:  0x004e0bc0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:29:04.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0bc0
/*
 * Notes:
 * Purpose: removes every entry carrying a given tag from an owner's entry list (Engine_Runtime_CRT.cpp; called from je_game_004cc1b0 and je_game_004ef6f0). Layout: owner+0x10 is a BioWare array list {count +0x10, allocated +0x14, data +0x18}; each entry's tag is at entry+0x18. Behaviour quirk that must be preserved: the loop re-reads count every iteration (Remove shrinks the list) but still increments i after a removal, so when two matching entries are adjacent the second one shifts into slot i and is skipped. A single call therefore does not guarantee all matches are gone; callers that need that must loop until nothing is removed, or a mod can fix it by not incrementing after a removal (this changes game behaviour). The bounds checks can only fire if Remove does something unexpected, such as removing more than one element.
 * 
 * Project-wide lesson, together with sub_00516e30, sub_005df2d0 and sub_0065fc80: every Jade near-miss blamed on a missing /G7 flag (cmp [mem],0, cmp reg,[mem], add reg,1 instead of inc) has turned out to come from the source structure: explicit comparisons, hand-written array-cookie checks, and embedded container members with their own inline accessors. Before blaming flags, model the BioWare containers (arraylist.h) as real member objects with their own methods.
 */

#include "je_common.h"

struct AssertHandler {
    void Report(int32_t line, const char* file, int32_t extra);
};

struct AssertContext {
    uint32_t m_fields00[2];
    AssertHandler* m_handler;
};

extern AssertContext* g_assertContext;

struct TaggedEntry {
    uint32_t m_fields00[6];
    uint32_t m_tag;
};

struct TaggedEntryList {
    int32_t m_count;
    int32_t m_allocated;
    TaggedEntry** m_data;

    TaggedEntry*& operator[](int32_t index)
    {
        if (index < 0 || index >= m_count) {
            g_assertContext->m_handler->Report(0x72b, "arraylist.h", 0);
        }
        return m_data[index];
    }
};

struct TaggedEntryOwner {
    uint32_t m_fields00[4];
    TaggedEntryList m_entries;

    void Remove(TaggedEntry* entry);
    void RemoveByTag(uint32_t tag);
};

void TaggedEntryOwner::RemoveByTag(uint32_t tag)
{
    if (m_entries.m_count > 0) {
        for (int32_t i = 0; i < m_entries.m_count; i++) {
            if (m_entries[i]->m_tag == tag) {
                Remove(m_entries[i]);
            }
        }
    }
}
