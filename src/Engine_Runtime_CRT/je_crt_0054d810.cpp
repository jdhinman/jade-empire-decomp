// Function: je_crt_0054d810
// Address:  0x0054d810 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:11:24.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d810
/*
 * Notes:
 * CGuiMappedPanel::FindValueControlByCategory (0x0054D810, 112 bytes, Engine_Runtime_CRT.cpp) looks up a paired UI value control corresponding to a category index by matching label string references.
 * 
 * Parameters & Layout:
 * - this (CGuiMappedPanel*): panel container embedding two parallel CGuiControlList members: m_LabelList at offset +0xDC (element count m_nCount at +0xDC + 0x4F0 = +0x5CC) and m_ValueList at offset +0x628.
 * - nCategoryIndex (int): index into global strref lookup table g_anPanelCategoryStrRefs (0x0075B868).
 * - CGuiControlSlot: returned by CGuiControlList::GetControlAt(int) (0x00521BD0); vtable slot +0x48 (GetControlElement) returns CGuiPanelElement*, which stores m_nStrRef at offset +0x298.
 * 
 * Algorithm & Side Effects:
 * Iterates i from 0 while i < m_LabelList.m_nCount. For each entry, fetches the label control via m_LabelList.GetControlAt(i)->GetControlElement(). If non-null and its m_nStrRef (+0x298) matches g_anPanelCategoryStrRefs[nCategoryIndex], immediately returns the paired value element m_ValueList.GetControlAt(i)->GetControlElement(). If no label matches, returns 0 (NULL).
 * 
 * Modding & Codegen Notes:
 * Used by tabbed/list-driven GUI screens (such as character sheet or options panels) to bind dynamic value widgets to localized TLK category headers without hardcoding row indices. UI mods reordering GUI layout rows remain functional as long as the label strrefs match g_anPanelCategoryStrRefs.
 */

#include "je_common.h"

class CGuiPanelElement {
public:
    unsigned char m_pad00[0x298];
    int m_nStrRef;
};

class CGuiControlSlot {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual CGuiPanelElement* GetControlElement() = 0;
};

class CGuiControlList {
public:
    unsigned char m_pad00[0x4F0];
    int m_nCount;

    CGuiControlSlot* GetControlAt(int nIndex);
};

extern int g_anPanelCategoryStrRefs[];

class CGuiMappedPanel {
public:
    unsigned char m_pad00[0xDC];
    CGuiControlList m_LabelList;
    unsigned char m_pad5D0[0x58];
    CGuiControlList m_ValueList;

    CGuiPanelElement* FindValueControlByCategory(int nCategoryIndex);
};

CGuiPanelElement* CGuiMappedPanel::FindValueControlByCategory(int nCategoryIndex) {
    CGuiControlList* pLabels = &m_LabelList;
    for (int i = 0; i < pLabels->m_nCount; ++i) {
        CGuiPanelElement* pElem = pLabels->GetControlAt(i)->GetControlElement();
        if (pElem && pElem->m_nStrRef == g_anPanelCategoryStrRefs[nCategoryIndex]) {
            return m_ValueList.GetControlAt(i)->GetControlElement();
        }
    }
    return 0;
}
