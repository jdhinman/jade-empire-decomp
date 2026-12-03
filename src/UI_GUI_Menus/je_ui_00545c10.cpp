// Function: je_ui_00545c10
// Address:  0x00545c10 (1556 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:18:53.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00545c10
/*
 * Notes:
 * GuiKeyBindPanel::OnConfirm drives the 7-state (0..6) key-binding confirmation workflow stored at offset +0x6778. State 0 transitions to state 1 and displays TLK string 0x1fe59 (130649) in the status label at +0x3478. State 1 advances to state 2 and starts a 1500 ms (0x5dc) timer using timeGetTime stored at +0x34b4/+0x34b8. State 2 advances to state 3. States 3 and 6 both reset m_nConfirmState to 0, restart the 1500 ms status timer, display TLK strings 0x1fe5d (130653) or 0x1fe5c (130652) respectively, iterate over all 36 (0x24) action entries in the primary (+0x620) and secondary (+0xb6c) list controls to refresh each cell label (+0x28c) via CKeyBindTable::GetKeyName (+0x34c0, slots 1 and 2, 80-byte zeroed buffer), and clear the locked flag bit (0x04) on the panel and lists while unlocking, highlighting, and enabling the three action buttons (+0x2260, +0x2524, +0x27e8). Modders adjusting the number of bindable actions must update the 0x24 loop bound and corresponding list/table capacities; custom status messages can override TLK entries 130649, 130652, and 130653 or change the 1500 ms display duration.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void* __cdecl memset(void* dst, int val, unsigned int count);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(const char* sz);
    ~CExoString();
};

struct CExoLocString {
    uint32_t m_nStringRef;
    uint32_t m_nSubStringCount;
    uint32_t m_pSubStrings;
    uint32_t m_nExtra;
    CExoLocString();
    ~CExoLocString();
    const char* CStr() const;
};

struct CTlkTable {
    uint8_t m_pad[0x0c];
    uint8_t m_bUseAltTable;
    void GetStringImpl(int32_t nStrRef, CExoLocString* pOut, int32_t nGender, int32_t bFallback);
    __forceinline void GetString(int32_t nStrRef, CExoLocString* pOut) {
        m_bUseAltTable = 0;
        GetStringImpl(nStrRef, pOut, 0, 1);
    }
};

struct CTlkHolder {
    uint8_t m_pad[0x10];
    CTlkTable* m_pTlk;
};

extern CTlkHolder* g_pTlkHolder;
extern uint32_t (__stdcall *g_pfnTimeGetTime)();

struct GuiTextCtrl {
    uint8_t m_data[0x3c];
    void SetText(const CExoString& text);
};

struct GuiCell {
    uint8_t m_pad[0x28c];
    GuiTextCtrl m_label;
};

struct GuiRow {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44();
    virtual GuiCell* GetCell();
};

struct GuiListCtrl {
    uint8_t m_pad0[0x38];
    uint32_t m_flags;
    uint8_t m_pad1[0x54c - 0x3c];
    GuiRow* GetRow(int32_t idx);
};

struct CKeyBindTable {
    void GetKeyName(int32_t nActionIdx, int32_t nSlot, char* pOutBuf);
};

struct GuiControlFlags {
    uint32_t m_bVisible : 1;
    uint32_t m_bFocused : 1;
    uint32_t m_bLocked : 1;
    uint32_t m_bEnabled : 1;
    uint32_t m_bHighlighted : 1;
    uint32_t m_bPressed : 1;
    uint32_t m_nReserved : 26;

    void ClearLocked() { m_bLocked = 0; }
    void SetHighlighted() { m_bLocked = 0; m_bPressed = 0; m_bHighlighted = 1; }
    void SetEnabled() { m_bLocked = 0; m_bEnabled = 1; }
};

struct GuiKeyBindPanel {
    uint8_t m_pad0[0x10c];
    uint32_t m_panelFlags;
    uint8_t m_pad1[0x620 - 0x110];
    GuiListCtrl m_primaryList;
    GuiListCtrl m_secondaryList;
    uint8_t m_pad2[0x2260 - (0xb6c + 0x54c)];
    GuiControlFlags m_btnConfirmFlags;
    uint8_t m_pad3[0x2524 - 0x2264];
    GuiControlFlags m_btnResetFlags;
    uint8_t m_pad4[0x27e8 - 0x2528];
    GuiControlFlags m_btnCancelFlags;
    uint8_t m_pad5[0x3478 - 0x27ec];
    GuiTextCtrl m_statusLabel;
    int32_t m_nStatusDurationMs;
    uint32_t m_nStatusStartTime;
    int32_t m_nStatusReserved;
    CKeyBindTable m_keyBindTable;
    uint8_t m_pad6[0x6778 - 0x34c1];
    uint32_t m_nConfirmState;

    void OnConfirm();
};

void GuiKeyBindPanel::OnConfirm() {
    switch (m_nConfirmState) {
        case 0: {
            m_nConfirmState = 1;
            CExoLocString loc;
            g_pTlkHolder->m_pTlk->GetString(0x1fe59, &loc);
            m_statusLabel.SetText(loc.CStr());
            break;
        }
        case 1:
            m_nConfirmState = 2;
            m_nStatusDurationMs = 0x5dc;
            m_nStatusStartTime = g_pfnTimeGetTime();
            break;
        case 2:
            m_nConfirmState = 3;
            break;
        case 3: {
            m_nConfirmState = 0;
            m_nStatusDurationMs = 0x5dc;
            m_nStatusStartTime = g_pfnTimeGetTime();
            CExoLocString loc;
            g_pTlkHolder->m_pTlk->GetString(0x1fe5d, &loc);
            m_statusLabel.SetText(loc.CStr());
            char buf[80];
            for (int32_t i = 0; i < 0x24; ++i) {
                if (m_primaryList.GetRow(i) != 0 && m_primaryList.GetRow(i)->GetCell() != 0) {
                    GuiCell* pCell = m_primaryList.GetRow(i)->GetCell();
                    memset(buf, 0, 80);
                    m_keyBindTable.GetKeyName(i, 1, buf);
                    pCell->m_label.SetText(buf);
                }
                if (m_secondaryList.GetRow(i) != 0 && m_secondaryList.GetRow(i)->GetCell() != 0) {
                    GuiCell* pCell = m_secondaryList.GetRow(i)->GetCell();
                    memset(buf, 0, 80);
                    m_keyBindTable.GetKeyName(i, 2, buf);
                    pCell->m_label.SetText(buf);
                }
            }
            m_panelFlags &= ~4u;
            m_primaryList.m_flags &= ~4u;
            m_secondaryList.m_flags &= ~4u;
            m_btnConfirmFlags.ClearLocked();
            m_btnConfirmFlags.SetHighlighted();
            m_btnConfirmFlags.SetEnabled();
            m_btnResetFlags.ClearLocked();
            m_btnResetFlags.SetHighlighted();
            m_btnResetFlags.SetEnabled();
            m_btnCancelFlags.ClearLocked();
            m_btnCancelFlags.SetHighlighted();
            m_btnCancelFlags.SetEnabled();
            break;
        }
        case 6: {
            m_nConfirmState = 0;
            m_nStatusDurationMs = 0x5dc;
            m_nStatusStartTime = g_pfnTimeGetTime();
            CExoLocString loc;
            g_pTlkHolder->m_pTlk->GetString(0x1fe5c, &loc);
            m_statusLabel.SetText(loc.CStr());
            char buf[80];
            for (int32_t i = 0; i < 0x24; ++i) {
                if (m_primaryList.GetRow(i) != 0 && m_primaryList.GetRow(i)->GetCell() != 0) {
                    GuiCell* pCell = m_primaryList.GetRow(i)->GetCell();
                    memset(buf, 0, 80);
                    m_keyBindTable.GetKeyName(i, 1, buf);
                    pCell->m_label.SetText(buf);
                }
                if (m_secondaryList.GetRow(i) != 0 && m_secondaryList.GetRow(i)->GetCell() != 0) {
                    GuiCell* pCell = m_secondaryList.GetRow(i)->GetCell();
                    memset(buf, 0, 80);
                    m_keyBindTable.GetKeyName(i, 2, buf);
                    pCell->m_label.SetText(buf);
                }
            }
            m_panelFlags &= ~4u;
            m_primaryList.m_flags &= ~4u;
            m_secondaryList.m_flags &= ~4u;
            m_btnConfirmFlags.ClearLocked();
            m_btnConfirmFlags.SetHighlighted();
            m_btnConfirmFlags.SetEnabled();
            m_btnResetFlags.ClearLocked();
            m_btnResetFlags.SetHighlighted();
            m_btnResetFlags.SetEnabled();
            m_btnCancelFlags.ClearLocked();
            m_btnCancelFlags.SetHighlighted();
            m_btnCancelFlags.SetEnabled();
            break;
        }
    }
}
