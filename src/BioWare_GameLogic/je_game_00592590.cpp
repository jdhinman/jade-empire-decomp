// Function: je_game_00592590
// Address:  0x00592590 (1163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:46:52.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592590
/*
 * Notes:
 * GuiTechniquePanel::OnRemoveSlot is the click callback for the three equipped slots (m_lists[3] at +0x1B78, stride 0x514 bytes each) in the technique/slot assignment panel. It retrieves the clicked CGuiSlot from the CGuiEvent (vtable +0x48), ignores empty or null slots, and computes the slot index (0..2) via pointer subtraction (pSlot - m_lists). Using the prototype template stored at m_scroll0.m_pTemplate (+0x1224), it allocates a new 0x514-byte CGuiSlot (asserting at line 533 on OOM), initializes its layout and dimensions, copies the slot icon ResRef string into both icon states, binds callback event 0x1D, copies m_nItemId (+0x4C), looks up the display StrRef from column 16 of m_p2DA (+0x2AD0), and appends the new control to m_arrEntries (+0x2AC4) and m_scroll0 (+0xD00). It then clears the clicked slot, marks m_aListState[nIdx] = 0 (+0x2AB4), and compacts any occupied slots to the right (j = nIdx+1..2) leftward into m_lists[nIdx], updating m_nActiveList (+0x2AC0). Finally, it walks backward from the removed slot index to focus the nearest remaining occupied slot, or falls back to focusing m_scroll0. Modders customizing slot counts or 2DA columns should note the hardcoded 3-slot limit and column 0x10 lookup.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    CExoString(const CExoString& other);
    ~CExoString();
    CExoString& operator=(const char* sz);
    int32_t operator==(const char* sz) const;
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CResRef {
    uint32_t m_resRef[4];
    const char* GetString() const;
};

struct C2DA {
    void GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
};

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct CGuiTextField {
    uint32_t m_pad[3];
    int32_t m_nStrRef;
    int32_t operator==(const char* sz) const;
    void SetText(const CExoString& sText);
    void SetStrRef(int32_t nStrRef);
    int32_t GetStrRef() const { return m_nStrRef; }
};

struct CListTemplate {
    uint32_t m_vptr;
    CGuiRect m_rect;
    uint8_t m_pad0[0xa8 - 0x14];
    uint8_t m_a8[0x16c - 0xa8];
    uint8_t m_16c[0x230 - 0x16c];
    uint8_t m_230[4];
};

struct CGuiSlot {
    uint32_t m_pad0[(0x4c - 4) / 4];
    int32_t m_nItemId;
    uint8_t m_pad1[0x28c - 0x50];
    CGuiTextField m_text;
    uint8_t m_pad2[0x35c - 0x28c - sizeof(CGuiTextField)];
    CResRef m_resIcon;
    uint8_t m_pad3[0x514 - 0x35c - sizeof(CResRef)];

    CGuiSlot();
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void SetHighlight(int32_t bVal);
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Init(void* p230, void* pa8, void* p16c, int32_t w, int32_t h, int32_t bFlag);

    void SetIcons(CExoString s1, CExoString s2, int32_t bFlag);
    void RegisterCallback(uint32_t nEvent, void* pTarget, void* pfn);
    int32_t GetItemId() const { return m_nItemId; }
};

struct CGuiEvent {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual CGuiSlot* GetControl();
};

struct CExoArrayListSlot {
    uint32_t m_data[3];
    void Add(void* const& pSlot);
};

struct CGuiScrollList {
    uint8_t m_pad0[0x524];
    CListTemplate* m_pTemplate;
    uint8_t m_pad1[0x54c - 0x528];
    void AddItem(CExoArrayListSlot* pList, int32_t a, int32_t b, int32_t c, int32_t d);
};

extern void __cdecl OnSlotItemClick();

struct GuiTechniquePanel {
    virtual void Slot00();
    virtual void Slot04();
    virtual void SetFocus(void* pCtrl, int32_t bFlag);

    uint8_t m_pad0[0xd00 - 4];
    CGuiScrollList m_scroll0;
    uint8_t m_pad2[0x1b78 - 0xd00 - sizeof(CGuiScrollList)];
    CGuiSlot m_lists[3];
    int32_t m_aListState[3];
    int32_t m_nActiveList;
    CExoArrayListSlot m_arrEntries;
    C2DA* m_p2DA;

    void OnRemoveSlot(CGuiEvent* pEvent, void* pUnused);
};

void GuiTechniquePanel::OnRemoveSlot(CGuiEvent* pEvent, void* pUnused) {
    CGuiSlot* pSlot = pEvent->GetControl();
    if (pSlot->m_text == "empty") {
        return;
    }
    if (pSlot == 0) {
        return;
    }

    int32_t nIdx = (int32_t)(pSlot - m_lists);
    CListTemplate* pTemplate = m_scroll0.m_pTemplate;
    CGuiRect rc = pTemplate->m_rect;

    CGuiSlot* pNew = new CGuiSlot();
    if (pNew != 0) {
        pNew->Init(pTemplate->m_230, pTemplate->m_a8, pTemplate->m_16c, rc.w, rc.h, 0);

    CExoString sIcon(m_lists[nIdx].m_resIcon.GetString());
    pNew->SetIcons(sIcon, sIcon, 0);
    pNew->RegisterCallback(0x1d, this, (void*)OnSlotItemClick);

    pNew->m_nItemId = pSlot->m_nItemId;
    int32_t nStrRef;
    m_p2DA->GetINTEntry(pSlot->GetItemId(), 0x10, &nStrRef);
    pNew->m_text.SetStrRef(nStrRef);

    m_arrEntries.Add(pNew);
    m_scroll0.AddItem(&m_arrEntries, 0, 0, 0, 1);

    pSlot->m_text.SetText("");
    pSlot->m_text.SetStrRef(-1);
    pSlot->SetIcons("", "", 0);

    pSlot->m_nItemId = -1;
    m_aListState[nIdx] = 0;
    int32_t nOrigIdx = nIdx;
    m_nActiveList = nIdx;

    if (nIdx < 2) {
        for (int32_t j = nIdx + 1; j < 3; ++j) {
            if (m_aListState[j] != 0) {
                m_lists[nIdx].m_text.SetStrRef(m_lists[j].m_text.GetStrRef());
                sIcon = m_lists[j].m_resIcon.GetString();
                m_lists[nIdx].SetIcons(sIcon, sIcon, 0);
                m_lists[nIdx].m_nItemId = m_lists[j].m_nItemId;
                m_aListState[nIdx] = 1;
                m_lists[j].SetHighlight(0);
                m_lists[j].m_text.SetText("");
                m_lists[j].m_text.SetStrRef(-1);
                m_lists[j].SetIcons("", "", 0);
                m_lists[j].m_nItemId = -1;
                m_aListState[j] = 0;
                ++nIdx;
            }
        }
        m_nActiveList = nIdx;
    }

    int32_t k = nOrigIdx;
    while (k >= 0 && m_aListState[k] == 0) {
        --k;
    }
        if (k >= 0 && m_aListState[k] != 0) {
            SetFocus(&m_lists[k], 0);
        } else {
            SetFocus(&m_scroll0, 0);
        }
    } else {
        g_pLogHolder->m_pLog->Assert(0x215, "GuiTechniquePanel.cpp", "alloc failed");
    }
}
