// Function: je_game_004d81f0
// Address:  0x004d81f0 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:12:56.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d81f0
/*
 * Notes:
 * CGameCharacter::UpdateComponents advances a character's per-tick sub-components using the current world clock and synchronizes its saved position state when physics updates are active.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): `CGameCharacter*` exposing virtual slots `+0x5C` (`IsPositionSyncEnabled`), `+0x74` (`GetPositionState`), `+0x80` (`GetEffectComponent`), `+0x84` (`GetInventoryComponent`), `+0x90` (`HasActivePhysics`), and `+0xA0` (`UpdatePhysics`).
 * - `g_pGameApp->m_pTimeMgr` (+0xCC): `CTimeManager*` queried via `GetWorldTime(&nDay, &nTime)`.
 * - `CPositionState`: holds `Vector3 m_vCurrent` at `+0x04` and `Vector3 m_vSaved` at `+0x1C`.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes two local `uint32_t` stack variables (`nDay`, `nTime`) to zero and fills them via `g_pGameApp->m_pTimeMgr->GetWorldTime(&nDay, &nTime)`.
 * 2. If `GetEffectComponent()` is non-null, re-fetches it and calls `Update(nDay, nTime)`.
 * 3. If `GetInventoryComponent()` is non-null, re-fetches it and calls `Update()`.
 * 4. If `HasActivePhysics()` returns non-zero, calls `UpdatePhysics()`, and if `IsPositionSyncEnabled()` is also non-zero, copies `m_vCurrent` (+0x04) to `m_vSaved` (+0x1C) on the `CPositionState` returned by `GetPositionState()`.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 allocates an 8-byte stack frame for `(nDay, nTime)`, zeroes both from a shared `xor eax, eax`, preserves `this` in `esi`, and lowers the 12-byte `Vector3` struct assignment to three consecutive 32-bit `mov` pairs using `lea ecx, [eax+0x4]` and `add eax, 0x1c`.
 */

#include "je_common.h"

struct CTimeManager {
    void GetWorldTime(uint32_t* pOutDay, uint32_t* pOutTime);
};

struct CGameApp {
    uint8_t m_pad00[0xCC];
    CTimeManager* m_pTimeMgr; // +0xCC
};

extern CGameApp* g_pGameApp;

struct CEffectComponent {
    void Update(uint32_t nDay, uint32_t nTime);
};

struct CInventoryComponent {
    void Update();
};

struct CPositionState {
    uint32_t m_nPad00;
    Vector3 m_vCurrent;     // +0x04
    uint8_t m_pad10[0xC];
    Vector3 m_vSaved;       // +0x1C
};

struct CGameCharacter {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual int IsPositionSyncEnabled();    // +0x5C (slot 23)
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28();
    virtual CPositionState* GetPositionState(); // +0x74 (slot 29)
    virtual void V30(); virtual void V31();
    virtual CEffectComponent* GetEffectComponent();       // +0x80 (slot 32)
    virtual CInventoryComponent* GetInventoryComponent(); // +0x84 (slot 33)
    virtual void V34(); virtual void V35();
    virtual int HasActivePhysics();         // +0x90 (slot 36)
    virtual void V37(); virtual void V38(); virtual void V39();
    virtual void UpdatePhysics();           // +0xA0 (slot 40)

    void UpdateComponents();
};

void CGameCharacter::UpdateComponents() {
    uint32_t nDay = 0;
    uint32_t nTime = 0;
    g_pGameApp->m_pTimeMgr->GetWorldTime(&nDay, &nTime);

    if (GetEffectComponent() != 0) {
        GetEffectComponent()->Update(nDay, nTime);
    }

    if (GetInventoryComponent() != 0) {
        GetInventoryComponent()->Update();
    }

    if (HasActivePhysics() != 0) {
        UpdatePhysics();
        if (IsPositionSyncEnabled() != 0) {
            CPositionState* pPos = GetPositionState();
            pPos->m_vSaved = pPos->m_vCurrent;
        }
    }
}
