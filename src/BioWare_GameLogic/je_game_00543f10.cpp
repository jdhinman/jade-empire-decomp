// Function: je_game_00543f10
// Address:  0x00543f10 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:19:43.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543f10
/*
 * Notes:
 * Implements CGuiOptionsPanel::CycleSlotBinding(CGuiListItem* pItem, int nDirection) in BioWare_GameLogic.cpp, handling left/right cycling of a key/controller binding slot in the options UI when the panel is in state 7.
 * 
 * Parameters & Key Offsets:
 * - __thiscall method taking (CGuiListItem* pItem, int nDirection) and cleaning 8 bytes (ret 0x8).
 * - CGuiListBox m_listBox at +0x620, short m_nSelectedSlot at +0xb3e, CKeyBindingMap m_keyMap at +0x2d80, unsigned int m_aSlotOffsets[4] at +0x3054, and int m_nCurrentState at +0x6038.
 * - CGuiListItem holds CGuiTextField m_textField at +0x28c.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately unless nDirection is -1 or 1 and m_nCurrentState == 7.
 * - Reads nSlot = m_nSelectedSlot, overwrites pItem = m_listBox.GetSelectedItem(), and returns if nSlot is outside [0, 3].
 * - Loops up to 8 times: advances m_aSlotOffsets[nSlot] by 4 (wrapping > 0x1c back to 0) and queries m_keyMap.GetBindingName(nSlot).
 * - If the binding name is null, constructs CExoString sErr("***ERROR***") and updates pItem->m_textField.SetText(sErr), continuing the loop.
 * - If non-null and _stricmp(name, "-") != 0, looks up the display string ID via GetDisplayStrRef, sets pItem->m_textField.SetTextById(nStrRef), and returns.
 * 
 * Codegen Notes:
 * - Reusing parameter pItem for GetSelectedItem() and using a named CExoString sErr reproduces MSVC 7.1's exact [esp+0x24]/[esp+0x2c] stack slot reuse and EH frame (89/89 instructions, 0 stack delta).
 */

extern "C" int _stricmp(const char* s1, const char* s2);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* sSource);
    ~CExoString();
};

class CGuiTextField {
public:
    void SetText(const CExoString& sText);
    void SetTextById(int nStrRef);
};

class CGuiListItem {
public:
    unsigned char m_pad00[0x28c];
    CGuiTextField m_textField;
};

class CGuiListBox {
public:
    CGuiListItem* GetSelectedItem();
};

class CKeyBindingMap {
public:
    const char* GetBindingName(int nSlot);
    int GetDisplayStrRef(const char* sName);
};

class CGuiOptionsPanel {
public:
    unsigned char m_pad0000[0x620];
    CGuiListBox m_listBox;              // 0x0620
    unsigned char m_pad0621[0x51d];
    short m_nSelectedSlot;              // 0x0b3e
    unsigned char m_pad0b40[0x2240];
    CKeyBindingMap m_keyMap;            // 0x2d80
    unsigned char m_pad2d81[0x2d3];
    unsigned int m_aSlotOffsets[4];     // 0x3054
    unsigned char m_pad3064[0x2fd4];
    int m_nCurrentState;                // 0x6038

    void CycleSlotBinding(CGuiListItem* pItem, int nDirection);
};

void CGuiOptionsPanel::CycleSlotBinding(CGuiListItem* pItem, int nDirection) {
    if (nDirection != -1 && nDirection != 1) {
        return;
    }
    if (m_nCurrentState != 7) {
        return;
    }

    int nSlot = m_nSelectedSlot;
    pItem = m_listBox.GetSelectedItem();
    if (nSlot < 0 || nSlot > 3) {
        return;
    }

    for (int i = 0; i < 8; i++) {
        m_aSlotOffsets[nSlot] += 4;
        if (m_aSlotOffsets[nSlot] > 0x1c) {
            m_aSlotOffsets[nSlot] = 0;
        }

        if (m_keyMap.GetBindingName(nSlot) != 0) {
            if (_stricmp(m_keyMap.GetBindingName(nSlot), "-") != 0) {
                int nStrRef = m_keyMap.GetDisplayStrRef(m_keyMap.GetBindingName(nSlot));
                pItem->m_textField.SetTextById(nStrRef);
                return;
            }
        } else {
            CExoString sErr("***ERROR***");
            pItem->m_textField.SetText(sErr);
        }
    }
}
