// Function: je_game_004bc760
// Address:  0x004bc760 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:09.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc760
/*
 * Notes:
 * Purpose: Evaluates whether `this` creature/actor (`ecx`) is in a valid hostile/interaction state with `other` (`[esp+4]`). It checks both actors' activity via virtual slot 37 (`vtable + 0x94`), verifies `this` does not hold exclusion states 9 or 8 in its state container at `+0x678` (`je_crt_0058b910`), checks that `other` is not flagged exempt (`je_render_0040ee80`), confirms both actors have a nonzero 32-bit combat/faction field at `+0x588`, and unconditionally queries the relation table at `+0x58c` (`je_game_0046f3a0(other, 1)`), requiring return value 2 (e.g., hostile stance).
 * 
 * Struct offsets (CGameCreature): `+0x00` vtable pointer (slot 37 at `+0x94`: `virtual int IsActive()`), `+0x588` 32-bit `m_combatFlag`, `+0x58c` embedded `CRelationTable` (`0xEC` bytes spanning `+0x58c..+0x677`), `+0x678` embedded `CStateList`.
 * 
 * ABI & Codegen rationale: `__thiscall` member function (`ecx = this`, 1 pointer argument cleaned via `ret 0x4`, returns 32-bit `int`). Storing the accumulator in `int eligible = 1` and clearing `eligible = 0` in both `if` blocks causes MSVC .NET 2003 (`/O2`) to keep the `cmp eax, 2; je` dual-epilogue branch (returning `0` on fallthrough and `ebp` on equal) instead of if-converting `if (rel == 2) return eligible; return 0;` into branchless `sub/neg/sbb/not/and`, and produces the exact register assignment (`esi = this`, `ebx = other`, `ebp = eligible`, `edi = &m_states`).
 * 
 * Edge cases: `other` is dereferenced immediately after `this->IsActive()` succeeds (callers must ensure `other != NULL` when `this` is active). Importantly, `m_relations.EvaluateRelation(other, 1)` is always invoked even when earlier eligibility checks fail, preserving any lazy-cache or side-effect behavior in `je_game_0046f3a0`.
 */

#include "je_common.h"

class CGameCreature;

struct CRelationTable {
    uint8_t m_data[0xEC];
    int EvaluateRelation(CGameCreature* other, int mode);
};

struct CStateList {
    int HasState(int stateId);
};

class CGameCreature {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual int IsActive();

    uint8_t m_pad004[0x584];
    int m_combatFlag;
    CRelationTable m_relations;
    CStateList m_states;

    int IsExempt();
    int sub_004bc760(CGameCreature* other);
};

int CGameCreature::sub_004bc760(CGameCreature* other) {
    int eligible = 1;
    if (!IsActive() ||
        !other->IsActive() ||
        m_states.HasState(9) ||
        m_states.HasState(8) ||
        other->IsExempt() ||
        !m_combatFlag ||
        !other->m_combatFlag) {
        eligible = 0;
    }
    if (m_relations.EvaluateRelation(other, 1) != 2) {
        eligible = 0;
    }
    return eligible;
}
