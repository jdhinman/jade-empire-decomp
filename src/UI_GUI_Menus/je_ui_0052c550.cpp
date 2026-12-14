// Function: je_ui_0052c550
// Address:  0x0052c550 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:18.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c550
/*
 * Notes:
 * CGuiJournalScreen::InitializeJournalTab (0x0052c550, UI_GUI_Menus.cpp) initializes the journal screen's tab widget and its "ui_tab_jou3" texture graphic when the screen is in its uninitialized state (m_nScreenState == 0).
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGuiJournalScreen* (ECX); takes no stack parameters and returns void. Invoked by 0x0052cf60 during journal menu setup.
 * 
 * Struct Offsets and Algorithm:
 * 1. Checks m_nScreenState at +0xe0; returns immediately if non-zero.
 * 2. Calls FindLayoutEntry(0xc0) (0x0052c510) to locate the layout index for tab ID 0xc0; returns if negative.
 * 3. Indexes the 48-byte-stride global table g_aGuiTabTable (0x0075b680, stride 0x30 via lea eax,[eax+eax*2]; shl eax,4), dereferences m_pLayout (+0x0), copies its 16-byte CGuiRect bounds (+0x4) onto the stack, and calls virtual SetBounds (vtable +0x4) on m_cJournalTab (+0x8c8).
 * 4. Constructs a 16-byte CGuiResRef for "ui_tab_jou3" (0x00656c00), binds it via m_cJournalTabGraphic (+0x9c8)::SetTexture (0x00526b70, layer 0), and enables rendering via SetRenderState(1, 1, 1) (0x00526c50).
 * 5. Updates m_cJournalTab.m_nWidgetFlags (+0x38) by clearing bits 3..5 (& 0xffffffc7) and setting bit 2 (| 0x4), then registers the tab via RegisterTabWidget (0x0051d460).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates a 0x20-byte frameless stack area (no /GS cookie since the 16-byte ResRef is non-char-array layout), shrink-wraps push ebx/esi into the active branch, and caches &m_cJournalTab in ESI and &m_cJournalTabGraphic in EBX.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nRight;
    int32_t m_nBottom;
};

struct CGuiLayoutDesc {
    uint32_t m_nControlId;
    CGuiRect m_cBounds;
};

struct CGuiTabTableEntry {
    CGuiLayoutDesc* m_pLayout;
    unsigned char m_pad004[0x2c];
};

extern CGuiTabTableEntry g_aGuiTabTable[];

class CGuiResRef {
public:
    uint32_t m_nPart0;
    uint32_t m_nPart1;
    uint32_t m_nPart2;
    uint32_t m_nPart3;
    CGuiResRef(const char* pName);
};

class CGuiTabWidget {
public:
    virtual void Slot0();
    virtual void SetBounds(const CGuiRect* pBounds);

    unsigned char m_pad004[0x34];
    uint32_t m_nWidgetFlags;
    unsigned char m_pad03c[0xc4];
};

class CGuiTabGraphic {
public:
    void SetTexture(const CGuiResRef* pResRef, int nLayer);
    void SetRenderState(int nEnabled, int nVisible, int nInteractive);
};

class CGuiJournalScreen {
public:
    unsigned char m_pad000[0xe0];
    int32_t m_nScreenState;
    unsigned char m_pad0e4[0x7e4];
    CGuiTabWidget m_cJournalTab;
    CGuiTabGraphic m_cJournalTabGraphic;

    int FindLayoutEntry(int nTagId);
    void RegisterTabWidget(CGuiTabWidget* pWidget);
    void InitializeJournalTab();
};

void CGuiJournalScreen::InitializeJournalTab() {
    if (m_nScreenState != 0) {
        return;
    }

    int nIndex = FindLayoutEntry(0xc0);
    if (nIndex < 0) {
        return;
    }

    CGuiRect cBounds = g_aGuiTabTable[nIndex].m_pLayout->m_cBounds;
    CGuiTabWidget* pTab = &m_cJournalTab;
    pTab->SetBounds(&cBounds);

    CGuiResRef cTextureRef("ui_tab_jou3");
    m_cJournalTabGraphic.SetTexture(&cTextureRef, 0);
    m_cJournalTabGraphic.SetRenderState(1, 1, 1);

    pTab->m_nWidgetFlags = (pTab->m_nWidgetFlags & 0xffffffc7) | 0x4;
    RegisterTabWidget(pTab);
}
