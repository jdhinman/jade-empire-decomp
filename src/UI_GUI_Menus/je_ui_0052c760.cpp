// Function: je_ui_0052c760
// Address:  0x0052c760 (343 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:17:58.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c760
/*
 * Notes:
 * Subsystem & Purpose: CPanelInGameLoop::Update(float fDeltaTime) (VA 0x0052c760, 343 bytes, UI_GUI_Menus.cpp) drives per-frame auto-repeat tab scrolling and deferred sub-page synchronization for the in-game pause/loop menu (character, styles, inventory, journal, map, party, options, etc.).
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall (this in ECX, preserved in ESI; fDeltaTime on stack [esp+4], callee cleans 4 bytes via ret 0x4; returns void). Uses IA32 x87 FPU instructions (fld/fadd/fsub/fst/fabs/fcomp + fnstsw ax).
 * 
 * Struct Layout & Callees:
 * - Base CGuiPanel: vtable slot +0x08 virtual SetActiveTab(void* pControl, int bFlag); non-virtual CGuiPanel::Update(float) (je_crt_0051c9c0).
 * - CPanelInGameLoop fields: +0x48 uint32_t m_nPanelFlags (bits [8:7] encode panel visibility/transition state compared against global uint8_t g_nHiddenPanelState); +0xD4 int m_nCurrentTabIndex (0..8); +0xD8 float m_fTriggerScrollTimer (positive >= 0.0001f for forward repeat, negative <= -0.0001f for reverse repeat); +0xDC float m_fPageSwitchDelayTimer (countdown before opening/closing the newly selected sub-page); +0xF4 int m_bUpdateLocked (early-out guard).
 * - File-scope static int g_nInGameLoopTabCount (9) and 0x30-byte stride table g_aInGameLoopTabs[] (+0x00 m_pTabControl).
 * - Callees: MoveAndShowTabName(int) (je_ui_0052c360, plays highlight sound and updates tab title StrRef) and SyncActivePage() (je_ui_0052c310, reconciles active sub-panel index).
 * 
 * Edge Cases & Invariants: If m_bUpdateLocked is nonzero, returns before updating base CGuiPanel. If bits [8:7] of m_nPanelFlags match g_nHiddenPanelState, skips timer updates. Forward and reverse scroll timers are independent sequential checks with a 0.25s repeat interval and +/-0.0001f active sentinels; reverse wrap adds g_nInGameLoopTabCount before modulo to prevent negative indices.
 * 
 * MSVC .NET 2003 Codegen Notes: Declaring g_nInGameLoopTabCount as a file-scope static int (matching sibling OnLeftTrigger at 0x0052c8d0) changes MSVC 7.1's alias/symbol ordering in the basic-block scheduler so that `mov edx, [esi+0xd4]` is emitted before `mov ecx, ds:g_nInGameLoopTabCount` prior to `lea eax, [edx+ecx*1-1]; cdq; idiv ecx`, achieving a 90/90 (100%) full-TU match.
 */

#include <math.h>

struct SInGameLoopTabDesc {
    void* m_pTabControl;
    uint32_t m_pad04[11];
};

extern uint8_t g_nHiddenPanelState;
static int g_nInGameLoopTabCount = 9;
extern SInGameLoopTabDesc g_aInGameLoopTabs[];

class CGuiPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void SetActiveTab(void* pControl, int bFlag);

    void Update(float fDeltaTime);
};

class CPanelInGameLoop : public CGuiPanel {
public:
    uint32_t m_pad04[(0x48 - 0x04) / 4];
    uint32_t m_nPanelFlags;
    uint32_t m_pad4C[(0xD4 - 0x4C) / 4];
    int m_nCurrentTabIndex;
    float m_fTriggerScrollTimer;
    float m_fPageSwitchDelayTimer;
    uint32_t m_padE0[(0xF4 - 0xE0) / 4];
    int m_bUpdateLocked;

    void SyncActivePage();
    void MoveAndShowTabName(int nTabIndex);
    void Update(float fDeltaTime);
};

void CPanelInGameLoop::Update(float fDeltaTime)
{
    if (m_bUpdateLocked != 0) {
        return;
    }

    CGuiPanel::Update(fDeltaTime);

    if (((m_nPanelFlags >> 7) & 3) == g_nHiddenPanelState) {
        return;
    }

    if (m_fTriggerScrollTimer >= 0.0001f) {
        m_fTriggerScrollTimer += fDeltaTime;
        if (m_fTriggerScrollTimer >= 0.25f) {
            m_nCurrentTabIndex = (m_nCurrentTabIndex + 1) % g_nInGameLoopTabCount;
            SetActiveTab(g_aInGameLoopTabs[m_nCurrentTabIndex].m_pTabControl, 0);
            MoveAndShowTabName(m_nCurrentTabIndex);
            m_fTriggerScrollTimer = 0.0001f;
        }
    }

    if (m_fTriggerScrollTimer <= -0.0001f) {
        m_fTriggerScrollTimer -= fDeltaTime;
        if (fabs(m_fTriggerScrollTimer) >= 0.25f) {
            m_nCurrentTabIndex = (m_nCurrentTabIndex - 1 + g_nInGameLoopTabCount) % g_nInGameLoopTabCount;
            SetActiveTab(g_aInGameLoopTabs[m_nCurrentTabIndex].m_pTabControl, 0);
            MoveAndShowTabName(m_nCurrentTabIndex);
            m_fTriggerScrollTimer = -0.0001f;
        }
    }

    if (m_fPageSwitchDelayTimer > 0.0f) {
        m_fPageSwitchDelayTimer -= fDeltaTime;
        if (m_fPageSwitchDelayTimer <= 0.0f) {
            SyncActivePage();
        }
    }
}
