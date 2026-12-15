// Function: je_crt_0054c5d0
// Address:  0x0054c5d0 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:55:09.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c5d0
/*
 * Notes:
 * Destructor for the character fighting style GUI panel (`CSWGuiCharStylePanel::~CSWGuiCharStylePanel`, `lti_char_style` screen).
 * 
 * Role & Hierarchy:
 * Inherits from the base GUI panel (`CGuiPanelBase`, size 0xD4), which holds `m_pGuiManager` at offset +0x28. Owns the title label (`lTitle`, +0xD4, size 0x1F0), three `CExoArrayList` containers for style selection buttons (`bStyle`, +0x2C4), style icons (`lStyleIcon`, +0x2D0), and heap-allocated style entry pointers (+0x2DC), a description list box (`lbDesc`, +0x2E8, size 0x54C), and three action buttons (`ButtonDone` at +0x834, `ButtonBack` at +0xAF8, `ButtonHelp` at +0xDBC, each 0x2C4 bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Installs the panel vtable (`0x6FB388`) and enters SEH unwind state 8.
 * 2. Queries `m_pGuiManager->GetEventDispatcher()` (vtable slot 0) for event channel `0x5F`; if non-null, re-queries the dispatcher/channel and removes `this` as a listener.
 * 3. Calls `ClearStyleEntries()` to destroy and free each entry pointer stored in the `m_aStyleEntries` list.
 * 4. Destroys all members and the base class in strict reverse declaration order across SEH states 7 down to -1.
 * 
 * Codegen Details:
 * Storing the `GetEventDispatcher()` return value in local variables before invoking `GetChannel(0x5F)` prevents MSVC 7.1 from hoisting argument pushes (`push 0x5F` / `push esi`) ahead of the virtual dispatch calls. The two `CExoArrayList` members holding polymorphic widget types inline `delete[]`, emitting MSVC's cookie check (`[ecx-4] != 0`) and vector deleting destructor call (`vtable[0](3)`), whereas the pointer-element list emits a direct `operator delete`.
 */

#include "je_common.h"

class CEventChannel {
public:
    void RemoveListener(void* pListener);
};

class CEventDispatcher {
public:
    CEventChannel* GetChannel(unsigned int nChannelId);
};

class CGuiManager {
public:
    virtual CEventDispatcher* GetEventDispatcher();
};

class CGuiPanelBase {
public:
    virtual ~CGuiPanelBase();

    unsigned char m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2C[0xA8];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_pad00[0x1F0];
};

class CGuiStyleButton {
public:
    virtual ~CGuiStyleButton();
    unsigned char m_pad04[0x2C0];
};

class CGuiStyleIcon {
public:
    virtual ~CGuiStyleIcon();
    unsigned char m_pad04[0x1EC];
};

struct CStyleListEntry {
    int m_nStyleId;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocatedSize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CGuiListBox {
public:
    ~CGuiListBox();
    unsigned char m_pad00[0x54C];
};

class CGuiButton {
public:
    ~CGuiButton();
    unsigned char m_pad00[0x2C4];
};

class CSWGuiCharStylePanel : public CGuiPanelBase {
public:
    virtual ~CSWGuiCharStylePanel();

    void ClearStyleEntries();

    CGuiLabel m_lblTitle;
    CExoArrayList<CGuiStyleButton> m_aStyleButtons;
    CExoArrayList<CGuiStyleIcon> m_aStyleIcons;
    CExoArrayList<CStyleListEntry*> m_aStyleEntries;
    CGuiListBox m_lbDescription;
    CGuiButton m_btnDone;
    CGuiButton m_btnBack;
    CGuiButton m_btnHelp;
};

CSWGuiCharStylePanel::~CSWGuiCharStylePanel() {
    CEventDispatcher* pDispatcher = m_pGuiManager->GetEventDispatcher();
    if (pDispatcher->GetChannel(0x5F) != 0) {
        CEventDispatcher* pDispatcher2 = m_pGuiManager->GetEventDispatcher();
        pDispatcher2->GetChannel(0x5F)->RemoveListener(this);
    }
    ClearStyleEntries();
}
