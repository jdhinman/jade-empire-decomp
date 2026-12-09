// Function: je_ui_0052c8d0
// Address:  0x0052c8d0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:55:29.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c8d0
/*
 * Notes:
 * Handles stepping backward (previous item) in a circular GUI carousel panel, wrapping the selected index modulo the carousel item count and initiating a negative-direction spin animation.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI menu/carousel panel (`CGuiCarouselPanel::OnStepPreviousAction`, twin of `OnStepNextAction` at `0x0052c9a0`). Guards against input lock and opposite-direction motion, updates the active item control and selection index, and stops spinning if overlay panel 7 is open.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiCarouselPanel*` containing:
 *   - `+0x00`: vtable (`+0x08` virtual `SetControlActive(void*, int)`)
 *   - `+0x28`: `IParentGuiOwner* m_pOwner` (vtable `+0x00` `GetGuiManager()`)
 *   - `+0xd4`: `int m_nCurrentIndex`
 *   - `+0xd8`: `int m_nSpinVelocityBits` (`0x3e000000` positive, `0xbe000000` negative, `0` stopped)
 *   - `+0xdc`: `int m_nSpinElapsed` (reset to `0`)
 *   - `+0xe0`: `int m_bInputLocked`
 * - `nUnused` (`int`), `nActionId` (`int`).
 * - File-scope `static int g_nCarouselItemCount = 9` (`0x75b650`), `g_aCarouselItems[]` (`0x75b680`, stride `0x30`), `g_pCarouselState` (`0x7ef160`, `+0x08` busy flag).
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if `m_bInputLocked != 0` or `m_nSpinVelocityBits == 0x3e000000`.
 * 2. If `(nActionId == 1 || nActionId == (int)&g_kRepeatActionId)` and `!g_pCarouselState->m_bTransitionBusy`: decrements `m_nCurrentIndex` modulo `g_nCarouselItemCount`, deactivates the item's control, calls `SelectCarouselItem` (`0x52c360`), zeroes `m_nSpinElapsed`, sets `m_nSpinVelocityBits = 0xbe000000`, and calls `RefreshCarouselVisuals()` (`0x52c310`). Otherwise clears `m_nSpinVelocityBits = 0`.
 * 3. Queries `m_pOwner->GetGuiManager()->FindPanelById(7)` (`0x55d9f0`); if open, resets `m_nSpinVelocityBits = 0`.
 * 
 * Edge Cases & Invariants:
 * - Modulo arithmetic adds `g_nCarouselItemCount` before taking `%` so decrementing from index `0` wraps cleanly to `g_nCarouselItemCount - 1`.
 * 
 * Compiler Codegen:
 * Declaring `g_nCarouselItemCount` as file-scope `static int = 9` matches MSVC 7.1's scheduling of `mov edx, [esi+0xd4]` before `mov ecx, [0x75b650]`, and caching `pGui = m_pOwner->GetGuiManager()` ensures `push 7` follows the virtual getter call.
 */

extern int g_kRepeatActionId;
static int g_nCarouselItemCount = 9;

struct SCarouselItemDesc {
    void* m_pControl;
    unsigned char m_pad04[0x2c];
};

extern SCarouselItemDesc g_aCarouselItems[];

struct SCarouselGlobalState {
    unsigned char m_pad00[0x8];
    int m_bTransitionBusy;
};

extern SCarouselGlobalState* g_pCarouselState;

class CInGameGuiManager {
public:
    void* FindPanelById(int nPanelId);
};

struct IParentGuiOwner {
    virtual CInGameGuiManager* GetGuiManager() = 0;
};

class CGuiCarouselPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void SetControlActive(void* pControl, int bActive);

    unsigned char m_pad04[0x24];
    IParentGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xa8];
    int m_nCurrentIndex;
    int m_nSpinVelocityBits;
    int m_nSpinElapsed;
    int m_bInputLocked;

    void RefreshCarouselVisuals();
    void SelectCarouselItem(int nIndex);
    void OnStepPreviousAction(int nUnused, int nActionId);
};

void CGuiCarouselPanel::OnStepPreviousAction(int nUnused, int nActionId) {
    if (m_bInputLocked != 0 || m_nSpinVelocityBits == 0x3e000000) {
        return;
    }

    if ((nActionId == 1 || nActionId == (int)&g_kRepeatActionId) &&
        g_pCarouselState->m_bTransitionBusy == 0) {
        m_nCurrentIndex = (m_nCurrentIndex - 1 + g_nCarouselItemCount) % g_nCarouselItemCount;
        SetControlActive(g_aCarouselItems[m_nCurrentIndex].m_pControl, 0);
        SelectCarouselItem(m_nCurrentIndex);
        m_nSpinElapsed = 0;
        m_nSpinVelocityBits = (int)0xbe000000;
        RefreshCarouselVisuals();
    } else {
        m_nSpinVelocityBits = 0;
    }

    CInGameGuiManager* pGui = m_pOwner->GetGuiManager();
    if (pGui->FindPanelById(7)) {
        m_nSpinVelocityBits = 0;
    }
}
