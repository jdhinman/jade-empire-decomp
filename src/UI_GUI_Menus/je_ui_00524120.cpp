// Function: je_ui_00524120
// Address:  0x00524120 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:09.858Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00524120
/*
 * Notes:
 * CGuiNavControl::HandleNavInput processes directional focus navigation inputs for a GUI widget before delegating to the base control input handler. Using the __thiscall convention with two stack parameters—nInputCode and nInputState (cleaned via ret 0x8)—the method first checks whether nInputState is 1 (key/button press) or -1 (repeat).
 * 
 * When active, it dispatches nInputCode through a sparse 4-case switch covering directional input codes 0x0D (direction 2), 0x19 (direction 0), 0x12 (direction 1), and 0x16 (direction 3). Each case invokes the virtual method GetNeighborControl(nDirection) at vtable offset +0x68 to retrieve the adjacent focusable CGuiNavControl. If a valid neighbor is returned and the widget's m_pParentPanel pointer at offset +0x28 is non-null, it calls m_pParentPanel->SetFocusControl(pNext, 1) (vtable offset +0x08) to transfer focus. Regardless of whether navigation occurred, the method finishes by calling and returning CGuiBaseControl::HandleBaseInput(nInputCode, nInputState).
 * 
 * Under MSVC 7.1 /O2, ordering the switch cases as 0x0D, 0x19, 0x12, 0x16 reproduces the exact 13-byte indirect index table, 5-entry jump table, and tail-merged virtual call shared by cases 0x19 and 0x16.
 */

class CGuiParentPanel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(class CGuiNavControl* pControl, int bNotify);
};

class CGuiBaseControl {
public:
    unsigned char m_pad04[0x24];
    CGuiParentPanel* m_pParentPanel;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual class CGuiNavControl* GetNeighborControl(int nDirection);

    int HandleBaseInput(int nInputCode, int nInputState);
};

class CGuiNavControl : public CGuiBaseControl {
public:
    int HandleNavInput(int nInputCode, int nInputState);
};

int CGuiNavControl::HandleNavInput(int nInputCode, int nInputState) {
    if (nInputState == 1 || nInputState == -1) {
        CGuiNavControl* pNext = 0;
        switch (nInputCode) {
            case 0x0d:
                pNext = GetNeighborControl(2);
                break;
            case 0x19:
                pNext = GetNeighborControl(0);
                break;
            case 0x12:
                pNext = GetNeighborControl(1);
                break;
            case 0x16:
                pNext = GetNeighborControl(3);
                break;
            default:
                break;
        }
        if (pNext && m_pParentPanel) {
            m_pParentPanel->SetFocusControl(pNext, 1);
        }
    }
    return HandleBaseInput(nInputCode, nInputState);
}
