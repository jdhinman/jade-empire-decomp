// Function: je_game_006894b0
// Address:  0x006894b0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:12:02.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006894b0
/*
 * Notes:
 * Activates temporary ghost/invulnerability mode on the Dragonfly shooter mini-game player ship (`CMiniGamePlayerShip::ActivateGhostMode`), initializing duration/blink timers and triggering the `"om_MGGhost"` sound effect.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CMiniGamePlayerShip`.
 *   - `+0x010` (`m_pAudioSystem`): pointer to `CMiniGameAudioInterface*` with `PlaySoundEvent(const char*)` at virtual slot 125 (`vtable + 0x1f4`).
 *   - `+0x100` (`m_bGhostModeActive`): boolean flag set to `true` (`1`).
 *   - `+0x104` (`m_fGhostDuration`): total ghost-mode duration in seconds (`fDuration`).
 *   - `+0x108` (`m_fGhostElapsed`): elapsed ghost-mode timer reset to `0.0f`.
 *   - `+0x10c` (`m_fBlinkInterval`): phase/blink interval computed as `fDuration * 0.4545454f` (`fDuration / 2.2f`).
 *   - `+0x110` (`m_fBlinkElapsed`): elapsed blink timer reset to `0.0f`.
 *   - `+0x114` (`m_bBlinkHidden`): blink visibility toggle reset to `false` (`0`).
 * - `fDuration` (`[esp+0x4]`): requested ghost-mode duration in seconds.
 * 
 * Algorithm & Side Effects:
 * - Enables ghost mode, records `fDuration`, computes `m_fBlinkInterval = fDuration / 2.2f`, zeroes both elapsed timers and the blink toggle, and triggers `"om_MGGhost"` via `m_pAudioSystem->PlaySoundEvent`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` copies `fDuration` to `+0x104` via `eax` while multiplying on the x87 stack (`fld`/`fmul`/`fstp`), reuses `xor eax, eax` to zero `+0x108`, `+0x110`, and `+0x114`, and tail-calls `PlaySoundEvent("om_MGGhost")` by overwriting `[esp+0x4]` and jumping to `[edx+0x1f4]`.
 */

#include "je_common.h"

class CMiniGameAudioInterface {
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void Slot103() = 0;
    virtual void Slot104() = 0;
    virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual void Slot107() = 0;
    virtual void Slot108() = 0;
    virtual void Slot109() = 0;
    virtual void Slot110() = 0;
    virtual void Slot111() = 0;
    virtual void Slot112() = 0;
    virtual void Slot113() = 0;
    virtual void Slot114() = 0;
    virtual void Slot115() = 0;
    virtual void Slot116() = 0;
    virtual void Slot117() = 0;
    virtual void Slot118() = 0;
    virtual void Slot119() = 0;
    virtual void Slot120() = 0;
    virtual void Slot121() = 0;
    virtual void Slot122() = 0;
    virtual void Slot123() = 0;
    virtual void Slot124() = 0;
    virtual void PlaySoundEvent(const char* sSoundName) = 0;
};

class CMiniGamePlayerShip {
public:
    unsigned char m_pad00[0x10];
    CMiniGameAudioInterface* m_pAudioSystem; // +0x10
    unsigned char m_pad14[0xec];
    bool m_bGhostModeActive;                 // +0x100
    unsigned char m_pad101[0x3];
    float m_fGhostDuration;                  // +0x104
    float m_fGhostElapsed;                   // +0x108
    float m_fBlinkInterval;                  // +0x10c
    float m_fBlinkElapsed;                   // +0x110
    bool m_bBlinkHidden;                     // +0x114

    void ActivateGhostMode(float fDuration);
};

void CMiniGamePlayerShip::ActivateGhostMode(float fDuration) {
    m_bGhostModeActive = true;
    m_fGhostDuration = fDuration;
    m_fGhostElapsed = 0.0f;
    m_fBlinkInterval = fDuration * 0.4545454f;
    m_fBlinkElapsed = 0.0f;
    m_bBlinkHidden = false;
    m_pAudioSystem->PlaySoundEvent("om_MGGhost");
}
