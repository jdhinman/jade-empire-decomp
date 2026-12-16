// Function: je_game_006825c0
// Address:  0x006825c0 (725 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:18:07.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006825c0
/*
 * Notes:
 * Subsystem & Purpose: CMiniGame::HandleInputEvent(const CActionTrigger** ppTriggers) (VA 0x006825c0, 725 bytes, BioWare_GameLogic.cpp) dispatches per-frame controller/keyboard input for the Jade Empire Dragonfly flyer/shooter minigame, handling pause/exit menu transitions and iterating over active player ships to apply movement, screen-bounds clamping, primary/auto-fire/secondary/special weapon firing, and weapon cycling.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX, preserved in ESI; 1 stack arg ppTriggers at [esp+4], callee cleans 4 bytes via ret 0x4; local frame 0x18 bytes for Vector3 vPos and SetPosition return temporary; returns void). Uses EBX as loop index i, EDI as strength-reduced byte offset i * 0x298 (initialized via xor edi, edi at function entry and reused as constant 0 across paused-state checks), and EBP for ppTriggers/m_pWeaponDefs.
 * 
 * Struct Layout & Callees:
 * - CMiniGame: +0x440 int m_nPlayerShipCount; +0x444 CMGPlayerShip* m_pPlayerShips (stride 0x298 bytes); +0x20DBC CMGWeaponDef* m_pWeaponDefs (stride 0x84, +0x54 m_bAutoFire); +0x2AAE1 uint8_t m_bFreeFlight (disables clamping and combat actions during intro/outro flight); +0x2AC14 CMiniGameHud* m_pHud.
 * - CMGPlayerShip (0x298 bytes): vtable +0x08 IsAlive(), +0x28 HandleInputEvent(), +0x30 FirePrimary(), +0x34 FireSecondary(), +0x38 TriggerSpecial(); +0x04 m_nShipType (1/2/4 player-controlled); +0x0C m_nClampRadius; +0x10 CAurNode* m_pSceneNode (vtable +0x9C SetPosition); +0xF4 m_nWeaponSlot; +0x118 CMGWeaponInventory (GetWeaponIndex at je_game_00687f30); +0x18C CResRef m_sSecondaryResRef.
 * - CActionTrigger offsets: +0x00 Fire (1=pressed, 3=held), +0x1C AltFire, +0x54 PrevWeapon, +0x70 Pause, +0xA8 NextWeapon, +0xC4 Special, +0xFC Exit.
 * - Callees: CGuiManager::GetPanel(0x3D) (je_crt_0055d9f0), OpenMenu(8, 0) (je_crt_005653b0), CMGPlayerShip::GetPosition (je_game_00685c00), CMiniGame::ClampToScreen (je_game_00681f10), CResRef::CompareNotEqual (je_res_00654f00), CycleWeapon (je_game_00689400 / je_game_00591170).
 * 
 * Edge Cases & Invariants: While g_pApp->m_bPaused is nonzero, only exit (hides panel 0x3D and opens menu 8) and unpause are processed. During active play, ships with type == 2 bypass the IsAlive() guard; null trigger slots skip cleanly; m_bFreeFlight still moves the ship but skips clamping and weapons.
 * 
 * MSVC .NET 2003 Codegen Notes: Wrapping the gameplay loop in `if (!g_pApp->m_bPaused)` after the early-returning `if (g_pApp->m_bPaused)` block lets MSVC 7.1 (/O2 /G7) elide the redundant branch with zero extra instructions while shifting the loop preheader state so all 14 `m_pPlayerShips[i]` SIB operands emit `[reg+edi*1]` (base=reloaded pointer, index=strength-reduced offset) rather than `[edi+reg*1]`, achieving a 212/212 (100%) full-TU match.
 */

#include "je_common.h"

struct CGuiPanel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void SetVisible(int bVisible) = 0;
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
    void OpenMenu(int nMenuId, int nParam);
};

struct CAppManager {
    unsigned char m_pad00[0x3c];
    int m_bPaused;
    int m_bPauseRequested;
    int m_bPauseToggled;
    unsigned char m_pad48[0x6c];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    void RequestPause(int bPause) {
        m_bPauseRequested = bPause;
        m_bPauseToggled = 1;
    }
};

extern CAppManager* g_pApp;

struct CMiniGameResRef {
    char m_resRef[16];
    int CompareNotEqual(const char* szOther);
};

extern CMiniGameResRef g_sSpecialWeaponResRef;

struct CActionTrigger {
    int m_nFireState;
    unsigned char m_pad04[0x18];
    int m_nAltFireState;
    unsigned char m_pad20[0x34];
    int m_nPrevWeapon;
    unsigned char m_pad58[0x18];
    int m_nPauseButton;
    unsigned char m_pad74[0x34];
    int m_nNextWeapon;
    unsigned char m_padAC[0x18];
    int m_nSpecialState;
    unsigned char m_padC8[0x34];
    int m_nExitButton;
};

struct CAurNode {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual Vector3 SetPosition(Vector3 vPos) = 0;
};

struct CMGWeaponInventory {
    unsigned char m_pad00[0x18];
    int GetWeaponIndex(int nSlot, int nType);
};

