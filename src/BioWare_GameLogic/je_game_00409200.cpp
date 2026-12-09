// Function: je_game_00409200
// Address:  0x00409200 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:25:33.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409200
/*
 * Notes:
 * CClientGuiController::OpenMenuPanels ensures the primary menu panel (ID 0x1E) and secondary overlay panel (ID 0x21) exist, binds the current game context data or reveals the primary panel, establishes default GUI focus if missing, and activates panel mode 0x20.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CClientGuiController*`, holding `CGuiManager* m_pGuiManager` at offset `+0xB4` and `CGameContext* m_pGameContext` at offset `+0xB8`.
 * - `CGuiManager`: stores `void* m_pFocusedElement` at offset `+0x64` and exposes `GetPanel(int)`, `CreatePanel(int, int)`, `SetPanelMode(int, int)`, and `InitDefaultFocus()`.
 * - `CGameContext`: holds `void* m_pPanelData` at offset `+0xD0`.
 * - `CGuiPanel`: polymorphic panel class with virtual `SetVisible(int)` at vtable slot 15 (`+0x3C`) and non-virtual `BindData(void*)`.
 * - `g_pClientGuiController`: global singleton pointer used when instantiating panel 0x21.
 * 
 * Algorithm and Side Effects:
 * 1. Queries `m_pGuiManager->GetPanel(0x1E)`. If null, calls `CreatePanel(0x1E, 0)`, loads `m_pGameContext->m_pPanelData` into a local pointer, and invokes `GetPanel(0x1E)->BindData(pData)`. Otherwise, retrieves panel 0x1E again and calls its virtual `SetVisible(1)`.
 * 2. Checks `m_pGuiManager->m_pFocusedElement == 0`; if unset, invokes `m_pGuiManager->InitDefaultFocus()`.
 * 3. Queries `m_pGuiManager->GetPanel(0x21)`; if null, calls `g_pClientGuiController->m_pGuiManager->CreatePanel(0x21, 0)`.
 * 4. Finalizes with `m_pGuiManager->SetPanelMode(1, 0x20)`.
 * 
 * Compiler Notes:
 * Caching `m_pGameContext->m_pPanelData` in a local variable (or inline accessor) aligns MSVC 7.1 `/O2` register selection to `mov eax, [eax+0xd0]; mov ecx, [esi+0xb4]; push eax`, while the zero result of `test eax, eax` is reused directly as `push eax` for the zero flag argument to `CreatePanel`.
 */

#include "je_common.h"

struct CGuiPanel {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void SetVisible(int bVisible);

    void BindData(void* pData);
};

struct CGuiManager {
    uint8_t m_pad00[0x64];
    void* m_pFocusedElement;

    CGuiPanel* GetPanel(int nPanelID);
    void CreatePanel(int nPanelID, int nFlags);
    void SetPanelMode(int nMode, int nPanelID);
    void InitDefaultFocus();
};

struct CGameContext {
    uint8_t m_pad00[0xd0];
    void* m_pPanelData;
};

struct CClientGuiController {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CGameContext* m_pGameContext;

    void OpenMenuPanels();
};

extern CClientGuiController* g_pClientGuiController;

void CClientGuiController::OpenMenuPanels() {
    if (m_pGuiManager->GetPanel(0x1E) == 0) {
        m_pGuiManager->CreatePanel(0x1E, 0);
        void* pData = m_pGameContext->m_pPanelData;
        m_pGuiManager->GetPanel(0x1E)->BindData(pData);
    } else {
        m_pGuiManager->GetPanel(0x1E)->SetVisible(1);
    }

    if (m_pGuiManager->m_pFocusedElement == 0) {
        m_pGuiManager->InitDefaultFocus();
    }

    if (m_pGuiManager->GetPanel(0x21) == 0) {
        g_pClientGuiController->m_pGuiManager->CreatePanel(0x21, 0);
    }

    m_pGuiManager->SetPanelMode(1, 0x20);
}
