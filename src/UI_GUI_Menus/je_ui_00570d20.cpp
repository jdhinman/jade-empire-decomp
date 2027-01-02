// Function: je_ui_00570d20
// Address:  0x00570d20 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:49:45.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570d20
/*
 * Notes:
 * Thiscall options-panel method, two stack arguments (the first is not read), ret 8. It walks the value listbox at +0x810 (count at +0xd00). For each row it reads the label's string reference (+0x1c4) from the matching row of the label listbox at +0x2c4 and picks a limit: 0x50 for string refs 0x87 to 0x8a, and 1 for 0x1fbff. The limit carries over from the previous row when the string ref is none of these. If the value row returns non-null from virtual slot +0x50, its value at +0xac is subtracted from the limit and passed with both row controls to the panel helper at 00570ab0. Otherwise the object from slot +0x40 gets string ref 0x93 when the second argument is nonzero, or 0x94 when it is zero, through its member at +0x1b8. Class and method names are descriptive guesses. Compiler quirk: identical but separate case bodies keep the comparison ladder; shared labels collapse into a range test.
 */

#include "je_common.h"

class CGuiText {
public:
    void SetStringRef(int32_t nStrRef);
};

class CGuiButton {
public:
    uint8_t m_pad00[0x1B8];
    CGuiText m_text;
};

class CGuiLabel {
public:
    uint8_t m_pad00[0x1C4];
    uint32_t m_nStrRef;
};

class CGuiSlider {
public:
    uint8_t m_pad00[0xAC];
    int32_t m_nValue;
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual CGuiButton* AsButton();
    virtual CGuiLabel* AsLabel();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual CGuiSlider* AsSlider();
};

class CGuiListBox {
public:
    CGuiControl* GetItem(int32_t nIndex);

    uint8_t m_pad00[0x4F0];
    int32_t m_nItemCount;
    uint8_t m_pad4F4[0x58];
};

class CGuiOptionsPanel {
public:
    void RefreshValueList(int32_t nReserved, int32_t bEnabled);
    void UpdateSliderLabel(int32_t nValue, CGuiControl* pLabel, CGuiControl* pSlider);

    uint8_t m_pad00[0x2C4];
    CGuiListBox m_lstLabels;
    CGuiListBox m_lstValues;
};

void CGuiOptionsPanel::RefreshValueList(int32_t nReserved, int32_t bEnabled) {
    int32_t nMaxValue = 0;

    for (int32_t i = 0; i < m_lstValues.m_nItemCount; ++i) {
        switch (m_lstLabels.GetItem(i)->AsLabel()->m_nStrRef) {
        case 0x87:
            nMaxValue = 0x50;
            break;
        case 0x88:
            nMaxValue = 0x50;
            break;
        case 0x89:
            nMaxValue = 0x50;
            break;
        case 0x8A:
            nMaxValue = 0x50;
            break;
        case 0x1FBFF:
            nMaxValue = 1;
            break;
        }

        if (m_lstValues.GetItem(i)->AsSlider()) {
            int32_t nValue = m_lstValues.GetItem(i)->AsSlider()->m_nValue;
            UpdateSliderLabel(nMaxValue - nValue, m_lstLabels.GetItem(i), m_lstValues.GetItem(i));
        } else {
            CGuiButton* pButton = m_lstValues.GetItem(i)->AsButton();
            pButton->m_text.SetStringRef(bEnabled ? 0x93 : 0x94);
        }
    }
}
