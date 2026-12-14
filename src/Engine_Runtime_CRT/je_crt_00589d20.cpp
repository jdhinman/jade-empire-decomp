// Function: je_crt_00589d20
// Address:  0x00589d20 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:57.943Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589d20
/*
 * Notes:
 * CGuiScreen51::OnCloseButton handles a GUI control callback that retrieves modal panel 0x51 from the screen's GUI manager and closes it. Using the __thiscall convention with two unused 32-bit stack parameters (nArg1 and nArg2, cleaned via ret 0x8), the method loads m_pGuiManager from offset +0x28 on the screen object.
 * 
 * It dereferences m_pGuiManager's vtable and invokes the virtual GetPanelById(0x51) method at vtable offset +0x00, then passes the returned CGuiModalPanel* in ecx to CGuiModalPanel::ClosePanel(). No null checks are performed on m_pGuiManager or the returned panel pointer, assuming panel 0x51 is registered while the callback is active.
 * 
 * Under MSVC 7.1 /O2, chaining m_pGuiManager->GetPanelById(0x51)->ClosePanel() emits the exact 7-instruction sequence (mov ecx, [ecx+0x28]; mov eax, [ecx]; push 0x51; call [eax]; mov ecx, eax; call ClosePanel; ret 0x8) matching all 19 bytes.
 */

class CGuiModalPanel {
public:
    void ClosePanel();
};

class CGuiManager {
public:
    virtual CGuiModalPanel* GetPanelById(int nPanelId);
};

class CGuiScreen51 {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;

    void OnCloseButton(int nArg1, int nArg2);
};

void CGuiScreen51::OnCloseButton(int nArg1, int nArg2) {
    m_pGuiManager->GetPanelById(0x51)->ClosePanel();
}
