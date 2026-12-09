// Function: je_game_00687c30
// Address:  0x00687c30 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:34:33.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687c30
/*
 * Notes:
 * Updates a rising gameplay actor each frame, applying Focus/time-dilation compensation when active, advancing its vertical elevation up to a 15.0-unit ceiling, and triggering despawn once reached.
 * 
 * Subsystem & Role:
 * Part of the gameplay actor/minigame entity simulation (`CRisingEffectActor::UpdateActor`). Wraps base actor update (`0x685b00`), scales `fDeltaTime` under time dilation for faction 1 actors, and drives vertical motion and model offset updates.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRisingEffectActor*` containing:
 *   - `+0x00`: vtable (`+0x24` virtual `BeginDespawn(float)`)
 *   - `+0x04`: `int m_nState` (active when `1`, `2`, or `4`)
 *   - `+0x08`: `float m_fRiseSpeed`
 *   - `+0x10`: `IActorVisualModel* m_pVisualModel` (virtual `+0x148` `SetVerticalOffset(float, int)`)
 *   - `+0x50`: `int m_nFactionId`
 *   - `+0xd4`: `float m_fElapsedTime`
 *   - `+0xd8`: `float m_fCurrentHeight`
 * - Global `g_pGameTimeState` (`0x8885d4`): `m_bTimeDilated` at `+0x314`, `m_fTimeDilationFactor` at `+0x320`.
 * - `fDeltaTime` (`float`): frame delta time in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `UpdateBase(fDeltaTime)` (`0x685b00`).
 * 2. If `g_pGameTimeState->m_bTimeDilated != 0` and `m_nFactionId == 1`, divides `fDeltaTime` by `m_fTimeDilationFactor`.
 * 3. If `m_nState` is `1`, `2`, or `4`: increments `m_fElapsedTime += fDeltaTime`. If `m_fCurrentHeight < 15.0f`, adds `fDeltaTime * m_fRiseSpeed` to `m_fCurrentHeight` and calls `m_pVisualModel->SetVerticalOffset(m_fCurrentHeight, 1)`. Otherwise calls virtual `BeginDespawn(2.0f)`.
 * 
 * Edge Cases & Invariants:
 * - States other than `1`, `2`, and `4` skip timer and vertical-offset updates after `UpdateBase`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 updates `fDeltaTime` directly in its argument stack slot (`[esp+0x8]`), uses `fcomp 15.0f; fnstsw ax; test ah, 0x5; jp` for `< 15.0f`, and reuses `[esp+0xc]` via `fst` to pass the updated `m_fCurrentHeight` float argument.
 */

struct CGameTimeState {
    unsigned char m_pad00[0x314];
    unsigned char m_bTimeDilated;
    unsigned char m_pad315[0xb];
    float m_fTimeDilationFactor;
};

extern CGameTimeState* g_pGameTimeState;

struct IActorVisualModel {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual void VC0() = 0; virtual void VC4() = 0; virtual void VC8() = 0; virtual void VCC() = 0;
    virtual void VD0() = 0; virtual void VD4() = 0; virtual void VD8() = 0; virtual void VDC() = 0;
    virtual void VE0() = 0; virtual void VE4() = 0; virtual void VE8() = 0; virtual void VEC() = 0;
    virtual void VF0() = 0; virtual void VF4() = 0; virtual void VF8() = 0; virtual void VFC() = 0;
    virtual void V100() = 0; virtual void V104() = 0; virtual void V108() = 0; virtual void V10C() = 0;
    virtual void V110() = 0; virtual void V114() = 0; virtual void V118() = 0; virtual void V11C() = 0;
    virtual void V120() = 0; virtual void V124() = 0; virtual void V128() = 0; virtual void V12C() = 0;
    virtual void V130() = 0; virtual void V134() = 0; virtual void V138() = 0; virtual void V13C() = 0;
    virtual void V140() = 0; virtual void V144() = 0;
    virtual void SetVerticalOffset(float fOffset, int bUpdate) = 0;
};

class CRisingActorBase {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20();
    virtual void BeginDespawn(float fFadeTime);

    void UpdateBase(float fDeltaTime);
};

class CRisingEffectActor : public CRisingActorBase {
public:
    int m_nState;
    float m_fRiseSpeed;
    unsigned char m_pad0C[0x4];
    IActorVisualModel* m_pVisualModel;
    unsigned char m_pad14[0x3c];
    int m_nFactionId;
    unsigned char m_pad54[0x80];
    float m_fElapsedTime;
    float m_fCurrentHeight;

    void UpdateActor(float fDeltaTime);
};

void CRisingEffectActor::UpdateActor(float fDeltaTime) {
    UpdateBase(fDeltaTime);
    if (g_pGameTimeState->m_bTimeDilated && m_nFactionId == 1) {
        fDeltaTime /= g_pGameTimeState->m_fTimeDilationFactor;
    }

    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        m_fElapsedTime += fDeltaTime;
        if (m_fCurrentHeight < 15.0f) {
            m_fCurrentHeight += fDeltaTime * m_fRiseSpeed;
            m_pVisualModel->SetVerticalOffset(m_fCurrentHeight, 1);
        } else {
            BeginDespawn(2.0f);
        }
    }
}
