// Function: je_crt_00557240
// Address:  0x00557240 (1085 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:16:21.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557240
/*
 * Notes:
 * CPanelSaveGame::OnSaveButtonClicked(CGuiControl* pControl, void* pEvent) handles the Save button click and save-slot double-click events in the save-game GUI panel (CPanelSaveGame, __thiscall).
 * 
 * Algorithm and Validation Flow:
 * 1. Event filtering: accepts only click event ID 1 or double-click event &g_eventDoubleClick; ignores all other events. Plays UI sound "gui_button_a" via CSoundManager::PlaySound on channel -1.
 * 2. Target resolution: if pControl == &m_btnSave (+0xd4), fetches the selected slot control via m_lstSaveSlots (+0xbe4)->GetSelectedItem(). Exits if null or if pControl->IsEnabled() (vtable +0x48) returns 0.
 * 3. Combat guard: queries g_pAppManager->GetWorld()->GetPlayer(); if the player exists and m_bInCombat (+0x588) is nonzero, displays modal panel 7 with TLK string 0xce3b, binds OnCombatErrorAck to events 5, 9, and 0x29 on m_btnOk (+0x2c4), enables single-button mode, and returns.
 * 4. Save metadata & overwrite check: copies pControl->m_sSaveDir (+0x4cc) into m_sSelectedSaveDir (+0x1ae0), stores &pControl->m_sSlotName (+0x2c4) in m_pSelectedSlotName (+0x1aec), and calls UpdateSelectedSaveInfo(). If m_sSelectedSaveDir is non-empty, sets TLK custom token 0 to pControl->m_sSlotLabel (+0x28c) and sets confirm StrRef to 0x7f; otherwise 0.
 * 5. Disk space and file count checks: calls GetSaveDriveRoot and GetDiskFreeSpaceExA for available bytes, resolves "SAVE:\\*" via CAliasList::ResolvePath(0xffff, 0), and counts non-dot entries with FindFirstFileA/FindNextFileA/FindClose. If free space < 25 MiB (0x1900000), sets token 0 to (0x3200000 - freeBytes) and shows error 0x181e; if fileCount + 0x65 > 0x1000, sets token 0 to (fileCount + 0x65 - 0x1000) and shows error 0x1df43 (both binding OnDiskErrorAck to events 5 and 0x29).
 * 6. Confirmation or immediate save: if confirm StrRef > 0, shows panel 7 with OnConfirmOverwrite bound to events 5, 9, and 0x29; otherwise invokes OnConfirmOverwrite(pControl, (void*)1) directly.
 * 
 * Codegen notes: /GS buffer-protected frame (0x184 B) with 5 SEH states; using a scoped CExoString for the click sound, inline getters on CAppManager/CExoBase, CExoString::IsEmpty(), and early returns on the two disk-error guards reproduces exact stack slot ordering and tail-merging.
 */

