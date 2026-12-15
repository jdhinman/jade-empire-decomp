// Function: je_ui_00525cd0
// Address:  0x00525cd0 (440 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:44:13.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525cd0
/*
 * Notes:
 * CGuiDebugCommandMenu::ExecuteSelectedCommand handles activating an entry in the debug/cheat command list menu (`UI_GUI_Menus.cpp`). It uses `__thiscall` (`ret 0x8`), taking `(int nUnused, int nClickCount)`.
 * 
 * Key structures and offsets:
 * - `CGuiDebugCommandMenu::m_listCommands` (`+0x4b4`): `CGuiListBox` whose `GetItem(int)` returns a `CGuiListItem*`.
 * - `CGuiDebugCommandMenu::m_nSelectedIndex` (`+0x9d2`): `short` index of the currently selected command row.
 * - `CGuiDebugCommandMenu::m_nActionA` (`+0xa00`), `m_nActionB` (`+0xa04`), `m_iniTable` (`+0xa08`): command dispatch parameters and INI/table descriptor.
 * - `CGuiItemControl::m_sLabel` (`+0x28c` on the control returned by `CGuiListItem` vtable `+0x48`): 12-byte `CExoString` display label.
 * - `CAppManager::m_pGuiManager` (`+0xb4`) -> `CGuiManager::m_pModalPanel` (`+0x78`): active modal GUI panel closed via vtable `+0x44` (`Close(0)`).
 * 
 * Algorithm & side effects:
 * 1. Constructs local `sLabel` and `sCommand` (`CExoString`, 12 bytes each, SEH states `0..1`).
 * 2. When `nClickCount > 0`, sign-extends `m_nSelectedIndex` into `int nIndex`; if `nIndex >= 0` and `m_listCommands.GetItem(nIndex)` is non-null, copies the item's label into `sLabel` and looks up the `"command"` entry in `m_iniTable` into `sCommand`.
 * 3. If `sLabel.Find("t/f") != -1`, appends `" 0"` to `sCommand` (defaulting boolean toggle commands to off).
 * 4. Closes and clears `g_pAppManager->m_pGuiManager->m_pModalPanel` if active, then dispatches `(m_nActionA, m_nActionB)` via `g_pAppManager->DispatchDebugAction`.
 * 
 * Codegen note: Implicit `const char*` -> `CExoString` conversions for `"command"`, `"t/f"`, and `" 0"` produce the exact temporary stack slots (`[esp+0x24]` and `[esp+0x30]`), `lea + push` argument passing, and SEH unwind states `0..5`.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    int Find(const CExoString& sSubStr) const;
    CExoString operator+(const CExoString& rhs) const;
};

extern void LookupIniCommand(
    CExoString* pOutValue,
    void* pTable,
    const CExoString* pRowKey,
    const CExoString& sColumnKey,
    int bFlag);

class CGuiModalPanel {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Close(int bImmediate) = 0;
};

struct CGuiManager {
    unsigned char m_pad00[0x78];
    CGuiModalPanel* m_pModalPanel;
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    void DispatchDebugAction(int nActionA, int nActionB);
};

extern CAppManager* g_pAppManager;

struct CGuiItemControl {
    unsigned char m_pad00[0x28c];
    CExoString m_sLabel;
};

class CGuiListItem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual CGuiItemControl* GetItemControl() = 0;
};

struct CGuiListBox {
    CGuiListItem* GetItem(int nIndex);
};

class CGuiDebugCommandMenu {
public:
    unsigned char m_pad00[0x4b4];
    CGuiListBox m_listCommands;
    unsigned char m_pad4b5[0x51d];
    short m_nSelectedIndex;
    unsigned char m_pad9d4[0x2c];
    int m_nActionA;
    int m_nActionB;
    unsigned int m_iniTable;

    void ExecuteSelectedCommand(int nUnused, int nClickCount);
};

void CGuiDebugCommandMenu::ExecuteSelectedCommand(int nUnused, int nClickCount) {
    CExoString sLabel;
    CExoString sCommand;

    if (nClickCount > 0) {
        int nIndex = m_nSelectedIndex;
        if (nIndex >= 0) {
        CGuiListItem* pItem = m_listCommands.GetItem(nIndex);
        if (pItem != 0) {
            sLabel = pItem->GetItemControl()->m_sLabel;
            LookupIniCommand(&sCommand, &m_iniTable, &sLabel, "command", 1);

            if (sLabel.Find("t/f") != -1) {
                sCommand = sCommand + " 0";
            }

            CGuiManager* pGuiMgr = g_pAppManager->m_pGuiManager;
            if (pGuiMgr->m_pModalPanel != 0) {
                pGuiMgr->m_pModalPanel->Close(0);
                pGuiMgr->m_pModalPanel = 0;
            }

            g_pAppManager->DispatchDebugAction(m_nActionA, m_nActionB);
        }
        }
    }
}
