// Function: je_crt_00458370
// Address:  0x00458370 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:51.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458370
/*
 * Notes:
 * CDialogState::ClearActiveSpeaker resets the active speaker state handle and deactivates the associated speaker UI panel. Using the __thiscall convention with zero stack parameters (ret), the method writes 0 to the 32-bit integer field m_nSpeakerHandle at offset +0x70 on CDialogState.
 * 
 * It then loads the CDialogSpeakerPanel* pointer m_pPanel from offset +0x48, dereferences its vtable, pushes 0 as the single boolean/integer argument, and invokes the virtual method SetActive(0) at vtable offset +0x08. The caller is expected to guarantee that m_pPanel is non-null since no null guard is performed before dereferencing.
 * 
 * Under MSVC 7.1 /O2, clearing m_nSpeakerHandle before loading m_pPanel into ecx produces the exact 6-instruction sequence (mov [ecx+0x70], 0; mov ecx, [ecx+0x48]; mov eax, [ecx]; push 0; call [eax+0x8]; ret) across all 18 bytes.
 */

class CDialogSpeakerPanel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetActive(int bActive);
};

class CDialogState {
public:
    unsigned char m_pad00[0x48];
    CDialogSpeakerPanel* m_pPanel;
    unsigned char m_pad4c[0x24];
    int m_nSpeakerHandle;

    void ClearActiveSpeaker();
};

void CDialogState::ClearActiveSpeaker() {
    m_nSpeakerHandle = 0;
    m_pPanel->SetActive(0);
}
