// Function: je_crt_0053ff80
// Address:  0x0053ff80 (522 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:37:37.015Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053ff80
/*
 * Notes:
 * CGUICharGenMenu::ConfirmCharacterCreation (0x0053ff80, 522 B) finalizes character generation selections, configures the character preview/loading GUI screen (ID 0x41), launches the new game session, and resets menu controls (__thiscall, 0 stack args).
 * 
 * Parameters & Key Offsets:
 * - `this` (CGUICharGenMenu): m_pPanel (+0x28), m_sCharName (CExoString at +0x47c), selected stat/appearance/style fields (+0xad0, +0xcc0, +0xeb0, +0x1670, +0x1860, +0x1a50, +0x1e30, +0x2020), and difficulty/flag fields (+0x4560, +0x4564).
 * - Allocates a 0xa0-byte CCharGenStartData via `new CCharGenStartData()` (SEH-protected construction under /EHsc) and populates offsets +0x04, +0x08 (-1), +0x60..+0x84, +0x88 (CExoString name), +0x98, and +0x9c.
 * - Uses g_pAppManager->m_pGUIManager (+0xb4) and g_pAppManager->m_nFieldD460 (+0xd460).
 * 
 * Algorithm & Side Effects:
 * - Allocates and initializes CCharGenStartData with all character-creation selections from `this` and g_pAppManager.
 * - Activates GUI screen 0x41 via ActivateScreen(0x41, 0), configures its screen flags (1, 0), assigns the preview character ID returned by GetSelectedCharacterId(), and sets camera state (-1, 1).
 * - Reads two screen-specific fields (+0x1098 and +0x109c) from screen 0x41 into CCharGenStartData (+0x04 and +0x60), updates screen 0x41 render state (-1, 0), sets m_nField08 = -1, and calls g_pAppManager->LaunchCharacterGame(pData, 0).
 * - Resets three panel controls (IDs 0x46, 0x11, 0x05) via virtual slot 0 on m_pPanel followed by ResetControl().
 * 
 * Compiler Codegen Notes:
 * - `new CCharGenStartData()` automatically generates the exact SEH prologue/epilogue (`fs:[0]`), try-level 0 during construction, and delayed try-level -1 reset immediately prior to the first subsequent call (CExoString::operator=).
 * - Direct chained dereferences through g_pAppManager->m_pGUIManager->GetScreen(0x41) reproduce the exact register rotation (eax/ecx/edx) across all 24 calls.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;

    CExoString& operator=(const CExoString& rOther);
};

struct CCharGenStartData {
    int m_nField00;            // +0x00
    int m_nField04;            // +0x04
    int m_nField08;            // +0x08
    unsigned char m_pad0c[0x54];
    int m_nField60;            // +0x60
    int m_nField64;            // +0x64
    int m_nField68;            // +0x68
    int m_nField6c;            // +0x6c
    int m_nField70;            // +0x70
    int m_nField74;            // +0x74
    int m_nField78;            // +0x78
    int m_nField7c;            // +0x7c
    int m_nField80;            // +0x80
    int m_nField84;            // +0x84
    CExoString m_sCharName;    // +0x88 (8 bytes)
    unsigned char m_pad90[0x08];
    int m_nField98;            // +0x98
    unsigned char m_bField9c;  // +0x9c
    unsigned char m_pad9d[3];  // total 0xa0

    CCharGenStartData();
};

struct CGUIScreen {
    unsigned char m_pad00[0x1098];
    int m_nField1098;          // +0x1098
    int m_nField109c;          // +0x109c

    void SetScreenFlagA(int bValue);
    void SetScreenFlagB(int bValue);
    void SetPreviewId(int nId);
    void SetCameraState(int nMode, int bFlag);
    void SetRenderState(int nMode, int bFlag);
};

struct CGUIManager {
    void ActivateScreen(int nScreenId, int bFlag);
    CGUIScreen* GetScreen(int nScreenId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGUIManager* m_pGUIManager; // +0xb4
    unsigned char m_padB8[0xd3a8];
    int m_nFieldD460;           // +0xd460

    void LaunchCharacterGame(CCharGenStartData* pData, int nFlag);
};

extern CAppManager* g_pAppManager;

struct CGUIControl {
    void ResetControl();
};

struct CGUIPanel {
    virtual CGUIControl* GetControl(int nControlId);
};

struct CGUICharGenMenu {
    unsigned char m_pad00[0x28];
    CGUIPanel* m_pPanel;        // +0x28
    unsigned char m_pad2c[0x450];
    CExoString m_sCharName;     // +0x47c
    unsigned char m_pad484[0x64c];
    int m_nFieldAd0;            // +0xad0
    unsigned char m_padAd4[0x1ec];
    int m_nFieldCc0;            // +0xcc0
    unsigned char m_padCc4[0x1ec];
    int m_nFieldEb0;            // +0xeb0
    unsigned char m_padEb4[0x7bc];
    int m_nField1670;           // +0x1670
    unsigned char m_pad1674[0x1ec];
    int m_nField1860;           // +0x1860
    unsigned char m_pad1864[0x1ec];
    int m_nField1a50;           // +0x1a50
    unsigned char m_pad1a54[0x3dc];
    int m_nField1e30;           // +0x1e30
    unsigned char m_pad1e34[0x1ec];
    int m_nField2020;           // +0x2020
    unsigned char m_pad2024[0x253c];
    int m_nField4560;           // +0x4560
    unsigned char m_bField4564; // +0x4564

    int GetSelectedCharacterId();
    void ConfirmCharacterCreation();
};

void CGUICharGenMenu::ConfirmCharacterCreation()
{
    CCharGenStartData* pData = new CCharGenStartData();
    pData->m_nField98 = m_nField4560;
    pData->m_bField9c = m_bField4564;
    pData->m_nField64 = g_pAppManager->m_nFieldD460;
    pData->m_nField68 = m_nFieldAd0;
    pData->m_nField6c = m_nFieldCc0;
    pData->m_nField70 = m_nFieldEb0;
    pData->m_nField74 = m_nField1670;
    pData->m_nField78 = m_nField1860;
    pData->m_nField7c = m_nField1a50;
    pData->m_sCharName = m_sCharName;
    pData->m_nField80 = m_nField1e30;
    pData->m_nField84 = m_nField2020;

    g_pAppManager->m_pGUIManager->ActivateScreen(0x41, 0);
    g_pAppManager->m_pGUIManager->GetScreen(0x41)->SetScreenFlagA(1);
    g_pAppManager->m_pGUIManager->GetScreen(0x41)->SetScreenFlagB(0);
    g_pAppManager->m_pGUIManager->GetScreen(0x41)->SetPreviewId(GetSelectedCharacterId());
    g_pAppManager->m_pGUIManager->GetScreen(0x41)->SetCameraState(-1, 1);

    pData->m_nField04 = g_pAppManager->m_pGUIManager->GetScreen(0x41)->m_nField1098;
    pData->m_nField60 = g_pAppManager->m_pGUIManager->GetScreen(0x41)->m_nField109c;

    g_pAppManager->m_pGUIManager->GetScreen(0x41)->SetRenderState(-1, 0);
    pData->m_nField08 = -1;
    g_pAppManager->LaunchCharacterGame(pData, 0);

    m_pPanel->GetControl(0x46)->ResetControl();
    m_pPanel->GetControl(0x11)->ResetControl();
    m_pPanel->GetControl(0x05)->ResetControl();
}
