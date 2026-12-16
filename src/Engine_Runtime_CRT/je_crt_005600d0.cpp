// Function: je_crt_005600d0
// Address:  0x005600d0 (747 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:59:12.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005600d0
/*
 * Notes:
 * Subsystem & Purpose: CManagerWarriors::ShowAllInGameGUIs(int bShow, unsigned int nMask) in Jade Empire UI / GUI Manager (VA 0x005600d0, 747 bytes, 226 instructions). Updates the bitmask of active HUD-suppression reasons (`m_nHudHideMask` at +0x94) by setting `nMask` when hiding (`bShow == 0`) or clearing `nMask` when showing (`bShow != 0`), then updates visibility across eleven in-game HUD panels (both indexed entries in `m_ppPanels` and dedicated member panel pointers) and triggers a 1.0-second fade-in animation on the panel at +0x6c whenever the HUD transitions to visible. Called by cutscene and gameplay state transitions (0x004091f0, 0x00409200, 0x0042a3b0, 0x0042ae90, 0x004f9c70, 0x004f9df0).
 * 
 * Calling Convention & Registers: __thiscall member function (this = CManagerWarriors* in ECX, saved into EDI; 2 stack arguments `int bShow` at [esp+0x4] and `unsigned int nMask` at [esp+0x8], cleaned via `ret 0x8`; void return). Preserves EBX, EBP (holding hoisted constant `0x20`), EDI (`this`), and shrink-wrapped ESI around the +0x6c panel visibility/fade block.
 * 
 * Struct Layouts, Offsets & Relationships:
 * - `CAppManager` (`g_pAppManager`): `CManagerWarriors* m_pGuiManager` at +0xb4.
 * - `CManagerWarriors`: `CGuiPanel* m_pPanel64` (+0x64), `CGuiPanel* m_pPanel6C` (+0x6c), `CGuiPanel** m_ppPanels` (+0x8c, indexed by `ePanelTypes` 30/+0x78, 33/+0x84, 39/+0x9c, 66/+0x108, 68/+0x110, 80/+0x140, 89/+0x164, 92/+0x170), `unsigned int m_nHudHideMask` (+0x94).
 * - `CGuiPanel`: virtual `SetVisible(int)` at vtable offset +0x3c (slot 15), embedded `CFadeController m_fadeCtrl` at +0x80 with `StartFade(0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0)` at VA 0x0052a640.
 * 
 * Edge Cases & Invariants: Every panel pointer is null-checked before calling `SetVisible`. Mask bit `0x20` is treated specially: standard HUD panels (indices 39, 33, 89, 68, 92, 80, plus +0x64 and +0x6c) remain visible when `m_nHudHideMask == 0` OR `m_nHudHideMask == 0x20`, whereas panels 30 and 66 require `m_nHudHideMask == 0`, and the second pass on +0x6c sets visibility exclusively when `m_nHudHideMask == 0x20`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Qualifying `int IsHudHidden() volatile` prevents MSVC 7.1 from CSE-merging the two reads of `m_nHudHideMask` (`!= 0 && != 0x20`) into a register while keeping the initial `or/and [edi+0x94]` bitmask updates non-volatile. Because all nine memory comparisons compare `[edi+0x94]` against `0x20`, MSVC hoists `0x20` into EBP (`mov ebp, 0x20`) and emits `cmp DWORD PTR [edi+0x94], 0x0; je; cmp DWORD PTR [edi+0x94], ebp; je` at all 8 `IsHudHidden()` sites plus `cmp [edi+0x94], ebp` at the +0x6c check, yielding a 100% 226/226 instruction match.
 */

#include "je_common.h"

struct CFadeController {
    void StartFade(float fStartAlpha, float fEndAlpha, float fDuration, float fDelay, float fUnused, int bFlag);
};

struct CGuiPanel {
    virtual ~CGuiPanel() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual void VSlot0A() = 0;
    virtual void VSlot0B() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot0D() = 0;
    virtual void VSlot0E() = 0;
    virtual void SetVisible(int bVisible) = 0; // +0x3c

    unsigned char m_pad04[0x7c];
    CFadeController m_fadeCtrl; // +0x80
};

class CManagerWarriors {
public:
    unsigned char m_pad00[0x64];
    CGuiPanel* m_pPanel64;       // +0x64
    unsigned char m_pad68[0x04];
    CGuiPanel* m_pPanel6C;       // +0x6c
    unsigned char m_pad70[0x1c];
    CGuiPanel** m_ppPanels;      // +0x8c
    unsigned char m_pad90[0x04];
    unsigned int m_nHudHideMask; // +0x94

    int IsHudHidden() volatile {
        return (m_nHudHideMask != 0 && m_nHudHideMask != 0x20);
    }

    void ShowAllInGameGUIs(int bShow, unsigned int nMask);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CManagerWarriors* m_pGuiManager; // +0xb4
};

extern CAppManager* g_pAppManager;

void CManagerWarriors::ShowAllInGameGUIs(int bShow, unsigned int nMask) {
    if (bShow == 0) {
        m_nHudHideMask |= nMask;
    } else {
        m_nHudHideMask &= ~nMask;
    }

    CGuiPanel* pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[39];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_pPanel6C;
    if (pPanel != 0) {
        int bHidden = IsHudHidden();
        pPanel->SetVisible(!bHidden);
        if (!bHidden) {
            g_pAppManager->m_pGuiManager->m_pPanel6C->m_fadeCtrl.StartFade(0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0);
        }
    }

    pPanel = g_pAppManager->m_pGuiManager->m_pPanel6C;
    if (pPanel != 0) {
        pPanel->SetVisible(m_nHudHideMask == 0x20);
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[66];
    if (pPanel != 0) {
        pPanel->SetVisible(m_nHudHideMask == 0);
    }

    pPanel = g_pAppManager->m_pGuiManager->m_pPanel64;
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[30];
    if (pPanel != 0) {
        pPanel->SetVisible(m_nHudHideMask == 0);
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[33];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[89];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[68];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[92];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }

    pPanel = g_pAppManager->m_pGuiManager->m_ppPanels[80];
    if (pPanel != 0) {
        pPanel->SetVisible(!IsHudHidden());
    }
}
