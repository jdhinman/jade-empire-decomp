// Function: je_crt_0057d780
// Address:  0x0057d780 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:14:30.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057d780
/*
 * Notes:
 * CGuiHudStatusPanel::UpdatePlayerMeters refreshes the four primary HUD resource gauges (health, primary chi, secondary chi, and focus) from the currently controlled player creature.
 * 
 * Parameters & Key Offsets:
 * - Global `g_pClientApp` holds a pointer to the active world/game manager (`CClientWorldManager*`) at offset `+0xa0`, whose `GetActivePlayer()` returns the controlled `CPlayerCreature*` (or null when no player entity exists).
 * - On `CPlayerCreature`, virtual slot 56 (`vtable+0xe0`) queries current health (`GetCurrentHealth`) and virtual slot 57 (`vtable+0xe4`) queries current chi (`GetCurrentChi`). Current focus is stored directly as a 32-bit `float` at `+0x488` (`m_fCurrentFocus`), and a nonzero flag at `+0x1230` (`m_nBonusFocusFlag`) indicates an active +1 integer focus display bonus.
 * - On `CGuiHudStatusPanel` (`this` in `ECX`), four embedded `0x22c`-byte `CGuiStatMeter` controls sit contiguously starting at `+0xa84`: health (`+0xa84`), primary chi (`+0xcb0`), secondary chi (`+0xedc`), and focus (`+0x1108`).
 * 
 * Algorithm & Side Effects:
 * - If `GetActivePlayer()` returns null, the method exits immediately without touching any meter.
 * - Otherwise it queries health and chi via virtual dispatch, truncates `m_fCurrentFocus` to an integer, increments the truncated focus count by 1 when `m_nBonusFocusFlag != 0`, and pushes the updated integer values into all four `CGuiStatMeter::SetCurrentValue` calls (passing chi to both chi meters).
 * 
 * Compiler Codegen:
 * - Under MSVC 7.1 `/O2 /G7`, the `(int)m_fCurrentFocus` conversion lowers inline to `fld / fnstcw / or ah, 0xc / fldcw / fistp / fldcw` using the 8-byte local stack frame (`sub esp, 0x8`), interleaving the `m_nBonusFocusFlag` comparison before the `je` branch that conditionally executes `add DWORD PTR [esp+0x14], 0x1`.
 */

#include "je_common.h"

class CPlayerCreature {
public:
    virtual ~CPlayerCreature();
    virtual void OnInitialize();
    virtual void OnShutdown();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnSerialize();
    virtual void OnDeserialize();
    virtual void OnReset();
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void OnEnterArea();
    virtual void OnExitArea();
    virtual void OnSpawn();
    virtual void OnDespawn();
    virtual void OnHit();
    virtual void OnDamage();
    virtual void OnHeal();
    virtual void OnDeath();
    virtual void OnRevive();
    virtual void OnCombatStart();
    virtual void OnCombatEnd();
    virtual void OnAttack();
    virtual void OnDefend();
    virtual void OnBlock();
    virtual void OnEvade();
    virtual void OnStun();
    virtual void OnKnockdown();
    virtual void OnRecover();
    virtual void OnCastStyle();
    virtual void OnSwitchStyle();
    virtual void OnUseItem();
    virtual void OnEquipItem();
    virtual void OnUnequipItem();
    virtual void OnGainExperience();
    virtual void OnLevelUp();
    virtual void OnAlignmentShift();
    virtual void OnDialogueStart();
    virtual void OnDialogueEnd();
    virtual void OnQuestUpdate();
    virtual void OnTriggerEnter();
    virtual void OnTriggerExit();
    virtual void OnInteract();
    virtual void OnMoveStart();
    virtual void OnMoveStop();
    virtual void OnRunToggle();
    virtual void OnTargetAcquired();
    virtual void OnTargetLost();
    virtual void OnFocusEnter();
    virtual void OnFocusExit();
    virtual void OnChiHealStart();
    virtual void OnChiHealEnd();
    virtual void OnHarmonicCombo();
    virtual void OnTransformStart();
    virtual void OnTransformEnd();
    virtual int GetCurrentHealth();
    virtual int GetCurrentChi();

    unsigned char m_padBase[0x484];
    float m_fCurrentFocus;
    unsigned char m_padMiddle[0xda4];
    int m_nBonusFocusFlag;
};

class CClientWorldManager {
public:
    CPlayerCreature* GetActivePlayer();
};

class CClientApp {
public:
    unsigned char m_padHead[0xa0];
    CClientWorldManager* m_pWorldManager;
};

extern CClientApp* g_pClientApp;

class CGuiStatMeter {
public:
    void SetCurrentValue(int nValue);
    unsigned char m_aData[0x22c];
};

class CGuiHudStatusPanel {
public:
    void UpdatePlayerMeters();

    unsigned char m_padHeader[0xa84];
    CGuiStatMeter m_HealthMeter;
    CGuiStatMeter m_PrimaryChiMeter;
    CGuiStatMeter m_SecondaryChiMeter;
    CGuiStatMeter m_FocusMeter;
};

void CGuiHudStatusPanel::UpdatePlayerMeters() {
    CPlayerCreature* pPlayer = g_pClientApp->m_pWorldManager->GetActivePlayer();
    if (pPlayer != 0) {
        int nHealth = pPlayer->GetCurrentHealth();
        int nChi = pPlayer->GetCurrentChi();
        int nFocus = (int)pPlayer->m_fCurrentFocus;
        if (pPlayer->m_nBonusFocusFlag != 0) {
            nFocus += 1;
        }
        m_HealthMeter.SetCurrentValue(nHealth);
        m_PrimaryChiMeter.SetCurrentValue(nChi);
        m_SecondaryChiMeter.SetCurrentValue(nChi);
        m_FocusMeter.SetCurrentValue(nFocus);
    }
}
