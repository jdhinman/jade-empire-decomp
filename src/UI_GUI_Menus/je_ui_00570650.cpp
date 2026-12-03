// Function: je_ui_00570650
// Address:  0x00570650 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:44:22.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570650
/*
 * Notes:
 * CGuiFiveSlotPanel::OnEvent refreshes a five-slot GUI list panel whenever the incoming event parameter pParam equals (void*)1 or matches a specific static target pointer (&g_eventTarget). When triggered, it clears the state flag on m_pMgr28 (+0x28) via SetFlag(0), resets the embedded sub-controller at +0x22f4, and iterates i from 0 to 4. In each iteration it populates a 128-byte stack char buffer (protected by a /GS security cookie) via GetSlotText(i, szBuf), constructs a CExoString under an EH guard (state 0), retrieves item i from m_list2C4 (+0x2c4), calls virtual slot +0x40 (GetWidget), updates the widget's text label at +0x1b8 via SetText, and destroys the CExoString. Modders changing the number of visible slots or customizing slot text formatting can hook GetSlotText or adjust the 5-slot loop bound.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiWidget {
public:
    uint8_t m_pad00[0x1b8];
    CGuiLabel m_lbl1B8;
};

class CGuiListItem {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual CGuiWidget* GetWidget();
};

class CGuiList {
public:
    uint32_t m_pad;
    CGuiListItem* GetItem(int32_t idx);
};

class CMgr28 {
public:
    void SetFlag(int32_t flag);
};

class CSub22F4 {
public:
    void Reset();
};

extern int32_t g_eventTarget;

class CGuiFiveSlotPanel {
public:
    uint8_t m_pad00[0x28];
    CMgr28* m_pMgr28;
    uint8_t m_pad2C[0x298];
    CGuiList m_list2C4;
    uint8_t m_pad2C8[0x202c];
    CSub22F4 m_sub22F4;

    void GetSlotText(int32_t idx, char* szOut);
    void OnEvent(uint32_t nUnused, void* pParam);
};

void CGuiFiveSlotPanel::OnEvent(uint32_t nUnused, void* pParam) {
    if (pParam == (void*)1 || pParam == &g_eventTarget) {
        m_pMgr28->SetFlag(0);
        m_sub22F4.Reset();
        for (int32_t i = 0; i < 5; ++i) {
            char szBuf[128];
            GetSlotText(i, szBuf);
            CExoString sText(szBuf);
            CGuiWidget* pWidget = m_list2C4.GetItem(i)->GetWidget();
            pWidget->m_lbl1B8.SetText(sText);
        }
    }
}
