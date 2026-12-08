// Function: je_crt_00577bb0
// Address:  0x00577bb0 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:43:43.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577bb0
/*
 * Notes:
 * sub_00577bb0 is the click handler (OnEvent(CGuiControl* pControl, int nEvent), __thiscall, ret 8) of an options/settings GUI screen with a two-mode layout (m_nMode at +0x4f88, 0 or 1). Event 1 only. It reads the clicked control's GUI id at +0x1c4. For ids 0xb0 and 0xb2 (a pair of choice buttons, e.g. two options of a binary setting) it walks 10 option slots (0x2c4-byte controls at +0x1268) and calls je_crt_00577a90(slot.m_nValue, mode) for each. Results go into int[10] at +0x3edc in mode 0 or int[10] at +0x3f04 in mode 1, so two parallel caches are kept per mode. It then shows and refreshes a preview object (pointer at +0x4f94) through the GUI manager at +0x28 (je_ui_0051d6e0 show(obj,1,1), je_ui_0051d7a0 refresh(obj)), sets the preview label (+0x28c) to string ref 0x78, and records which button was pressed (1 if id != 0xb0) in the state object at +0x4f84: field +0x180 in mode 1, +0x184 in mode 0. Finally it calls je_crt_00577b00 to update the display. For id 0xb4 it switches the embedded toggle at +0xfd0 on via its vtable slot 13, focuses it via the screen's SetFocus (slot 2), and sets the dirty flag at +0x4f8c. Compiler note: compute the bool into a local before caching the state pointer to reproduce the ecx/eax colouring.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CGuiControl
{
    char m_aData[0x1c4];
    int  m_nControlId;
};

struct CGuiLabel
{
    char m_aData[4];
    void SetStrRef(int nStrRef);
};

struct CGuiObject
{
    char      m_aData[0x28c];
    CGuiLabel m_Label;
};

struct CGuiManager
{
    void ShowObject(CGuiObject* pObject, int bShow, int bAnimate);
    void RefreshObject(CGuiObject* pObject);
};

struct CToggleButton
{
    PAD10(a)
    PAD1(b0) PAD1(b1) PAD1(b2)
    virtual void SetState(int bOn);

    char m_aData[0x298 - 4];
};

struct COptionSlot
{
    int  m_nValue;
    char m_aData[0x2c4 - 4];
};

struct COptionsState
{
    char m_aData[0x180];
    int  m_nPrimaryChoice;
    int  m_nSecondaryChoice;
};

struct COptionsScreen
{
    virtual void Pad0();
    virtual void Pad1();
    virtual void SetFocus(void* pControl, int bSilent);

    char           m_aData0[0x28 - 4];
    CGuiManager*   m_pGuiManager;
    char           m_aData1[0xfd0 - 0x2c];
    CToggleButton  m_Toggle;
    COptionSlot    m_aSlots[10];
    char           m_aData2[0x3edc - 0x2e10];
    int            m_aPrimaryValues[10];
    int            m_aSecondaryValues[10];
    char           m_aData3[0x4f84 - 0x3f2c];
    COptionsState* m_pState;
    int            m_nMode;
    int            m_bDirty;
    int            m_nUnused;
    CGuiObject*    m_pPreview;

    int  ComputeSlotValue(int nValue, int nMode);
    void UpdateDisplay();
    void OnEvent(CGuiControl* pControl, int nEvent);
};

void COptionsScreen::OnEvent(CGuiControl* pControl, int nEvent)
{
    if (nEvent == 1) {
        int nControlId = pControl->m_nControlId;
        if (nControlId == 0xb0 || nControlId == 0xb2) {
            for (int i = 0; i < 10; i++) {
                if (m_nMode == 0) {
                    m_aPrimaryValues[i] = ComputeSlotValue(m_aSlots[i].m_nValue, 0);
                } else if (m_nMode == 1) {
                    m_aSecondaryValues[i] = ComputeSlotValue(m_aSlots[i].m_nValue, 1);
                }
            }
            m_pGuiManager->ShowObject(m_pPreview, 1, 1);
            m_pGuiManager->RefreshObject(m_pPreview);
            m_pPreview->m_Label.SetStrRef(0x78);
            int bValue = (nControlId != 0xb0);
            COptionsState* pState = m_pState;
            if (m_nMode == 1) {
                pState->m_nPrimaryChoice = bValue;
            } else {
                pState->m_nSecondaryChoice = bValue;
            }
            UpdateDisplay();
        } else if (nControlId == 0xb4) {
            m_Toggle.SetState(1);
            SetFocus(&m_Toggle, 0);
            m_bDirty = 1;
        }
    }
}
