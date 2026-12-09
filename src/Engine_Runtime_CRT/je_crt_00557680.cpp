// Function: je_crt_00557680
// Address:  0x00557680 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:54:40.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557680
/*
 * Notes:
 * Member function CGuiLoadSavePanel::OnDeleteConfirmed(void* pSender, void* pEvent) in the save/load GUI menu subsystem (0x00557680, 198 bytes, __thiscall, 0x10-byte local frame).
 * 
 * Role and Algorithm:
 * Event callback invoked when the player confirms deletion of a saved game. Ignores any event whose identifier pEvent is neither (void*)1 nor the global confirmation event sentinel (0x0075b528).
 * Computes the clamped post-deletion selection row as min((int)m_nSelectedRow, m_nSaveCount - 2) using the 16-bit signed selection index at offset 0x1102 and the current save count at offset 0x10D4. Plays UI sound 7 via g_pGameApp->m_pAudioManager->PlayUiSound (offset 0xB4 -> 0x005613a0), deletes the active save ID stored at offset 0x1AEC via g_pGameApp->m_pSaveManager->DeleteSaveGame (offset 0xA0 -> 0x004244c0), repopulates the save list control at offset 0xBE4 via PopulateSaveList (0x00558010), and restores selection via SelectItem(nTargetRow, 0) (0x00523a40).
 * If no saves remain (m_nSaveCount <= 0), dims the delete button at offset 0x5DC via SetColor(1.0f, 0.3f, 1.0f, 0, 0, 1) (0x0052a640) and resets the preview image at offset 0x1600 to the default "jadelogo" CResRef texture via SetTextureResRef(&resLogo, 0) (0x00526b70).
 * 
 * Compiler Codegen Notes:
 * Inlining the repeated m_nSaveCount - 2 subexpression lets MSVC 7.1 emit add eax, -2 and color nTargetRow in edi / &m_SaveList in ebx. Modeling CResRef as four 32-bit fields avoids the /GS stack buffer cookie, matching the exact 0x10-byte local frame.
 */

extern int g_ConfirmEventSentinel;

class CResRef {
public:
    int m_n0;
    int m_n1;
    int m_n2;
    int m_n3;
    CResRef(const char* szName);
};

class CAudioManager {
public:
    void PlayUiSound(int nSoundId);
};

class CSaveGameManager {
public:
    void DeleteSaveGame(int nSaveId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CSaveGameManager* m_pSaveManager;
    unsigned char m_padA4[0x10];
    CAudioManager* m_pAudioManager;
};

extern CGameApp* g_pGameApp;

class CGuiListBox {
public:
    void SelectItem(int nIndex, int bNotify);
};

class CGuiButton {
public:
    void SetColor(float fR, float fG, float fB, int nParam4, int nParam5, int nParam6);
};

class CGuiTextureWidget {
public:
    void SetTextureResRef(CResRef* pResRef, int bAsync);
};

class CGuiLoadSavePanel {
public:
    unsigned char m_pad00[0x5dc];
    CGuiButton m_DeleteButton;
    unsigned char m_pad5DD[0x607];
    CGuiListBox m_SaveList;
    unsigned char m_padBE5[0x4ef];
    int m_nSaveCount;
    unsigned char m_pad10D8[0x2a];
    short m_nSelectedRow;
    unsigned char m_pad1104[0x4fc];
    CGuiTextureWidget m_PreviewImage;
    unsigned char m_pad1601[0x4eb];
    int m_nSelectedSaveId;

    void PopulateSaveList(CGuiListBox* pList);
    void OnDeleteConfirmed(void* pSender, void* pEvent);
};

void CGuiLoadSavePanel::OnDeleteConfirmed(void* pSender, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_ConfirmEventSentinel) {
        return;
    }

    int nTargetRow = m_nSelectedRow;
    if (nTargetRow >= m_nSaveCount - 2) {
        nTargetRow = m_nSaveCount - 2;
    }

    g_pGameApp->m_pAudioManager->PlayUiSound(7);
    g_pGameApp->m_pSaveManager->DeleteSaveGame(m_nSelectedSaveId);

    PopulateSaveList(&m_SaveList);
    m_SaveList.SelectItem(nTargetRow, 0);

    if (m_nSaveCount <= 0) {
        m_DeleteButton.SetColor(1.0f, 0.3f, 1.0f, 0, 0, 1);
        CResRef resLogo("jadelogo");
        m_PreviewImage.SetTextureResRef(&resLogo, 0);
    }
}
