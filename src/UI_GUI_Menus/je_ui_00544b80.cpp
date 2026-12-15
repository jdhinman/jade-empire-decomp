// Function: je_ui_00544b80
// Address:  0x00544b80 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:04:33.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544b80
/*
 * Notes:
 * CGuiKeyBindingMenu::RefreshKeyBindings refreshes all primary and secondary key-binding entries and their corresponding GUI list labels in the key-mapping options menu.
 * 
 * Parameters & Key Offsets:
 * - nParam1, nParam2 (int32_t, unused callback parameters, ret 0x8).
 * - this (CGuiKeyBindingMenu*, ECX): m_listPrimary at +0x620 (size 0x54C, with m_nNumItems at +0x4F0 => menu +0xB10), m_listSecondary at +0xB6C, and m_keyMap (CKeyMappingTable) at +0x34C0 containing a 4-byte header followed by 12-byte CKeyBindingEntry records (m_nPrimaryKey at +0x34C4, m_nSecondaryKey at +0x34C8, stride 0x0C).
 * - CGuiListItem::GetControl() is virtual slot 18 (vtable +0x48), returning a CGuiRowControl with CGuiLabel m_label at +0x28C.
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 to m_listPrimary.m_nNumItems - 1.
 * 2. Queries m_keyMap.GetKeyCode(i, 1) and m_keyMap.GetKeyCode(i, 2) (0x594260) and stores them into m_keyMap.m_aBindings[i].m_nPrimaryKey and m_nSecondaryKey.
 * 3. Zeroes an 80-byte local char buffer szKeyName[80] via memset (0x14 dwords, rep stosd), retrieves the primary key display name via m_keyMap.GetKeyName(i, 1, szKeyName) (0x5942C0), and updates m_listPrimary.GetItem(i)->GetControl()->SetLabelText(szKeyName).
 * 4. Repeats memset, GetKeyName(i, 2, szKeyName), and m_listSecondary label update for the secondary binding.
 * 
 * Compiler Codegen Notes:
 * - The 80-byte local char buffer triggers both 8-byte stack alignment (and esp, 0xFFFFFFF8) and VC7.1 /GS stack cookie protection.
 * - Defining inline CGuiRowControl::SetLabelText(const CExoStr&) and passing szKeyName via implicit CExoStr conversion reproduces lea ecx,[esp+0x18/0x24], lea ecx,[eax+0x28C], and both EH states (0 and 1) for a 106/106 match.
 */

#include "je_common.h"
#include <string.h>

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nHash;

    CExoStr(const char* szText);
    ~CExoStr();
};

class CGuiLabel {
public:
    void SetText(const CExoStr& sText);
};

class CGuiRowControl {
public:
    unsigned char m_pad00[0x28c];
    CGuiLabel m_label;

    void SetLabelText(const CExoStr& sText) {
        m_label.SetText(sText);
    }
};

class CGuiListItem {
public:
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
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual CGuiRowControl* GetControl();
};

class CGuiBindingList {
public:
    unsigned char m_pad00[0x4f0];
    int32_t m_nNumItems;
    unsigned char m_pad4f4[0x58];

    CGuiListItem* GetItem(int32_t nIndex);
};

struct CKeyBindingEntry {
    int32_t m_nPrimaryKey;
    int32_t m_nSecondaryKey;
    int32_t m_nExtra;
};

class CKeyMappingTable {
public:
    int32_t m_nHeader;
    CKeyBindingEntry m_aBindings[64];

    int32_t GetKeyCode(int32_t nActionIndex, int32_t nSlot);
    void GetKeyName(int32_t nActionIndex, int32_t nSlot, char* szOutName);
};

class CGuiKeyBindingMenu {
public:
    unsigned char m_pad00[0x620];
    CGuiBindingList m_listPrimary;
    CGuiBindingList m_listSecondary;
    unsigned char m_pad10b8[0x2408];
    CKeyMappingTable m_keyMap;

    void RefreshKeyBindings(int32_t nParam1, int32_t nParam2);
};

void CGuiKeyBindingMenu::RefreshKeyBindings(int32_t nParam1, int32_t nParam2) {
    for (int32_t i = 0; i < m_listPrimary.m_nNumItems; ++i) {
        m_keyMap.m_aBindings[i].m_nPrimaryKey = m_keyMap.GetKeyCode(i, 1);
        m_keyMap.m_aBindings[i].m_nSecondaryKey = m_keyMap.GetKeyCode(i, 2);

        char szKeyName[80];
        memset(szKeyName, 0, sizeof(szKeyName));
        m_keyMap.GetKeyName(i, 1, szKeyName);
        m_listPrimary.GetItem(i)->GetControl()->SetLabelText(szKeyName);

        memset(szKeyName, 0, sizeof(szKeyName));
        m_keyMap.GetKeyName(i, 2, szKeyName);
        m_listSecondary.GetItem(i)->GetControl()->SetLabelText(szKeyName);
    }
}
