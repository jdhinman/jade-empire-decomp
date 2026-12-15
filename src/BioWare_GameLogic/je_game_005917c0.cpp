// Function: je_game_005917c0
// Address:  0x005917c0 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:21:24.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005917c0
/*
 * Notes:
 * Configures one of three selectable option button slots on a BioWare Aurora UI panel (CGuiMinigamePanel::ConfigureSlot, __thiscall, 0x18 bytes of stack arguments, ret 0x18).
 * 
 * Parameters:
 * - this (ECX): panel instance.
 * - nSlot ([esp+0x1c]): slot index (0..2), indexing m_aSlots[] with element stride 0x514 (1300 bytes).
 * - nStrRef ([esp+0x20]): talk-table string reference passed to the slot's sub-control at +0x28c (offset 0x1e04 from panel base).
 * - sText ([esp+0x24..0x2f]): 12-byte CExoString passed by value (destroyed on exit via ~CExoString).
 * - nUserData ([esp+0x30]): integer tag/flag stored at slot +0x4c (offset 0x1bc4 from panel base).
 * 
 * Layout & side effects:
 * - 0x1b78..0x2ab3: CGuiOptionButton m_aSlots[3] (3 x 0x514 bytes).
 * - 0x2ab4..0x2abf: int m_aSlotActive[3], marked 1 for nSlot.
 * - 0x2ac0: int m_nNextSlot, incremented by 1; when it reaches 3, it wraps/resets to -1 (indicating all three slots are populated).
 * 
 * Algorithm & codegen: Sets the sub-control's StrRef, stores m_nUserData, and calls SetButtonText(sText, sText, 0) (passing two by-value CExoString copies under MSVC 7.1 /EHsc SEH states 0 -> 1 -> 0 -> -1). MSVC computes the 0x514 stride as (((nSlot << 6) + nSlot) * 5) * 4 and reuses dead argument slots for EH unwinding of the by-value CExoString copies.
 */

class CExoString {
public:
    CExoString(const CExoString& other);
    ~CExoString();

    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;
};

class CGuiTextSubControl {
public:
    void SetStrRef(int nStrRef);
    unsigned char m_pad00[0x288];
};

class CGuiOptionButton {
public:
    void SetButtonText(CExoString sPrimary, CExoString sSecondary, int bFlag);

    unsigned char m_pad00[0x4c];
    int m_nUserData;
    unsigned char m_pad50[0x23c];
    CGuiTextSubControl m_textControl;
};

class CGuiMinigamePanel {
public:
    void ConfigureSlot(int nSlot, int nStrRef, CExoString sText, int nUserData);

    unsigned char m_pad00[0x1b78];
    CGuiOptionButton m_aSlots[3];
    int m_aSlotActive[3];
    int m_nNextSlot;
};

void CGuiMinigamePanel::ConfigureSlot(int nSlot, int nStrRef, CExoString sText, int nUserData) {
    m_aSlots[nSlot].m_textControl.SetStrRef(nStrRef);
    m_aSlots[nSlot].m_nUserData = nUserData;
    m_aSlots[nSlot].SetButtonText(sText, sText, 0);
    m_aSlotActive[nSlot] = 1;
    m_nNextSlot++;
    if (m_nNextSlot == 3) {
        m_nNextSlot = -1;
    }
}
