// Function: je_crt_004f1140
// Address:  0x004f1140 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:43:02.524Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f1140
/*
 * Notes:
 * CPartyPanel::ClearPartySlot clears and hides a single party roster slot within the 13-slot party selection UI panel. Parameters: implicit this pointer in ecx (CPartyPanel*) and integer nSlotIndex. First, the function validates that nSlotIndex lies in the half-open range [0, 13); out-of-range indices immediately return 0 without modifying panel state. For valid indices, it retrieves the associated GUI slot widget via GetSlotControl(nSlotIndex). When the widget pointer is non-null, it calls ResetSlotDisplay(nSlotIndex, 0) to clear slot presentation state, writes g_nInvalidObjectId into m_aSlots[nSlotIndex].m_nObjectId (an array starting at offset 0xa68 with 140-byte / 0x8c-byte SPartySlotEntry stride), and hides the widget through virtual slot 0xb0 (SetVisible(0)). Returns 1 for any valid slot index regardless of whether a control pointer was present. MSVC 7.1 /O2 computes the 140-byte element offset using shift-sub-lea strength reduction (esi*8 - esi = 7*esi, *5 = 35*esi, *4 = 140*esi).
 */

extern unsigned int g_nInvalidObjectId;

struct CGuiSlotControl {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void SetVisible(int bVisible) = 0;
};

struct SPartySlotEntry {
    unsigned int m_nObjectId;
    unsigned int m_pad04[34];
};

struct CPartyPanel {
    unsigned int m_pad00[666];
    SPartySlotEntry m_aSlots[13];

    CGuiSlotControl* GetSlotControl(int nSlotIndex);
    void ResetSlotDisplay(int nSlotIndex, int bHighlight);
    int ClearPartySlot(int nSlotIndex);
};

int CPartyPanel::ClearPartySlot(int nSlotIndex) {
    if (nSlotIndex < 0 || nSlotIndex >= 13) {
        return 0;
    }
    CGuiSlotControl* pControl = GetSlotControl(nSlotIndex);
    if (pControl != 0) {
        ResetSlotDisplay(nSlotIndex, 0);
        m_aSlots[nSlotIndex].m_nObjectId = g_nInvalidObjectId;
        pControl->SetVisible(0);
    }
    return 1;
}
