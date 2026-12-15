// Function: je_crt_0058a520
// Address:  0x0058a520 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:25:18.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a520
/*
 * Notes:
 * Implements CGuiPanel::RebuildListButtons, which clears a GUI list box and dynamically instantiates, initializes, binds callbacks to, and populates a button control for each item label in the panel's backing array.
 * 
 * Parameters & Layout:
 * - __thiscall on CGuiPanel taking no arguments (ret 0).
 * - Key panel fields: m_listBox (+0x2C4), m_pButtonTemplate (+0x7E8), and m_aItemLabels (CExoCheckedArray<void*> at +0x1A58: m_nNumElements +0x1A58, m_nArraySize +0x1A5C, m_pElements +0x1A60).
 * - CGuiButton has size 0x2C4, virtual Initialize(CGuiRect*, CGuiControlTemplate*) at vtable +0x6C, m_nItemIndex at +0x4C, and m_label (CGuiTextLabel) at +0x28C.
 * - CGuiControlTemplate stores a 16-byte CGuiRect at offset +0x04.
 * 
 * Algorithm & Side Effects:
 * - Calls m_listBox.ClearItems() to remove existing list entries.
 * - Reads nCount = m_aItemLabels.m_nNumElements, constructs an EH-guarded CExoCheckedArray<CGuiButton*> aButtons, calls aButtons.SetSize(nCount), and copies the 16-byte template rect to a local CGuiRect.
 * - Loops i from 0 to nCount - 1: allocates a 0x2C4-byte CGuiButton via operator new, initializes it via virtual Initialize(&rect, pTemplate), stores it in aButtons[i] (with bounds assertion at exobase.h:1835), sets its label text from m_aItemLabels[i] (also bounds-checked), registers activation callback (event 0x1D) and focus callbacks (events 0x05 and 0x29), and sets m_nItemIndex = i.
 * - Populates m_listBox via PopulateItems(&aButtons, 1, 0, 0, 1), then frees aButtons.m_pElements on destruction.
 * 
 * Compiler Notes:
 * - CExoCheckedArray<T>::operator[] inline bounds checks emit the exact assertion calls against g_pExoDebug->m_pInternal; local CGuiRect copy produces the 4-dword copy before the loop.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

template <class T>
class CExoCheckedArray {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    CExoCheckedArray() : m_nNumElements(0), m_nArraySize(0), m_pElements(0) {}
    ~CExoCheckedArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoDebug->m_pInternal->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiControlTemplate {
    int m_nHeader;
    CGuiRect m_rect;
};

class CGuiTextLabel {
public:
    void SetText(void* pText);
};

class CGuiPanel;

typedef void (*GuiCallbackFn)(CGuiPanel*, int);

class CGuiButton {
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
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void Initialize(CGuiRect* pRect, CGuiControlTemplate* pTemplate);

    unsigned char m_pad04[0x48];
    int m_nItemIndex;
    unsigned char m_pad50[0x23C];
    CGuiTextLabel m_label;
    unsigned char m_pad290[0x34];

    CGuiButton();
    void RegisterCallback(int nEventId, CGuiPanel* pTarget, GuiCallbackFn pCallback);
};

class CGuiListBox {
public:
    void ClearItems();
    void PopulateItems(CExoCheckedArray<CGuiButton*>* pItems, int bParam1, int bParam2, int bParam3, int bParam4);
};

extern void OnListButtonActivated(CGuiPanel* pPanel, int nEvent);
extern void OnListButtonFocused(CGuiPanel* pPanel, int nEvent);

class CGuiPanel {
public:
    unsigned char m_pad00[0x2C4];
    CGuiListBox m_listBox;
    unsigned char m_pad2C8[0x520];
    CGuiControlTemplate* m_pButtonTemplate;
    unsigned char m_pad7EC[0x126C];
    CExoCheckedArray<void*> m_aItemLabels;

    void RebuildListButtons();
};

void CGuiPanel::RebuildListButtons() {
    m_listBox.ClearItems();

    int nCount = m_aItemLabels.m_nNumElements;
    CExoCheckedArray<CGuiButton*> aButtons;
    aButtons.SetSize(nCount);

    CGuiControlTemplate* pTemplate = m_pButtonTemplate;
    CGuiRect rect = pTemplate->m_rect;

    for (int i = 0; i < nCount; ++i) {
        CGuiButton* pButton = new CGuiButton();
        pButton->Initialize(&rect, pTemplate);
        aButtons[i] = pButton;
        pButton->m_label.SetText(m_aItemLabels[i]);
        pButton->RegisterCallback(0x1D, this, OnListButtonActivated);
        pButton->RegisterCallback(0x05, this, OnListButtonFocused);
        pButton->RegisterCallback(0x29, this, OnListButtonFocused);
        pButton->m_nItemIndex = i;
    }

    m_listBox.PopulateItems(&aButtons, 1, 0, 0, 1);
}
