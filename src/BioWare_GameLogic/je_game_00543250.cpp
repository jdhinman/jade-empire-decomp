// Function: je_game_00543250
// Address:  0x00543250 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:53:19.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543250
/*
 * Notes:
 * CGuiStyleOverviewPanel::~CGuiStyleOverviewPanel is the virtual destructor of a GUI overview panel (`CGuiPanel` subclass). It explicitly clears two dynamic arrays of polymorphic GUI list elements and then unwinds all 14 member sub-objects and the `CGuiPanel` base class in reverse declaration order (`SEH` states `14` down to `-1`).
 * 
 * Class layout and member offsets:
 * - `CGuiPanel` base (`+0x00`, size `0xd4`): virtual base destructor invoked last (`SEH` state `-1`).
 * - `m_labelTitle` (`+0xd4`) and `m_labelSubtitle` (`+0x2c4`): two `CGuiLabel` controls (size `0x1f0` each, `SEH` states `0..1`).
 * - `m_aPrimaryElements` (`+0x4b4`, size `0xc`) and `m_aSecondaryElements` (`+0x4c0`, size `0xc`): `CExoArray<CGuiListElement>` (`m_nSize` at `+0x0`, `m_nAlloc` at `+0x4`, `m_pElements` at `+0x8`, `SEH` states `2..3`).
 * - `m_labelSlot0`..`m_labelSlot9` (`+0x4cc` through `+0x163c`, stride `0x1f0`): ten individual `CGuiLabel` controls (`SEH` states `4..13`).
 * 
 * Algorithm & codegen details:
 * - The destructor body calls `Clear()` on `m_aPrimaryElements` and `m_aSecondaryElements`, invoking MSVC's vector deleting destructor (`flags = 3`, vtable `+0x0`) when the array cookie at `[p - 4]` is non-zero (or `operator delete(p - 4)` when zero), then zeroing `m_pElements`, `m_nAlloc`, and `m_nSize`.
 * - Member destruction then runs `~CGuiLabel` on slots 9..0, `~CExoArray` on both arrays, `~CGuiLabel` on the two header labels, and `~CGuiPanel`.
 */

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];
    ~CGuiLabel();
};

class CGuiListElement {
public:
    virtual ~CGuiListElement();
};

template <class T>
struct CExoArray {
    int m_nSize;
    int m_nAlloc;
    T* m_pElements;

    ~CExoArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Clear() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAlloc = 0;
        }
        m_nSize = 0;
    }
};

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    unsigned char m_pad04[0xd0];
};

class CGuiStyleOverviewPanel : public CGuiPanel {
public:
    CGuiLabel m_labelTitle;
    CGuiLabel m_labelSubtitle;
    CExoArray<CGuiListElement> m_aPrimaryElements;
    CExoArray<CGuiListElement> m_aSecondaryElements;
    CGuiLabel m_labelSlot0;
    CGuiLabel m_labelSlot1;
    CGuiLabel m_labelSlot2;
    CGuiLabel m_labelSlot3;
    CGuiLabel m_labelSlot4;
    CGuiLabel m_labelSlot5;
    CGuiLabel m_labelSlot6;
    CGuiLabel m_labelSlot7;
    CGuiLabel m_labelSlot8;
    CGuiLabel m_labelSlot9;

    virtual ~CGuiStyleOverviewPanel();
};

CGuiStyleOverviewPanel::~CGuiStyleOverviewPanel() {
    m_aPrimaryElements.Clear();
    m_aSecondaryElements.Clear();
}
