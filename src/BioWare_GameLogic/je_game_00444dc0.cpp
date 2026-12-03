// Function: je_game_00444dc0
// Address:  0x00444dc0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:10.163Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444dc0
/*
 * Notes:
 * Purpose: Looks up an indexed entry in a game logic manager table, retrieves its inner sub-object, queries a sub-record via je_crt_0046a570(arg1), and returns the 32-bit value at offset 0x80 (or 0 if out of bounds or null). Struct offsets: GameLogic+0xc holds Manager*; Manager+0x4c holds ArrayElem* (stride 0xbc = 188 bytes) and Manager+0x50 holds uint32_t count; ArrayElem+0x0 holds EntryData*; EntryData+0xc holds InnerObj*; SubObj+0x80 holds the returned uint32_t field. ABI/codegen: __thiscall with two stack arguments (ret 0x8). Bounds check (idx < count && arr[idx].ptr != 0) leaves edx and ecx live, forcing MSVC to spill esi for arr[idx].ptr comparison and enabling CSE of idx*188 into the inlined Manager::GetEntry(idx) lookup. Inlining EntryData::GetInner() stages InnerObj* in eax before pushing arg1 and moving eax to ecx. Edge cases: returns 0 when idx >= count or entry pointer is null; assumes EntryData* and returned SubObj* are non-null when entry is present.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad[0x80];
    uint32_t field_80;
};

struct InnerObj {
    SubObj* je_crt_0046a570(uint32_t arg1);
};

struct EntryData {
    uint8_t pad[0xc];
    InnerObj* inner;
    InnerObj* GetInner() { return inner; }
};

struct ArrayElem {
    EntryData* ptr;
    uint8_t pad[0xbc - 4];
};

struct Manager {
    uint8_t pad[0x4c];
    ArrayElem* arr;
    uint32_t count;

    EntryData* GetEntry(uint32_t idx) {
        if (idx < count) {
            return arr[idx].ptr;
        }
        return 0;
    }
};

class GameLogic {
public:
    uint8_t pad[0xc];
    Manager* mgr;

    uint32_t sub_00444dc0(uint32_t arg1, uint32_t idx);
};

uint32_t GameLogic::sub_00444dc0(uint32_t arg1, uint32_t idx) {
    if (idx < mgr->count && mgr->arr[idx].ptr != 0) {
        return mgr->GetEntry(idx)->GetInner()->je_crt_0046a570(arg1)->field_80;
    }
    return 0;
}
