// Function: je_game_00423cc0
// Address:  0x00423cc0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:07.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423cc0
/*
 * Notes:
 * Purpose: Looks up an indexed entry (stride 0xBC / 188 bytes) in the manager object at this+0x0c, resolves its sub-object at +0x0c, invokes __thiscall helper je_crt_0046a570(arg1), and returns the 32-bit field at offset +0x88 of the returned result (or 0 if invalid). Struct offsets: GameLogic+0x0c = Manager*; Manager+0x4c = Entry* m_pEntries, Manager+0x50 = uint32_t m_nCount; sizeof(Entry) = 0xBC (188 bytes) with InnerObj* at +0x00; InnerObj+0x0c = SubObj*; InnerResult+0x88 = uint32_t return value. ABI/codegen rationale: __thiscall with two 4-byte stack arguments (ret 0x8). Separate inlined HasEntry() and GetEntry() helpers explain the duplicate unsigned bounds check (cmp ecx,[edx+0x50]; jae) alongside CSE reuse of eax = 188*idx and the esi spill for cmp [eax+esi],0. Calling an inline GetSub() getter forces mov eax,[eax+0xc] before pushing arg1 and moving eax into ecx. Edge cases: returns 0 when arg2 >= m_nCount or m_pEntries[arg2].m_pObj == NULL; assumes m_pManager, m_pSub, and je_crt_0046a570's return pointer are non-null.
 */

#include "je_common.h"

struct InnerResult {
    uint8_t pad[0x88];
    uint32_t m_value;
};

struct SubObj {
    InnerResult* je_crt_0046a570(uint32_t arg);
};

struct InnerObj {
    uint8_t pad[0x0c];
    SubObj* m_pSub;
    SubObj* GetSub() const { return m_pSub; }
};

struct Entry {
    InnerObj* m_pObj;
    uint8_t pad[0xBC - 4];
};

struct Manager {
    uint8_t pad[0x4c];
    Entry* m_pEntries;
    uint32_t m_nCount;

    bool HasEntry(uint32_t idx) const {
        return idx < m_nCount && m_pEntries[idx].m_pObj != 0;
    }

    InnerObj* GetEntry(uint32_t idx) const {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pObj;
        }
        return 0;
    }
};

struct GameLogic {
    uint8_t pad[0x0c];
    Manager* m_pManager;

    uint32_t sub_00423cc0(uint32_t arg1, uint32_t arg2);
};

uint32_t GameLogic::sub_00423cc0(uint32_t arg1, uint32_t arg2) {
    if (m_pManager->HasEntry(arg2)) {
        return m_pManager->GetEntry(arg2)->GetSub()->je_crt_0046a570(arg1)->m_value;
    }
    return 0;
}