struct WIN32_FIND_DATAA {
    unsigned int dwFileAttributes;
    unsigned int ftCreationTimeLow;
    unsigned int ftCreationTimeHigh;
    unsigned int ftLastAccessTimeLow;
    unsigned int ftLastAccessTimeHigh;
    unsigned int ftLastWriteTimeLow;
    unsigned int ftLastWriteTimeHigh;
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

extern "C" {
    __declspec(dllimport) int __stdcall GetDiskFreeSpaceExA(const char* lpDirectoryName, unsigned __int64* lpFreeBytesAvailable, unsigned __int64* lpTotalNumberOfBytes, unsigned __int64* lpTotalNumberOfFreeBytes);
    __declspec(dllimport) void* __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int __stdcall FindNextFileA(void* hFindFile, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(void* hFindFile);
}

void GetSaveDriveRoot(char* pOutDrive);

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nStringLength;

    CExoString(const char* pSource);
    CExoString(int nValue);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    const char* CStr() const;
    bool IsEmpty() const { return m_sString == 0 || m_sString[0] == '\0'; }
};

class CSoundManager {
public:
    void PlaySound(const CExoString& sSoundName, int nChannel);
};

extern CSoundManager* g_pSoundManager;

class CAliasList {
public:
    CExoString ResolvePath(const CExoString& sPath, unsigned int nFlags, int bCreate);
};

class CTlkTable {
public:
    void SetCustomToken(int nToken, const CExoString& sValue);
};

class CExoBase {
public:
    unsigned char m_pad00[0x0c];
    CAliasList* m_pAliasList;
    CTlkTable* m_pTlkTable;
    CAliasList* GetAliasList() { return m_pAliasList; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

class CPlayerCreature {
public:
    unsigned char m_pad00[0x588];
    int m_bInCombat;
};

class CWorldManager {
public:
    CPlayerCreature* GetPlayer();
};

class CPanelSaveGame;
class CGuiControl;

typedef void (CPanelSaveGame::*FGuiEventCallback)(CGuiControl*, void*);

class CGuiEventTarget {
public:
    int m_nDummy;
    void SetCallback(int nEventType, CPanelSaveGame* pTarget, FGuiEventCallback pfnCallback);
};

class CGuiMessageBox {
public:
    unsigned char m_pad00[0x2c4];
    CGuiEventTarget m_btnOk;

    void SetMessageByStrRef(unsigned int nStrRef);
    void SetSingleButtonMode(int bSingle);
};

class CGuiManager {
public:
    void ShowPanel(int nPanelId, int bArg);
    CGuiMessageBox* GetPanel(int nPanelId);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    CWorldManager* GetWorld() { return m_pWorld; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;
extern int g_eventDoubleClick;

class CGuiControl {
public:
    unsigned char m_pad04[0x288];
    CExoString m_sSlotLabel;
    unsigned char m_pad298[0x2c];
    CExoString m_sSlotName;
    unsigned char m_pad2D0[0x1fc];
    CExoString m_sSaveDir;

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual int IsEnabled();
};

class CGuiListBox {
public:
    int m_nDummy;
    CGuiControl* GetSelectedItem();
};

class CPanelSaveGame {
public:
    unsigned char m_pad00[0xd4];
    CGuiControl m_btnSave;
    unsigned char m_pad5AC[0x638];
    CGuiListBox m_lstSaveSlots;
    unsigned char m_padBE8[0xef8];
    CExoString m_sSelectedSaveDir;
    CExoString* m_pSelectedSlotName;

    void UpdateSelectedSaveInfo();
    void OnCombatErrorAck(CGuiControl* pControl, void* pEvent);
    void OnDiskErrorAck(CGuiControl* pControl, void* pEvent);
    void OnConfirmOverwrite(CGuiControl* pControl, void* pEvent);
    void OnSaveButtonClicked(CGuiControl* pControl, void* pEvent);
};

void CPanelSaveGame::OnSaveButtonClicked(CGuiControl* pControl, void* pEvent) {
    if (pEvent != (void*)1 && pEvent != (void*)&g_eventDoubleClick) {
        return;
    }

    {
        CExoString sSound("gui_button_a");
        g_pSoundManager->PlaySound(sSound, -1);
    }

    if (pControl == &m_btnSave) {
        pControl = m_lstSaveSlots.GetSelectedItem();
        if (!pControl) {
            return;
        }
    }

    if (!pControl->IsEnabled()) {
        return;
    }

    if (g_pAppManager->GetWorld()->GetPlayer() && g_pAppManager->GetWorld()->GetPlayer()->m_bInCombat) {
        g_pAppManager->GetGuiManager()->ShowPanel(7, 0);
        CGuiMessageBox* pMsgBox = g_pAppManager->GetGuiManager()->GetPanel(7);
        pMsgBox->SetMessageByStrRef(0xce3b);
        pMsgBox->m_btnOk.SetCallback(5, this, &CPanelSaveGame::OnCombatErrorAck);
        pMsgBox->m_btnOk.SetCallback(9, this, &CPanelSaveGame::OnCombatErrorAck);
        pMsgBox->m_btnOk.SetCallback(0x29, this, &CPanelSaveGame::OnCombatErrorAck);
        pMsgBox->SetSingleButtonMode(1);
        return;
    }
    m_sSelectedSaveDir = pControl->m_sSaveDir;
    m_pSelectedSlotName = &pControl->m_sSlotName;
    UpdateSelectedSaveInfo();

    unsigned int nConfirmStrRef;
    if (m_sSelectedSaveDir.IsEmpty()) {
        nConfirmStrRef = 0;
    } else {
        g_pExoBase->GetTlkTable()->SetCustomToken(0, pControl->m_sSlotLabel);
        nConfirmStrRef = 0x7f;
    }

    char szRootPath[16];
    GetSaveDriveRoot(szRootPath);
    unsigned __int64 nFreeBytesAvailable;
    GetDiskFreeSpaceExA(szRootPath, &nFreeBytesAvailable, 0, 0);

    CExoString sSavePath("SAVE:\\*");
    sSavePath = g_pExoBase->GetAliasList()->ResolvePath(sSavePath, 0xffff, 0);

    WIN32_FIND_DATAA findData;
    void* hFind = FindFirstFileA(sSavePath.CStr(), &findData);
    int nFileCount = 0;
    if (hFind != (void*)-1) {
        do {
            if (findData.cFileName[0] != '.') {
                nFileCount++;
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }

    if (nFreeBytesAvailable < 0x1900000) {
        g_pAppManager->GetGuiManager()->ShowPanel(7, 0);
        int nNeeded = 0x3200000 - (int)nFreeBytesAvailable;
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nNeeded));
        CGuiMessageBox* pMsgBox = g_pAppManager->GetGuiManager()->GetPanel(7);
        pMsgBox->SetMessageByStrRef(0x181e);
        pMsgBox->m_btnOk.SetCallback(5, this, &CPanelSaveGame::OnDiskErrorAck);
        pMsgBox->m_btnOk.SetCallback(0x29, this, &CPanelSaveGame::OnDiskErrorAck);
        return;
    }
    if (nFileCount + 0x65 > 0x1000) {
        g_pAppManager->GetGuiManager()->ShowPanel(7, 0);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nFileCount + 0x65 - 0x1000));
        CGuiMessageBox* pMsgBox = g_pAppManager->GetGuiManager()->GetPanel(7);
        pMsgBox->SetMessageByStrRef(0x1df43);
        pMsgBox->m_btnOk.SetCallback(5, this, &CPanelSaveGame::OnDiskErrorAck);
        pMsgBox->m_btnOk.SetCallback(0x29, this, &CPanelSaveGame::OnDiskErrorAck);
        return;
    }
    if (nConfirmStrRef > 0) {
        g_pAppManager->GetGuiManager()->ShowPanel(7, 0);
        CGuiMessageBox* pMsgBox = g_pAppManager->GetGuiManager()->GetPanel(7);
        pMsgBox->SetMessageByStrRef(nConfirmStrRef);
        pMsgBox->m_btnOk.SetCallback(5, this, &CPanelSaveGame::OnConfirmOverwrite);
        pMsgBox->m_btnOk.SetCallback(9, this, &CPanelSaveGame::OnConfirmOverwrite);
        pMsgBox->m_btnOk.SetCallback(0x29, this, &CPanelSaveGame::OnConfirmOverwrite);
    } else {
        OnConfirmOverwrite(pControl, (void*)1);
    }
}
