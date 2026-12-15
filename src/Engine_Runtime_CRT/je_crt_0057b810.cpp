// Function: je_crt_0057b810
// Address:  0x0057b810 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:33:26.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b810
/*
 * Notes:
 * Virtual destructor for a multi-list GUI panel (`CGuiInventoryPanel::~CGuiInventoryPanel`, vtable `0x6ffb70`, derived from `CGuiPanel` at `0x0000`..`0x00d3`).
 * 
 * Member layout & teardown order (SEH states `0x12` down to `-1`):
 * - Destructor body (`state 0x12`): explicitly clears `m_aPrimaryEntries` (`CExoArrayList` at `+0x390c`, backing buffer at `+0x3914`, capacity at `+0x3910`), freeing the heap buffer if non-null and zeroing pointer, capacity, and element count.
 * - Embedded `CExoArrayList` members (`states 0x11..0x10`): destroys `m_aSecondaryEntries` (`+0x3918`, buffer `+0x3920`) and `m_aPrimaryEntries` (`+0x390c`, buffer `+0x3914`) via inline `~CExoArrayList()`.
 * - Embedded GUI widgets (`states 0x0f..0x00`): destroys 2 footer `CGuiLabel`s (`+0x36fc`, `+0x350c`, `0x1f0` B each), 3 `CGuiButton`s (`+0x3248`, `+0x2f84`, `+0x2cc0`, `0x2c4` B each), 3 detail `CGuiLabel`s (`+0x2ad0`, `+0x28e0`, `+0x26f0`), 1 main `CGuiListBox` (`+0x21a4`, `0x54c` B), a 4-element `CGuiListBox[4]` array (`+0x0c74`, torn down via `__ehvec_dtor`), and 6 header `CGuiLabel`s (`+0x0a84`..`+0x00d4`).
 * - Base class (`state -1`): invokes `CGuiPanel::~CGuiPanel()` (`0x51e490`).
 * 
 * Codegen notes:
 * - Because `m_aPrimaryEntries` is cleared in the body before its automatic member destructor runs, MSVC emits a second null-check on `[esi+0x3914]` at SEH state `0x10`.
 * - Total panel size up to the second array list is `0x3924` bytes.
 */

#include <stddef.h>

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    void Clear() {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nArraySize = 0;
        }
        m_nNumElements = 0;
    }
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];
    virtual ~CGuiPanel();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];
    ~CGuiLabel();
};

class CGuiButton {
public:
    unsigned char m_data[0x2c4];
    ~CGuiButton();
};

class CGuiListBox {
public:
    unsigned char m_data[0x54c];
    ~CGuiListBox();
};

class CGuiInventoryPanel : public CGuiPanel {
public:
    CGuiLabel m_lblHeader0;
    CGuiLabel m_lblHeader1;
    CGuiLabel m_lblHeader2;
    CGuiLabel m_lblHeader3;
    CGuiLabel m_lblHeader4;
    CGuiLabel m_lblHeader5;
    CGuiListBox m_aCategoryLists[4];
    CGuiListBox m_detailList;
    CGuiLabel m_lblDetail0;
    CGuiLabel m_lblDetail1;
    CGuiLabel m_lblDetail2;
    CGuiButton m_btnAction0;
    CGuiButton m_btnAction1;
    CGuiButton m_btnAction2;
    CGuiLabel m_lblFooter0;
    CGuiLabel m_lblFooter1;
    unsigned char m_pad38ec[0x20];
    CExoArrayList<int> m_aPrimaryEntries;
    CExoArrayList<int> m_aSecondaryEntries;

    virtual ~CGuiInventoryPanel();
};

CGuiInventoryPanel::~CGuiInventoryPanel() {
    m_aPrimaryEntries.Clear();
}
