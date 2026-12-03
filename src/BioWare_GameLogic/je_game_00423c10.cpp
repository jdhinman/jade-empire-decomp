// Function: je_game_00423c10
// Address:  0x00423c10 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:57.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423c10
/*
 * Notes:
 * Purpose: Retrieves a float property at offset +0x74 of a sub-object looked up from a manager table entry indexed by arg2 and keyed by arg1. Struct offsets: GameLogic+0x0c holds Manager*; Manager+0x4c holds Entry* (stride 0xbc = 188 bytes, where Entry+0x00 is Elem*) and Manager+0x50 holds the uint32_t entry count; Elem+0x0c holds Inner*; Lookup(arg1) (sub_0046a570) returns SubObj*, whose float field sits at +0x74. ABI & codegen rationale: __thiscall member taking two 32-bit stack arguments (ret 0x8) returning an x87 float in ST(0). Calling an inline bounds-checked getter GetElem(idx) twice, first in `if (m_pMgr->GetElem(arg2))` and again when binding `Inner* pInner = m_pMgr->GetElem(arg2)->m_pInner`, preserves the redundant unsigned bounds check (`cmp/jae`), the `push esi/pop esi` register spill across the first null check, the `jmp/xor eax,eax` ternary merge before reading `[eax+0xc]`, and loading `pInner` into `eax` before pushing `arg1` and moving `eax` to `ecx`. Edge cases: if `arg2 >= m_nCount` or `m_pEntries[arg2].m_pElem == 0`, returns 0.0f cleanly without calling sub_0046a570; `m_pMgr`, `m_pInner`, and the return value of `sub_0046a570` are assumed non-null when reached.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad_00[0x74];
    float m_fValue;
};

struct Inner {
    SubObj* Lookup(uint32_t id);
};

struct Elem {
    uint8_t pad_00[0x0c];
    Inner* m_pInner;
};

struct Entry {
    Elem* m_pElem;
    uint32_t m_pad[46];
};

struct Manager {
    uint8_t pad_00[0x4c];
    Entry* m_pEntries;
    uint32_t m_nCount;

    Elem* GetElem(uint32_t idx) {
        return (idx < m_nCount) ? m_pEntries[idx].m_pElem : 0;
    }
};

class GameLogic {
public:
    uint8_t pad_00[0x0c];
    Manager* m_pMgr;

    float sub_00423c10(uint32_t arg1, uint32_t arg2);
};

float GameLogic::sub_00423c10(uint32_t arg1, uint32_t arg2) {
    if (m_pMgr->GetElem(arg2)) {
        Inner* pInner = m_pMgr->GetElem(arg2)->m_pInner;
        return pInner->Lookup(arg1)->m_fValue;
    }
    return 0.0f;
}
