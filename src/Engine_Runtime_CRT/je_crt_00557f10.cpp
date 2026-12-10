// Function: je_crt_00557f10
// Address:  0x00557f10 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:51:34.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557f10
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiSaveMenu::OnSlotEvent` (0x00557f10, 244 bytes) is a `__thiscall` UI event callback in the Jade Empire save/load menu (`Engine_Runtime_CRT.cpp` / GUI menu subsystem). When the user activates a save slot or triggers the list-box selection event, it copies the selected save slot name and event dispatcher, opens the confirmation dialog screen (ID 7), sets the active save slot in the engine's save system, configures the prompt string, and binds three dialog response callbacks.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `ESI`): `CGuiSaveMenu*`:
 *   - `+0x398` (`m_cListTrigger`): Embedded `CGuiSaveSlot` trigger control; when `pSlot == &m_cListTrigger`, the real slot is queried from `m_cSaveListBox` at `+0xbe4` (`0x00521c00`).
 *   - `+0x1ae0` (`m_sSelectedSaveName`, `CExoString`): Copies `pTargetSlot->m_sSaveName` (`+0x4cc`) via `CExoString::operator=` (`0x00653700`).
 *   - `+0x1aec` (`m_pSelectedDispatcher`): Stores `&pTargetSlot->m_cEventDispatcher` (`+0x2c4`).
 * - `pSlot` (`CGuiSaveSlot*`, `[esp+0x4]`): Invoking slot control (vtable `+0x48` `IsSelectable()`, `+0x28c` `m_cSaveInfo`, `+0x2c4` `m_cEventDispatcher`, `+0x4cc` `m_sSaveName`).
 * - `pEvent` (`void*`, `[esp+0x8]`): Event token compared against `(void*)1` and `&g_nGamepadSelectEvent` (0x0075b528).
 * - `g_pClientExoApp` (0x0076c924, `+0xb4` `m_pGuiManager`) and `g_pExoBase` (0x0076c588, `+0x10` `m_pSaveSystem`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns early unless `pEvent` equals `(void*)1` or `&g_nGamepadSelectEvent`, and `pSlot->IsSelectable()` returns non-zero.
 * 2. Resolves `pTargetSlot` via `m_cSaveListBox.GetSelectedSlot()` if `pSlot == &m_cListTrigger`.
 * 3. Copies `pTargetSlot->m_sSaveName` into `m_sSelectedSaveName` and saves `&pTargetSlot->m_cEventDispatcher`.
 * 4. If `!m_sSelectedSaveName.IsEmpty()` (non-NULL and non-NUL first byte), opens GUI screen 7 (`0x005653b0`), fetches screen 7 (`0x0055d9f0`), calls `m_pSaveSystem->SelectSlot(0, &pTargetSlot->m_cSaveInfo)` (`0x0065b170`), sets prompt StrRef `0x77` (`0x00533b10`), and registers callback `0x00557680` for events `0x5`, `0x9`, and `0x29` on `pDialog->m_cEventDispatcher` (`+0x2c4`, `0x00521f30`).
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Empty save slots (NULL or empty `m_sSelectedSaveName`) still update `m_sSelectedSaveName` and `m_pSelectedDispatcher` but skip opening the confirmation dialog.
 * - Using a local `CGuiSaveSlot* pTargetSlot = pSlot;` assigns `pTargetSlot` to `ebx` and `m_sSelectedSaveName`/`pDialog` to `edi` under MSVC 7.1 `/O2`, while checking `!m_sSelectedSaveName.IsEmpty()` prevents early hoisting of `m_sString` above the `m_pSelectedDispatcher` store.
 */

struct CExoString {
    char*    m_sString;
    uint32_t m_nBufferLength;

    CExoString& operator=(const CExoString& rhs);
    int32_t IsEmpty() const { return m_sString == 0 || m_sString[0] == 0; }
};

class CGuiEventDispatcher {
public:
    void RegisterHandler(int32_t nEventId, void* pTarget, void (*pCallback)());
};

class CGuiConfirmDialog {
public:
    uint8_t             m_pad00[0x2c4];
    CGuiEventDispatcher m_cEventDispatcher;

    void SetMessageStrRef(int32_t nStrRef);
};

class CGuiSaveSlot {
public:
    uint8_t             m_pad04[0x288];
    uint8_t             m_cSaveInfo[0x38];
    CGuiEventDispatcher m_cEventDispatcher;
    uint8_t             m_pad2c5[0x207];
    CExoString          m_sSaveName;

    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17();
    virtual int32_t IsSelectable();
};

class CGuiSaveListBox {
public:
    CGuiSaveSlot* GetSelectedSlot();
};

class CGuiManager {
public:
    void OpenScreen(int32_t nScreenId, int32_t bImmediate);
    CGuiConfirmDialog* GetScreen(int32_t nScreenId);
};

class CClientExoApp {
public:
    uint8_t      m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

class CExoSaveSystem {
public:
    void SelectSlot(int32_t nIndex, void* pSaveInfo);
};

class CExoBase {
public:
    uint8_t         m_pad00[0x10];
    CExoSaveSystem* m_pSaveSystem;
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;
extern uint32_t g_nGamepadSelectEvent;

extern void HandleConfirmDialogEvent();

class CGuiSaveMenu {
public:
    uint8_t              m_pad00[0x398];
    CGuiSaveSlot         m_cListTrigger;
    uint8_t              m_pad86c[0x378];
    CGuiSaveListBox      m_cSaveListBox;
    uint8_t              m_padbe5[0xefb];
    CExoString           m_sSelectedSaveName;
    uint8_t              m_pad1ae8[0x4];
    CGuiEventDispatcher* m_pSelectedDispatcher;

    void OnSlotEvent(CGuiSaveSlot* pSlot, void* pEvent);
};

void CGuiSaveMenu::OnSlotEvent(CGuiSaveSlot* pSlot, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_nGamepadSelectEvent) {
        return;
    }

    if (!pSlot->IsSelectable()) {
        return;
    }

    CGuiSaveSlot* pTargetSlot = pSlot;
    if (pTargetSlot == &m_cListTrigger) {
        pTargetSlot = m_cSaveListBox.GetSelectedSlot();
    }

    m_sSelectedSaveName = pTargetSlot->m_sSaveName;
    m_pSelectedDispatcher = &pTargetSlot->m_cEventDispatcher;

    if (!m_sSelectedSaveName.IsEmpty()) {
        g_pClientExoApp->m_pGuiManager->OpenScreen(7, 0);
        CGuiConfirmDialog* pDialog = g_pClientExoApp->m_pGuiManager->GetScreen(7);
        g_pExoBase->m_pSaveSystem->SelectSlot(0, &pTargetSlot->m_cSaveInfo);
        pDialog->SetMessageStrRef(0x77);
        pDialog->m_cEventDispatcher.RegisterHandler(0x5, this, HandleConfirmDialogEvent);
        pDialog->m_cEventDispatcher.RegisterHandler(0x9, this, HandleConfirmDialogEvent);
        pDialog->m_cEventDispatcher.RegisterHandler(0x29, this, HandleConfirmDialogEvent);
    }
}
