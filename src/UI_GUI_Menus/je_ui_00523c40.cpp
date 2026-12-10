// Function: je_ui_00523c40
// Address:  0x00523c40 (395 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:53:46.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00523c40
/*
 * Notes:
 * CGuiListBox::AddControls (VA 0x00523c40, 395 bytes, UI_GUI_Menus.cpp) replaces the contents of an Aurora GUI list box with controls from an input list, configuring ownership, layout bitfields, optional duplicate pruning, and event listeners.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EBP): `CGuiListBox` (`m_controls` bounds-checked list at +0x4F0 `{m_nNum, m_nAlloc, m_pElements}`, `m_listeners` at +0x4FC, bitfield dword at +0x514 containing `m_bFlag0`..`m_bFlag7` and `m_bVerticalLayout` at bit 16 / byte +0x516 bit 0).
 * - `pInputList` (stack +0x04, ESI): Source `CGuiControlList*`.
 * - `bFlag0`, `bFlag1`, `bFlag7` (stack +0x08/+0x0C/+0x10): List box behavior bitfield flags.
 * - `bCheckDuplicates` (stack +0x14, `ret 0x14`): When non-zero, prunes duplicate controls already present in `m_controls`.
 * - `CGuiControl`: `m_nListenerAnchor` (+0x04), `m_pParentList` (+0x28), bitfield dword (+0x38), and `m_nListIndex` (+0x44).
 * 
 * Algorithm & Side Effects:
 * 1. Captures `nCount = pInputList->m_nNum`, calls `ClearControls()` (0x522230), and updates `m_bFlag0`/`m_bFlag1`.
 * 2. Iterates `i = 0 .. nCount - 1`, indexing `(*pInputList)[i]` with bounds assertion (`0x72B`, `exobase.h`). If `bCheckDuplicates` and `m_controls.Find(pCtrl) != -1`, logs `"CGuiListBox::AddControls - duplicate entry, pruning"` (`cguicontrol.cpp` line `0x10F5`, `0x5a3290`) and skips.
 * 3. Sets `pCtrl->m_pParentList = this`, `pCtrl->m_nListIndex = nAdded++`, applies vertical vs horizontal control bitfields at +0x38, appends `pCtrl` to `m_controls` (asserting `m_nNum <= m_nAlloc` line `0x77C`, growing from 16 via `0x514680`), and registers `&pCtrl->m_nListenerAnchor` via `0x521e00`.
 * 4. Sets `m_bFlag7 = bFlag7`, `m_bFlag2 = 1`, and calls `UpdateLayout()` (0x522610).
 * 
 * Modding & Codegen Notes:
 * Key hook point for UI mods modifying inventory/journal/shop list population or item ordering.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
    void LogWarning(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CGuiListBox;

class CGuiControl {
public:
    unsigned char m_pad00[0x04];
    int m_nListenerAnchor;
    unsigned char m_pad08[0x20];
    CGuiListBox* m_pParentList;
    unsigned char m_pad2C[0x0C];
    uint32_t m_bCtrlFlag0 : 1;
    uint32_t m_bCtrlFlag1 : 1;
    uint32_t m_bCtrlFlag2 : 1;
    uint32_t m_bCtrlFlag3 : 1;
    uint32_t m_bCtrlFlag4 : 1;
    uint32_t m_bCtrlFlag5 : 1;
    unsigned char m_pad3C[0x08];
    int m_nListIndex;
};

class CGuiControlList {
public:
    int m_nNum;
    int m_nAlloc;
    CGuiControl** m_pElements;

    void Allocate(int nNewSize);

    CGuiControl* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    int Find(CGuiControl* pCtrl) {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElements[i] == pCtrl) {
                return i;
            }
        }
        return -1;
    }

    void Add(CGuiControl* pCtrl) {
        if (m_nNum > m_nAlloc) {
            g_pExoBase->m_pExoDebug->Assert(0x77C, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 16);
        }
        m_pElements[m_nNum++] = pCtrl;
    }
};

class CGuiListenerSet {
public:
    void AddListener(int* pAnchor);
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x4F0];
    CGuiControlList m_controls;
    CGuiListenerSet m_listeners;
    unsigned char m_pad500[0x14];
    uint32_t m_bFlag0 : 1;
    uint32_t m_bFlag1 : 1;
    uint32_t m_bFlag2 : 1;
    uint32_t m_bFlag3 : 1;
    uint32_t m_bFlag4 : 1;
    uint32_t m_bFlag5 : 1;
    uint32_t m_bFlag6 : 1;
    uint32_t m_bFlag7 : 1;
    uint32_t m_nReserved8 : 8;
    uint32_t m_bVerticalLayout : 1;

    void ClearControls();
    void UpdateLayout();

    void AddControls(CGuiControlList* pInputList, int bFlag0, int bFlag1, int bFlag7, int bCheckDuplicates);
};

void CGuiListBox::AddControls(CGuiControlList* pInputList, int bFlag0, int bFlag1, int bFlag7, int bCheckDuplicates) {
    int nAdded = 0;
    int nCount = pInputList->m_nNum;
    ClearControls();
    m_bFlag0 = bFlag0;
    m_bFlag1 = bFlag1;

    for (int i = 0; i < nCount; i++) {
        CGuiControl* pCtrl = (*pInputList)[i];
        if (bCheckDuplicates && m_controls.Find(pCtrl) != -1) {
            g_pExoBase->m_pExoDebug->LogWarning(0x10F5, ".\\cguicontrol.cpp", "CGuiListBox::AddControls - duplicate entry, pruning");
            continue;
        }
        pCtrl->m_pParentList = this;
        pCtrl->m_nListIndex = nAdded;
        if (m_bVerticalLayout) {
            pCtrl->m_bCtrlFlag2 = 0;
            pCtrl->m_bCtrlFlag3 = 1;
            pCtrl->m_bCtrlFlag4 = 0;
            pCtrl->m_bCtrlFlag5 = 1;
        } else {
            pCtrl->m_bCtrlFlag2 = 0;
            pCtrl->m_bCtrlFlag4 = 1;
            pCtrl->m_bCtrlFlag5 = 0;
        }
        nAdded++;
        m_controls.Add(pCtrl);
        m_listeners.AddListener(&pCtrl->m_nListenerAnchor);
    }

    m_bFlag7 = bFlag7;
    m_bFlag2 = 1;
    UpdateLayout();
}
