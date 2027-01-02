// Function: je_ui_00572df0
// Address:  0x00572df0 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:38:39.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00572df0
/*
 * Notes:
 * Copies the checkbox states of a game-options panel into the game options object. Thiscall, no stack arguments. For each row, up to the count at +0x13e0, it takes bit 0 of the flags at +0x2c8 of the object from virtual slot +0x4c in the listbox at +0xef0. The label string ref (+0x1c4, slot +0x44) from the listbox at +0x143c chooses the options field: 0xa8 to +0xbc, 0xaa to +0xc0, 0xab to +0xc4, 0xa81e to +0xcc, 0x12342 to +0xd4, and 0x2d2e to +0xd8 with the value inverted. Option 0x12342 is forced to 0 when the device object under the second global is null or has a nonzero dword at +0x24. After the loop, options +0xc4 is overwritten with the panel value at +0x1db4, so the 0xab row does not decide the final value. Names are descriptive guesses. Compiler quirk: caching the parent pointer and repeating the child member gives the in-place eax load chain.
 */

#include "je_common.h"

struct CCheckBoxControl {
    uint8_t m_pad00[0x2C8];
    uint32_t m_nFlags;
};

struct CLabelControl {
    uint8_t m_pad00[0x1C4];
    uint32_t m_nStrRef;
};

class CGuiListItem {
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
    virtual void VFunc40();
    virtual CLabelControl* GetLabel();
    virtual void VFunc48();
    virtual CCheckBoxControl* GetCheckBox();
};

class CGuiListBox {
public:
    CGuiListItem* GetItem(int32_t nIndex);
};

struct CGameOptions {
    uint8_t m_pad00[0xBC];
    uint32_t m_bOptionBC;
    uint32_t m_bOptionC0;
    uint32_t m_bOptionC4;
    uint8_t m_padC8[0x04];
    uint32_t m_bOptionCC;
    uint8_t m_padD0[0x04];
    uint32_t m_bOptionD4;
    uint32_t m_bOptionD8;
};

struct CAppManager {
    uint8_t m_pad00[0xB8];
    CGameOptions* m_pOptions;
};

struct CPlatformDevice {
    uint8_t m_pad00[0x24];
    int32_t m_bRestricted;
};

struct CPlatformInfo {
    uint8_t m_pad00[0x04];
    CPlatformDevice* m_pDevice;
};

struct CEngineGlobals {
    uint8_t m_pad00[0x10];
    CPlatformInfo* m_pPlatform;
};

extern CAppManager* g_pAppManager;
extern CEngineGlobals* g_pEngineGlobals;

class CGuiGameOptionsPanel {
public:
    uint8_t m_pad00[0xEF0];
    CGuiListBox m_listCheckBoxes;
    uint8_t m_padEF1[0x4EF];
    int32_t m_nOptionCount;
    uint8_t m_pad13E4[0x58];
    CGuiListBox m_listLabels;
    uint8_t m_pad143D[0x977];
    uint32_t m_nOverrideC4;

    void ApplyOptions();
};

void CGuiGameOptionsPanel::ApplyOptions() {
    for (int32_t i = 0; i < m_nOptionCount; ++i) {
        uint32_t bChecked = m_listCheckBoxes.GetItem(i)->GetCheckBox()->m_nFlags & 1;
        uint32_t nStrRef = m_listLabels.GetItem(i)->GetLabel()->m_nStrRef;

        switch (nStrRef) {
        case 0xA8:
            g_pAppManager->m_pOptions->m_bOptionBC = bChecked;
            break;
        case 0xAA:
            g_pAppManager->m_pOptions->m_bOptionC0 = bChecked;
            break;
        case 0xAB:
            g_pAppManager->m_pOptions->m_bOptionC4 = bChecked;
            break;
        case 0x2D2E:
            g_pAppManager->m_pOptions->m_bOptionD8 = (bChecked == 0);
            break;
        case 0xA81E:
            g_pAppManager->m_pOptions->m_bOptionCC = bChecked;
            break;
        case 0x12342: {
            CPlatformInfo* pPlatform = g_pEngineGlobals->m_pPlatform;
            if (!pPlatform->m_pDevice || pPlatform->m_pDevice->m_bRestricted) {
                bChecked = 0;
            }
            g_pAppManager->m_pOptions->m_bOptionD4 = bChecked;
            break;
        }
        }
    }

    g_pAppManager->m_pOptions->m_bOptionC4 = m_nOverrideC4;
}
