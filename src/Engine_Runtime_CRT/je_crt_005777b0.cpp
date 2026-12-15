// Function: je_crt_005777b0
// Address:  0x005777b0 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:43:35.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005777b0
/*
 * Notes:
 * Non-virtual destructor for `CGuiJournalScreen` (296 B, deriving from `CGuiMenuBase` at `+0x0000`) in `Engine_Runtime_CRT.cpp`, responsible for tearing down 13 embedded GUI subobjects in reverse construction order with full MSVC SEH unwind state tracking (`0x0C` down to `-1`).
 * 
 * Subobject teardown order & layout:
 * - `+0x2050`: `CGuiFooterWidget` (`0x00457D60`), EH state `0x0C` -> `0x0B`
 * - `+0x1E60`, `+0x1C70`: two `CGuiButton` instances (size `0x1F0`, `0x00513DF0`), EH states `0x0B` -> `0x0A` -> `0x09`
 * - `+0x1C6C`: inline `CGuiEntryArray` destructor performing `delete[] m_pItems` on a polymorphic `CGuiEntryItem` array (checks `m_pItems != 0`, inspects the element-count cookie at `[ecx-4]`, invokes vector deleting destructor vtable slot 0 with flag `3` when non-zero, or frees `[ecx-4]` directly via `operator delete` when zero)
 * - `+0x1A74`: `CGuiButton` (`0x1F0`)
 * - `+0x17B0`, `+0x14EC`, `+0x1228`: three `CGuiTextBox` instances (size `0x2C4`, `0x00517F60`)
 * - `+0x1038`: `CGuiButton` (`0x1F0`)
 * - `+0x0D5C`: `CGuiScrollPanel` (size `0x2DC`, `0x00523130`)
 * - `+0x0810`, `+0x02C4`: two `CGuiListBox` instances (size `0x54C`, `0x00523870`)
 * - `+0x00D4`: `CGuiButton` (`0x1F0`)
 * - `+0x0000`: base `CGuiMenuBase` (size `0xD4`, `0x0051E490`), EH state `-1`
 * 
 * Codegen note: All 13 EH state transitions and the inlined polymorphic `delete[]` branch match MSVC 7.1's `push ecx` SEH frame layout exactly.
 */

class CGuiMenuBase {
public:
    uint8_t m_pad[0xd4];
    ~CGuiMenuBase();
};

class CGuiButton {
public:
    uint8_t m_pad[0x1f0];
    ~CGuiButton();
};

class CGuiListBox {
public:
    uint8_t m_pad[0x54c];
    ~CGuiListBox();
};

class CGuiScrollPanel {
public:
    uint8_t m_pad[0x2dc];
    ~CGuiScrollPanel();
};

class CGuiTextBox {
public:
    uint8_t m_pad[0x2c4];
    ~CGuiTextBox();
};

class CGuiEntryItem {
public:
    virtual ~CGuiEntryItem();
};

class CGuiEntryArray {
public:
    CGuiEntryItem* m_pItems;

    ~CGuiEntryArray() {
        delete[] m_pItems;
    }
};

class CGuiFooterWidget {
public:
    uint8_t m_pad[0x10];
    ~CGuiFooterWidget();
};

class CGuiJournalScreen : public CGuiMenuBase {
public:
    CGuiButton m_btnPrimary;        // +0x00d4 (0x1f0)
    CGuiListBox m_listLeft;         // +0x02c4 (0x54c)
    CGuiListBox m_listRight;        // +0x0810 (0x54c)
    CGuiScrollPanel m_scrollPanel;  // +0x0d5c (0x2dc)
    CGuiButton m_btnSecondary;      // +0x1038 (0x1f0)
    CGuiTextBox m_textTitle;        // +0x1228 (0x2c4)
    CGuiTextBox m_textBody;         // +0x14ec (0x2c4)
    CGuiTextBox m_textStatus;       // +0x17b0 (0x2c4)
    CGuiButton m_btnFilter;         // +0x1a74 (0x1f0) -> ends 0x1c64
    uint32_t m_nReserved1C64;       // +0x1c64
    uint32_t m_nReserved1C68;       // +0x1c68
    CGuiEntryArray m_entries;       // +0x1c6c (0x004) -> ends 0x1c70
    CGuiButton m_btnConfirm;        // +0x1c70 (0x1f0)
    CGuiButton m_btnCancel;         // +0x1e60 (0x1f0)
    CGuiFooterWidget m_footer;      // +0x2050

    ~CGuiJournalScreen();
};

CGuiJournalScreen::~CGuiJournalScreen() {
}
