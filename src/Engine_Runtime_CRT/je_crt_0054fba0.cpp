// Function: je_crt_0054fba0
// Address:  0x0054fba0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:55.576Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fba0
/*
 * Notes:
 * CGuiScreen4E::OnCloseButton handles a GUI control callback that retrieves modal panel 0x4E from the screen's GUI manager and closes it. Using the __thiscall convention with two unused 32-bit stack parameters (nArg1 and nArg2, cleaned via ret 0x8), the method loads m_pGuiManager from offset +0x28 on the screen object.
 * 
 * It dereferences m_pGuiManager's vtable and invokes the virtual GetPanelById(0x4E) method at vtable offset +0x00, then forwards the returned CGuiModalPanel* in ecx to CGuiModalPanel::ClosePanel(). No null checks are performed on m_pGuiManager or the returned panel pointer, assuming panel 0x4E is active whenever the callback fires.
 * 
 * Under MSVC 7.1 /O2, chaining m_pGuiManager->GetPanelById(0x4E)->ClosePanel() emits the exact 7-instruction sequence (mov ecx, [ecx+0x28]; mov eax, [ecx]; push 0x4e; call [eax]; mov ecx, eax; call ClosePanel; ret 0x8) matching all 19 bytes.
 */

class CGuiModalPanel {
public:
    void ClosePanel();
};

class CGuiManager {
public:
    virtual CGuiModalPanel* GetPanelById(int nPanelId);
};

class CGuiScreen4E {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;

    void OnCloseButton(int nArg1, int nArg2);
};

void CGuiScreen4E::OnCloseButton(int nArg1, int nArg2) {
    m_pGuiManager->GetPanelById(0x4e)->ClosePanel();
}
