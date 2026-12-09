// Function: je_crt_004bdc40
// Address:  0x004bdc40 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:37:23.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bdc40
/*
 * Notes:
 * CCreatureObject::TryQueueCombatAction validates creature control, status flags, dialog/cutscene state, and area combat eligibility before forwarding `nActionArg` to the creature's combat AI.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): polymorphic `CCreatureObject*` with:
 *   - vtable `+0x28` (slot 10): `IsPlayerControlled()`
 *   - vtable `+0x7C` (slot 31): `GetAreaInfo()` returning `CAreaInfo*` (with `int m_bCombatEnabled` at `+0xA8`)
 *   - `+0x524`: `int m_bCanRespond`
 *   - `+0x620`: `CCombatAI* m_pCombatAI`
 *   - `+0x65C`: `int m_bInDialog`
 *   - `+0x660`: `int m_bInCutscene`
 *   - `+0x668`: `int m_bForceAllow`
 *   - `+0x678`: embedded `CStateFlags m_StateFlags`
 * - `nActionArg` (stack arg 1): 32-bit action descriptor forwarded to `m_pCombatAI->QueueAction`.
 * 
 * Algorithm and Side Effects:
 * 1. If `IsPlayerControlled()` is true and `m_bForceAllow == 0`, returns `0` immediately.
 * 2. If `m_StateFlags.HasFlag(9)` or `m_StateFlags.HasFlag(8)` is set, or `m_bCanRespond == 0`, returns `0`.
 * 3. If `m_bForceAllow != 0`, or all of `m_bInDialog == 0`, `m_bInCutscene == 0`, `GetAreaInfo() != 0`, and `GetAreaInfo()->m_bCombatEnabled != 0` hold, calls `m_pCombatAI->QueueAction(nActionArg)` and returns `1`; otherwise returns `0`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` emits the first early-return before lazily pushing `edi` to hold `&m_StateFlags`, reuses `eax == 0` from `HasFlag(8)` as the comparison operand for `m_bCanRespond`, `m_bInDialog`, and `m_bInCutscene`, and invokes virtual `GetAreaInfo()` twice without CSE caching.
 */

#include "je_common.h"

struct CAreaInfo {
    uint8_t m_pad00[0xA8];
    int m_bCombatEnabled;
};

struct CStateFlags {
    int HasFlag(int nFlag);
};

struct CCombatAI {
    void QueueAction(int nActionArg);
};

struct CCreatureObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsPlayerControlled(); // +0x28
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CAreaInfo* GetAreaInfo(); // +0x7C

    uint8_t m_pad04[0x520];
    int m_bCanRespond;        // +0x524
    uint8_t m_pad528[0xF8];
    CCombatAI* m_pCombatAI;   // +0x620
    uint8_t m_pad624[0x38];
    int m_bInDialog;          // +0x65C
    int m_bInCutscene;        // +0x660
    uint8_t m_pad664[0x04];
    int m_bForceAllow;        // +0x668
    uint8_t m_pad66C[0x0C];
    CStateFlags m_StateFlags; // +0x678

    int TryQueueCombatAction(int nActionArg);
};

int CCreatureObject::TryQueueCombatAction(int nActionArg) {
    if (IsPlayerControlled() && !m_bForceAllow) {
        return 0;
    }

    if (m_StateFlags.HasFlag(9) || m_StateFlags.HasFlag(8)) {
        return 0;
    }

    if (m_bCanRespond == 0) {
        return 0;
    }

    if ((m_bInDialog == 0 && m_bInCutscene == 0 && GetAreaInfo() != 0 && GetAreaInfo()->m_bCombatEnabled != 0) ||
        m_bForceAllow != 0) {
        m_pCombatAI->QueueAction(nActionArg);
        return 1;
    }

    return 0;
}
