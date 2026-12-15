// Function: je_game_00448bd0
// Address:  0x00448bd0 (621 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:42:38.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448bd0
/*
 * Notes:
 * Subsystem & Role:
 * `CCombatInputHandler::ProcessInputQueue()` (VA `0x00448bd0`, 621 bytes, `BioWare_GameLogic.cpp`, called by `0x0044a8d0`) drains the 7-slot buffered press and release combat input queues, updates held-button bitflags, dismisses tutorial `0x18` on button `0`, and dispatches press/release/button callbacks to the player's combat input controller.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, `CCombatInputHandler*`):
 *   - `+0x00`: `unsigned int m_nActiveFlags` — bitmask of currently held combat inputs (`0x1` for button `0x11`, `0x10` for button `0`, `0x100` for button `0xe`).
 *   - `+0x04`: `int m_bDirty` — cleared to `0` at the end of each queue pass.
 *   - `+0x14`: `unsigned int m_nAllowedMask` — per-action enable mask (`0x1` gates button `0x11`, `0x2` gates button `0xe`, `0x4` gates button `0`).
 *   - `+0x18`: `int m_bPendingRelease` — when non-zero, allows state `3` events in `m_aPressEvents` to trigger the button `0` handling path, then resets to `0`.
 *   - `+0x24`: `SInputEvent m_aPressEvents[7]` (8 bytes each: `int m_nState`, `int m_nButton`; empty sentinel `9999` / `0x270f`).
 *   - `+0x5c`: `SInputEvent m_aReleaseEvents[7]` (same layout; `m_nButton` at `+0x60` = `+0x28 + 0x38`).
 *   - `+0x94`: `CPlayerController* m_pOwner` (holding `CCombatInput* m_pCombatInput` at `+0x0c`).
 * - Global `g_pAppManager` (`0x0076c924`): `m_bInputBlocked` at `+0x48`, `m_pObjectArray` at `+0xa0`, `m_pUIManager` at `+0xb4`.
 * 
 * Algorithm & Edge Cases:
 * 1. Queries `pPlayer = g_pAppManager->m_pObjectArray->GetPlayerCreature()` (`0x00424700`), `nAnimState = pPlayer->GetAnimationState()` (`0x004b7e90`), and `nActionType = pPlayer->GetActionType()` (vtable `+0x11c`, slot 71). Sets `bIgnoreBlock = (nActionType == 0x4c && (nAnimState == 0xc2 || nAnimState == 0xc3 || nAnimState == 0xc4))`.
 * 2. Loops while any slot `0..6` in `m_aReleaseEvents` or `m_aPressEvents` has `m_nButton != 9999`.
 * 3. Press pass: if `bBlocked != 0`, clears all 7 `m_aPressEvents` slots to `9999`. Otherwise processes state `1` events (buttons `0xe`, `0x11`, and `0`) and state `3` events when `m_bPendingRelease != 0` (button `0` only), dismissing tutorial `0x18` (`0x0055d9f0` / `0x005613a0`) on button `0`, ORing into `m_nActiveFlags`, and calling `OnButtonsPressed(nPressFlags, 0)` (`0x0044cb00`) if non-zero.
 * 4. Release pass: processes state `2` events for buttons `0`, `0xe`, and `0x11`, always notifies `OnButtonEvent(m_nButton)` (`0x0044b5e0`), resets each slot to `9999`, and calls `OnButtonsReleased(nReleaseFlags, 0)` (`0x0044c3c0`) if non-zero. Resets `nPressFlags = 0` and `m_bDirty = 0`.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2 /G7):
 * - Declaring `nPressFlags = 0` outside the `while` loop and resetting it at the bottom reproduces `L10: xor ebx, ebx` and `L198..L199: xor ebx, ebx; mov [esi+4], ebx`.
 * - Unrolling `ClearPressEvents()` frees `ebp` for the 7-iteration countdown loops (`sub ebp, 1; jne`), eliminating stack spills (`sub esp, 8`).
 * - Direct `m_aPressEvents[i].m_nState` reads with `switch (m_aPressEvents[i].m_nButton)` anchor `edi` at `esi+0x24` and match all 201 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

class CGameCreature {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual int GetActionType();

    int GetAnimationState();
};

class CGameObjectArray {
public:
    CGameCreature* GetPlayerCreature();
};

class CUIManager {
public:
    int IsTutorialActive(int nTutorialId);
    void DismissTutorial(int nTutorialId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x48];
    int m_bInputBlocked;
    unsigned char m_pad4c[0x54];
    CGameObjectArray* m_pObjectArray;
    unsigned char m_padA4[0x10];
    CUIManager* m_pUIManager;
};

extern CAppManager* g_pAppManager;

class CCombatInput {
public:
    void OnButtonsPressed(unsigned int nFlags, int nParam);
    void OnButtonsReleased(unsigned int nFlags, int nParam);
    void OnButtonEvent(int nButton);
};

class CPlayerController {
public:
    unsigned char m_pad00[0x0c];
    CCombatInput* m_pCombatInput;
};

struct SInputEvent {
    int m_nState;
    int m_nButton;
};

class CCombatInputHandler {
public:
    unsigned int m_nActiveFlags;
    int m_bDirty;
    unsigned char m_pad08[0x0c];
    unsigned int m_nAllowedMask;
    int m_bPendingRelease;
    unsigned char m_pad1c[0x08];
    SInputEvent m_aPressEvents[7];
    SInputEvent m_aReleaseEvents[7];
    CPlayerController* m_pOwner;

    bool HasPendingEvents() const {
        for (int i = 0; i < 7; ++i) {
            if (m_aReleaseEvents[i].m_nButton != 9999 || m_aPressEvents[i].m_nButton != 9999) {
                return true;
            }
        }
        return false;
    }

    void ClearPressEvents() {
        m_aPressEvents[0].m_nState = 9999;
        m_aPressEvents[0].m_nButton = 9999;
        m_aPressEvents[1].m_nState = 9999;
        m_aPressEvents[1].m_nButton = 9999;
        m_aPressEvents[2].m_nState = 9999;
        m_aPressEvents[2].m_nButton = 9999;
        m_aPressEvents[3].m_nState = 9999;
        m_aPressEvents[3].m_nButton = 9999;
        m_aPressEvents[4].m_nState = 9999;
        m_aPressEvents[4].m_nButton = 9999;
        m_aPressEvents[5].m_nState = 9999;
        m_aPressEvents[5].m_nButton = 9999;
        m_aPressEvents[6].m_nState = 9999;
        m_aPressEvents[6].m_nButton = 9999;
    }

    void ProcessInputQueue();
};

void CCombatInputHandler::ProcessInputQueue() {
    int bBlocked = g_pAppManager->m_bInputBlocked;
    unsigned int nPressFlags = 0;
    CGameCreature* pPlayer = g_pAppManager->m_pObjectArray->GetPlayerCreature();
    int nAnimState = pPlayer->GetAnimationState();
    int nActionType = pPlayer->GetActionType();
    bool bIgnoreBlock = (nActionType == 0x4c && (nAnimState == 0xc2 || nAnimState == 0xc3 || nAnimState == 0xc4));

    while (HasPendingEvents()) {
        if (bBlocked != 0) {
            ClearPressEvents();
        } else {
            for (int i = 0; i < 7; ++i) {
                if (m_aPressEvents[i].m_nState == 1) {
                    switch (m_aPressEvents[i].m_nButton) {
                    case 0xe:
                        if ((m_nAllowedMask & 2) && !(nPressFlags & 0x100)) {
                            nPressFlags |= 0x100;
                        }
                        break;
                    case 0x11:
                        if ((m_nAllowedMask & 1) && !(nPressFlags & 0x1)) {
                            nPressFlags |= 0x1;
                        }
                        break;
                    }
                }
                if (m_aPressEvents[i].m_nState == 1 || (m_bPendingRelease != 0 && m_aPressEvents[i].m_nState == 3)) {
                    m_bPendingRelease = 0;
                    if (m_aPressEvents[i].m_nButton == 0) {
                        if (g_pAppManager->m_pUIManager->IsTutorialActive(0x18)) {
                            g_pAppManager->m_pUIManager->DismissTutorial(0x18);
                        }
                        if ((m_nAllowedMask & 4) && !bIgnoreBlock && !(nPressFlags & 0x10)) {
                            nPressFlags |= 0x10;
                        }
                    }
                }
                m_aPressEvents[i].m_nState = 9999;
                m_aPressEvents[i].m_nButton = 9999;
            }
        }
        m_nActiveFlags |= nPressFlags;
        if (nPressFlags != 0) {
            m_pOwner->m_pCombatInput->OnButtonsPressed(nPressFlags, 0);
        }

        unsigned int nReleaseFlags = 0;
        for (int i = 0; i < 7; ++i) {
            if (m_aReleaseEvents[i].m_nState == 2) {
                switch (m_aReleaseEvents[i].m_nButton) {
                case 0:
                    if (g_pAppManager->m_pUIManager->IsTutorialActive(0x18)) {
                        g_pAppManager->m_pUIManager->DismissTutorial(0x18);
                    }
                    if (m_nAllowedMask & 4) {
                        if (!bIgnoreBlock) {
                            if ((nReleaseFlags & 0x10) || !(m_nActiveFlags & 0x10)) {
                                break;
                            }
                            nReleaseFlags |= 0x10;
                            m_nActiveFlags &= ~0x10;
                        }
                        m_nActiveFlags &= ~0x10;
                    }
                    break;
                case 0xe:
                    if ((m_nAllowedMask & 2) && !(nReleaseFlags & 0x100) && (m_nActiveFlags & 0x100)) {
                        nReleaseFlags |= 0x100;
                        m_nActiveFlags &= ~0x100;
                    }
                    break;
                case 0x11:
                    if ((m_nAllowedMask & 1) && !(nReleaseFlags & 0x1) && (m_nActiveFlags & 0x1)) {
                        nReleaseFlags |= 0x1;
                        m_nActiveFlags &= ~0x1;
                    }
                    break;
                }
            }
            m_pOwner->m_pCombatInput->OnButtonEvent(m_aReleaseEvents[i].m_nButton);
            m_aReleaseEvents[i].m_nState = 9999;
            m_aReleaseEvents[i].m_nButton = 9999;
        }
        if (nReleaseFlags != 0) {
            m_pOwner->m_pCombatInput->OnButtonsReleased(nReleaseFlags, 0);
        }
        nPressFlags = 0;
        m_bDirty = 0;
    }
}
