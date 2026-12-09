// Function: je_crt_00437d00
// Address:  0x00437d00 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:56:04.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437d00
/*
 * Notes:
 * Resets a creature's combat/movement state controller (`CCombatMoveState::ResetState`), clearing pending animation overrides, nine internal state fields, status effect `0x2d`, and speed/rate overrides.
 * 
 * Subsystem & Key Offsets:
 * - `__thiscall void CCombatMoveState::ResetState()` (`Engine_Runtime_CRT.cpp`), invoked by multiple combat state transitions (`0x00438930`, `0x00438eb0`, `0x00439750`, `0x0043b3d0`, `0x0043b760`, `0x0043ba20`).
 * - Fields on `this`: `+0x04` `CCreatureObject* m_pOwner`, `+0xb4/+0xb8`, `+0xd8`, `+0xe8/+0xec` active state flags, `+0xf0`, `+0xf4` `int m_nActiveAction`, `+0xf8/+0xfc/+0x100`.
 * - `CCreatureObject` exposes virtual `GetModelController()` at vtable `+0x7c` (slot 31), `CSubMoveController* m_pSubController` at `+0x358`, and `int m_bOverrideActive` at `+0x668`.
 * - `g_pGameApp` (`0x0076c924`) holds `CGameWorldState* m_pWorld` at `+0xa0`, with `uint32_t m_nPauseCounter` at `+0x1ec`.
 * 
 * Algorithm & Side Effects:
 * 1. Queries `m_pOwner->GetModelController()->GetActiveAnimState()` (`0x004d95a0`). If the state is neither `0` nor `0x20`, either `m_bFlagEC` or `m_bFlagE8` is non-zero, and `g_pGameApp->m_pWorld->m_nPauseCounter <= 0`, calls `ClearActiveAnimState()` (`0x004daa30`).
 * 2. Zeroes the nine state fields (`+0xd8`, `+0xec`, `+0xe8`, `+0xb4`, `+0xb8`, `+0xf0`, `+0xf8`, `+0xfc`, `+0x100`).
 * 3. If `m_nActiveAction >= 0` or `m_pOwner->HasStatusFlag(0x2d)` (`0x004b81f0`), invokes `m_pOwner->ClearStatusEffect(0x2d, 0, -1, 2.0f)` (`0x004be030`), then sets `m_nActiveAction = -1`.
 * 4. If `m_pOwner->m_bOverrideActive != 0`, clears it to `0` and calls `m_pOwner->m_pSubController->SetOverrideRate(-1.0f)` (`0x00440730`).
 * 
 * Compiler Codegen Notes:
 * - Declaring `m_nPauseCounter` as `uint32_t` with `<= 0` emits `cmp [edx+0x1ec], edi; ja`, and MSVC 7.1 hoists `cmp [esi+0xf4], edi` ahead of the nine zero stores (`mov` preserves EFLAGS), producing a 60/60 exact match.
 */

#include "je_common.h"

struct CModelController {
    int GetActiveAnimState();
    void ClearActiveAnimState();
};

struct CSubMoveController {
    void SetOverrideRate(float fRate);
};

struct CCreatureObject {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual CModelController* GetModelController();

    uint8_t m_pad004[0x354];
    CSubMoveController* m_pSubController;
    uint8_t m_pad35c[0x30c];
    int m_bOverrideActive;

    int HasStatusFlag(int nFlagId);
    void ClearStatusEffect(int nFlagId, int nParam1, int nParam2, float fDuration);
};

struct CGameWorldState {
    uint8_t m_pad000[0x1ec];
    uint32_t m_nPauseCounter;
};

struct CGameAppState {
    uint8_t m_pad00[0xa0];
    CGameWorldState* m_pWorld;
};

extern CGameAppState* g_pGameApp;

struct CCombatMoveState {
    uint8_t m_pad00[0x4];
    CCreatureObject* m_pOwner;
    uint8_t m_pad08[0xac];
    int m_nFieldB4;
    int m_nFieldB8;
    uint8_t m_padBC[0x1c];
    int m_nFieldD8;
    uint8_t m_padDC[0xc];
    int m_bFlagE8;
    int m_bFlagEC;
    int m_nFieldF0;
    int m_nActiveAction;
    int m_nFieldF8;
    int m_nFieldFC;
    int m_nField100;

    void ResetState();
};

void CCombatMoveState::ResetState() {
    int nAnimState = m_pOwner->GetModelController()->GetActiveAnimState();
    if (nAnimState != 0 && nAnimState != 0x20 && (m_bFlagEC != 0 || m_bFlagE8 != 0) && g_pGameApp->m_pWorld->m_nPauseCounter <= 0) {
        m_pOwner->GetModelController()->ClearActiveAnimState();
    }

    m_nFieldD8 = 0;
    m_bFlagEC = 0;
    m_bFlagE8 = 0;
    m_nFieldB4 = 0;
    m_nFieldB8 = 0;
    m_nFieldF0 = 0;
    m_nFieldF8 = 0;
    m_nFieldFC = 0;
    m_nField100 = 0;

    if (m_nActiveAction >= 0 || m_pOwner->HasStatusFlag(0x2d)) {
        m_pOwner->ClearStatusEffect(0x2d, 0, -1, 2.0f);
    }

    m_nActiveAction = -1;

    if (m_pOwner->m_bOverrideActive != 0) {
        m_pOwner->m_bOverrideActive = 0;
        m_pOwner->m_pSubController->SetOverrideRate(-1.0f);
    }
}
