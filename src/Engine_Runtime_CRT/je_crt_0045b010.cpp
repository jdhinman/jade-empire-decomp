// Function: je_crt_0045b010
// Address:  0x0045b010 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:33.185Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045b010
/*
 * Notes:
 * Purpose: EntryManager::sub_0045b010 is a __thiscall factory and registration method (1 stack argument, ret 0x4) that allocates a 0x5C-byte EntryItem via operator new (je_crt_006b27aa) and constructs it (je_crt_00459a30), initializes it with flag 0 (je_crt_0045ad90), copies metadata from the source descriptor around a copy/setup call (je_crt_00653700), assigns its slot index and manager tag byte, registers it in the embedded list at this+0x48 (je_crt_0049ff40), and returns the new EntryItem*. Struct layout: EntryManager stores a tag byte at +0x3C and an embedded EntryList container at +0x48 whose first dword/byte at +0x48 holds the current entry count. EntryItem (size 0x5C) stores 32-bit fields at +0x0C and +0x10 (copied from SourceInfo +0x0C before je_crt_00653700 and +0x10 after), the pre-insertion list count truncated to uint8_t at +0x56, and the manager's +0x3C byte at +0x57. ABI/codegen rationale: Under MSVC .NET 2003 /EHsc, operator new followed by an external constructor emits an fs:0x0 SEH frame with state 0 protecting the raw allocation slot (-0x10) before resetting state to -1. Storing the pointer into a scoped address-taken local right after new (while src at +0x8 is still live) reuses the dead -0x10 temp slot for the pass-by-reference list insertion without forcing the main item pointer out of esi. Edge cases: If operator new returns NULL, the constructor is skipped (yielding esi=0) and je_crt_0045ad90 is still invoked with this=NULL without a guard; additionally, storing the list count into a single byte at +0x56 wraps modulo 256 if more than 255 entries are registered.
 */

#include "je_common.h"

struct SourceInfo {
    uint8_t pad0[0x0C];
    uint32_t field0C;
    uint32_t field10;
};

struct EntryItem {
    uint8_t pad0[0x0C];
    uint32_t field0C;
    uint32_t field10;
    uint8_t pad14[0x42];
    uint8_t field56;
    uint8_t field57;
    uint8_t pad58[0x04];

    EntryItem();
    void Init(int32_t flag);
    void CopyFrom(const SourceInfo* src);
};

struct EntryList {
    int32_t count;
    void Add(EntryItem* const& item);
};

struct EntryManager {
    uint8_t pad0[0x3C];
    uint8_t field3C;
    uint8_t pad3D[0x0B];
    EntryList list;

    EntryItem* sub_0045b010(const SourceInfo* src);
};

EntryItem* EntryManager::sub_0045b010(const SourceInfo* src) {
    EntryItem* item = new EntryItem();
    {
        EntryItem* entry = item;
        item->Init(0);
        item->field0C = src->field0C;
        item->CopyFrom(src);
        item->field10 = src->field10;
        item->field56 = static_cast<uint8_t>(list.count);
        item->field57 = field3C;
        list.Add(entry);
    }
    return item;
}
