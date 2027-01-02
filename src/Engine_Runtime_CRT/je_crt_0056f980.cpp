// Function: je_crt_0056f980
// Address:  0x0056f980 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:47:32.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f980
/*
 * Notes:
 * GUI panel event handler, __thiscall with two stack arguments (control, event id) and ret 8. The handler accepts the event when the control answers nonzero from virtual slot +0x44, or from virtual slot +0x50, or is the embedded control at this+0x810. It then only reacts to event ids 1 and -1. The action is a non-virtual call (0x00520380) on the embedded control at +0x810 followed by the panel's own virtual slot +8 with the address of the member at +0x1228 and 0. Class, method and member names here are inferred from behaviour and are not recovered symbols. The embedded control at +0x810 spans 0xA18 bytes up to the member at +0x1228.
 */

class CSWGuiControl {
public:
    virtual ~CSWGuiControl();
    virtual void SetExtent(void* pExtent);
    virtual void SetActiveControl(CSWGuiControl* pControl, int bPlaySound);
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual int IsButton();
    virtual void v48();
    virtual void v4c();
    virtual int IsSlider();
};

class CSWGuiListBox : public CSWGuiControl {
public:
    void ClearItems();
    unsigned char m_data[0xA14];
};

class CSWGuiOptionsPanel : public CSWGuiControl {
public:
    unsigned char m_pad0004[0x80C];
    CSWGuiListBox m_lstOptions;
    CSWGuiControl m_btnBack;

    void OnListEvent(CSWGuiControl* pControl, int nEvent);
};

void CSWGuiOptionsPanel::OnListEvent(CSWGuiControl* pControl, int nEvent) {
    if (pControl->IsButton() || pControl->IsSlider() || pControl == &m_lstOptions) {
        if (nEvent == 1 || nEvent == -1) {
            m_lstOptions.ClearItems();
            SetActiveControl(&m_btnBack, 0);
        }
    }
}