struct CMGPlayerShip {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual bool IsAlive() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void HandleInputEvent(const CActionTrigger* pTrigger) = 0;
    virtual void VFunc2C() = 0;
    virtual void FirePrimary() = 0;
    virtual void FireSecondary() = 0;
    virtual void TriggerSpecial() = 0;

    int m_nShipType;
    int m_nField08;
    int m_nClampRadius;
    CAurNode* m_pSceneNode;
    unsigned char m_pad14[0xe0];
    int m_nWeaponSlot;
    unsigned char m_padF8[0x20];
    CMGWeaponInventory m_weaponInventory;
    unsigned char m_pad130[0x5c];
    CMiniGameResRef m_sSecondaryResRef;
    unsigned char m_pad19C[0xfc];

    Vector3 GetPosition();
    void CycleWeapon(int nDelta);
    void SetPosition(const Vector3& vPos) {
        m_pSceneNode->SetPosition(vPos);
    }
    bool IsPlayerControlled() {
        return m_nShipType == 1 || m_nShipType == 2 || m_nShipType == 4;
    }
};

struct CMGWeaponDef {
    unsigned char m_pad00[0x54];
    int m_bAutoFire;
    unsigned char m_pad58[0x2c];
};

struct CMiniGameHud {
    void CycleWeapon(int nDelta);
};

class CMiniGame {
public:
    unsigned char m_pad00[0x440];
    int m_nPlayerShipCount;
    CMGPlayerShip* m_pPlayerShips;
    unsigned char m_pad448[0x20974];
    CMGWeaponDef* m_pWeaponDefs;
    unsigned char m_pad20DC0[0x9d21];
    unsigned char m_bFreeFlight;
    unsigned char m_pad2AAE2[0x132];
    CMiniGameHud* m_pHud;

    void ClampToScreen(Vector3* pPos, int nClampRadius);
    void HandleInputEvent(const CActionTrigger** ppTriggers);
};

void CMiniGame::HandleInputEvent(const CActionTrigger** ppTriggers) {
    if (g_pApp->m_bPaused) {
        if (ppTriggers[0]->m_nExitButton == 1) {
            CGuiPanel* pPanel = g_pApp->GetGuiManager()->GetPanel(0x3d);
            pPanel->SetVisible(0);
            g_pApp->GetGuiManager()->OpenMenu(8, 0);
            return;
        }
        if (ppTriggers[0]->m_nPauseButton == 1) {
            g_pApp->RequestPause(0);
            return;
        }
        return;
    }

    if (!g_pApp->m_bPaused) {
        for (int i = 0; i < m_nPlayerShipCount; i++) {
            if (!(m_pPlayerShips[i].IsPlayerControlled() && m_pPlayerShips[i].m_nShipType == 2)) {
                if (!m_pPlayerShips[i].IsAlive()) {
                    continue;
                }
            }

            if (ppTriggers[i] == 0) {
                continue;
            }

            m_pPlayerShips[i].HandleInputEvent(ppTriggers[i]);

            Vector3 vPos = m_pPlayerShips[i].GetPosition();
            if (!m_bFreeFlight) {
                ClampToScreen(&vPos, m_pPlayerShips[i].m_nClampRadius);
            }
            m_pPlayerShips[i].SetPosition(vPos);

            if (m_bFreeFlight) {
                continue;
            }

            if (ppTriggers[i]->m_nFireState == 1) {
                m_pPlayerShips[i].FirePrimary();
            }

            if (ppTriggers[i]->m_nFireState == 3) {
                CMGWeaponDef* pWeapons = m_pWeaponDefs;
                int nWeaponIdx = m_pPlayerShips[i].m_weaponInventory.GetWeaponIndex(m_pPlayerShips[i].m_nWeaponSlot, 0);
                if (pWeapons[nWeaponIdx].m_bAutoFire != 0) {
                    m_pPlayerShips[i].FirePrimary();
                }
            }

            if (ppTriggers[i]->m_nAltFireState == 1) {
                if (g_sSpecialWeaponResRef.CompareNotEqual("") && m_pPlayerShips[0].m_sSecondaryResRef.CompareNotEqual("")) {
                    m_pPlayerShips[i].FireSecondary();
                }
            }

            if (ppTriggers[i]->m_nSpecialState == 1) {
                m_pPlayerShips[i].TriggerSpecial();
            }

            if (ppTriggers[i]->m_nPrevWeapon == 1) {
                m_pPlayerShips[i].CycleWeapon(-1);
                if (m_pHud != 0) {
                    m_pHud->CycleWeapon(-1);
                }
            }

            if (ppTriggers[i]->m_nNextWeapon == 1) {
                m_pPlayerShips[i].CycleWeapon(1);
                if (m_pHud != 0) {
                    m_pHud->CycleWeapon(1);
                }
            }

            if (ppTriggers[i]->m_nPauseButton == 1) {
                if (g_pApp->m_bPaused != 0) {
                    g_pApp->RequestPause(0);
                } else {
                    g_pApp->RequestPause(1);
                }
            }

            if (ppTriggers[i]->m_nExitButton == 1) {
                g_pApp->GetGuiManager()->OpenMenu(8, 0);
            }
        }
    }
}
