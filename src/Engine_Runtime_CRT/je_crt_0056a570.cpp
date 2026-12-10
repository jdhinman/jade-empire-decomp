// Function: je_crt_0056a570
// Address:  0x0056a570 (1881 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:00:24.177Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a570
/*
 * Notes:
 * CGUIMainMenuPanel::OnButtonClicked (0x0056a570, 1,881 bytes, UI/Main Menu Panel subsystem, .\cpanelmenu.cpp) handles button activation and New Game launch validation for the main menu panel.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CGUIMainMenuPanel): panel owner at +0x28, panel fade alpha `m_fAlpha` at +0x3d8, signed 16-bit `m_nSelectedIdx` at +0x7e2, `m_bStartingGame` guard at +0x1260, and `m_bWarnedDiskSpace` flag at +0x1264; virtual `SetVisible(int)` at vtable +0x3c.
 * - `pControl` (CGUIControl*): virtual `IsActionButton()` at vtable +0x48 and unsigned `m_nControlId` at +0x298.
 * - `nEvent` (int): clamped to 1 if outside [-1, 1]; events <= 0 return immediately without side effects.
 * - Globals: `g_pGameEngine` (`m_pGuiMgr` at +0xb4, `m_nLastMenuSelection` at +0xed44, `m_bPlayingCredits` at +0xed48), `g_pExoBase` (`m_pDebug` at +0x08, `m_pTlkTable` at +0x10), `g_pAudioSystem`, `g_InputManager`, `g_bSpecialFlag`, `g_bKioskMode`, and `g_nReservedSaves`.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local 12-byte `CExoString` (`sUnused`, SEH state 0), normalizes `nEvent`, records `m_nSelectedIdx` into `g_pGameEngine->m_nLastMenuSelection`, and clears `g_bSpecialFlag`.
 * 2. Action button path (`pControl->IsActionButton() != 0`): requires `m_fAlpha == 1.0f`, then dispatches 15 `m_nControlId` cases via a hybrid sparse byte-index jump table (`0x00..0xc0`: 0x6f Continue, 0x70 Load Game + clears panel 3 initialized flag at +0x2ad0, 0x80/0x74/0x72/0xc0/0x0 panel transitions) and binary/subtract chain (0x159 no-op, 0x161e/0x15b8/0x133a panel switches, 0x3d5d Credits movie checking INI `Render/NoMovies` and playing `"creditmovie"` on panel 0x41 with modal loop, stopping all audio and clearing input, 0x40ce queues a 0x64-byte `CQuitTask`, 0x1b869 extended action, 0x1d016 exit request). Valid cases finish by closing panel 0x48; `default` returns early.
 * 3. New Game path (`!IsActionButton()`): returns if `m_bStartingGame` is set, notifies owner, and outside kiosk mode enumerates `"C:\test\JadeEmpire\SavedGames\*"` via Win32 `FindFirstFileA`/`FindNextFileA`/`FindClose` and queries free space on `"C:\"` via `GetDiskFreeSpaceExA`. If unwarned and free space < 25 MB (0x1900000), displays panel 7 warning (StrRef 0x1df3e) with custom token `50 MB - free`; if unwarned and `nSaveCount + g_nReservedSaves + 1 > 4096`, displays panel 7 warning (StrRef 0x19945) with excess count; if `g_bSpecialFlag` is set, opens panel 0x4a and starts special mode; otherwise triggers `BeginNewGameTransition(1, 0.25f)`.
 * 
 * Compiler Codegen Notes:
 * Uses a 0x174-byte stack frame with `/GS` security cookie (triggered by the 320-byte `WIN32_FIND_DATAA` char arrays at `[esp+0x40]`), 4 SEH unwind states, `/G7` tuning (`add edi, 1`), `extern const float` to preserve x87 `fld DWORD PTR` / `fucompp` instead of integer bit comparison, per-case `CGUIManager*` locals to prevent cross-jumping `OpenPanel`, and indirect IAT-slot call for `FindNextFileA` so `ebx` stays a function-wide zero register (`bl`) across all four byte-zero stores.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    CExoString(const char* szStr);
    CExoString(int nVal);
    ~CExoString();
};

struct WIN32_FIND_DATAA {
    unsigned long dwFileAttributes;
    unsigned long ftCreationTime[2];
    unsigned long ftLastAccessTime[2];
    unsigned long ftLastWriteTime[2];
    unsigned long nFileSizeHigh;
    unsigned long nFileSizeLow;
    unsigned long dwReserved0;
    unsigned long dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

extern "C" {
    __declspec(dllimport) void* __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA* lpFindFileData);
    extern int (__stdcall *g_pfnFindNextFileA)(void* hFindFile, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(void* hFindFile);
    __declspec(dllimport) int __stdcall GetDiskFreeSpaceExA(
        const char* lpDirectoryName,
        unsigned __int64* lpFreeBytesAvailableToCaller,
        unsigned __int64* lpTotalNumberOfBytes,
        unsigned __int64* lpTotalNumberOfFreeBytes
    );
    int GetIniInt(const char* szSection, const char* szKey, int nDefault, int bFlagA, int bFlagB);
    void RunMovieModalLoop(int nArg0, int nArg1);
}

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CTlkTable {
    void SetCustomToken(int nTokenId, const CExoString& sValue);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
    unsigned char m_pad0C[0x04];
    CTlkTable* m_pTlkTable;
};

struct CGUIButton {
    void SetCallback(int nEvent, void* pTarget, void (*pfnCallback)(void*, void*));
};

struct CGUIPanelBase {
    unsigned char m_pad00[0x2c4];
    CGUIButton m_btnOk;                 // +0x2c4
    unsigned char m_pad2C5[0xdcb];
    int m_nMovieFlag;                   // +0x1090
    unsigned char m_pad1094[0x1a3c];
    unsigned char m_bInitialized;       // +0x2ad0

    void PlayMovie(const CExoString& sMovieName);
    void SetMessageByStrRef(int nStrRef);
    void SetSingleButtonMode(int bSingle);
};

struct CGUIManager {
    void ClosePanel(int nPanelId);
    void OpenPanel(int nPanelId, int bFlag);
    CGUIPanelBase* GetPanel(int nPanelId);
};

struct CQuitTask {
    unsigned char m_pad00[0x64];

    CQuitTask() throw();
};

struct CGameEngine {
    unsigned char m_pad00[0xb4];
    CGUIManager* m_pGuiMgr;             // +0xb4
    unsigned char m_padB8[0xec8c];
    int m_nLastMenuSelection;           // +0xed44
    int m_bPlayingCredits;              // +0xed48

    void RequestExit();
    void QueueTask(CQuitTask* pTask, int nPriority);
};

struct CAudioSystem {
    void StopAllSounds(int bFade);
};

struct CInputManager {
    void ClearState();
};

struct CGUIPanelOwner {
    void NotifyStarting(int bFlag);
};

struct CGUIControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual int IsActionButton();       // +0x48

    unsigned char m_pad04[0x294];
    unsigned int m_nControlId;          // +0x298
};

extern CGameEngine* g_pGameEngine;
extern CExoBase* g_pExoBase;
extern CAudioSystem* g_pAudioSystem;
extern CInputManager g_InputManager;
extern int g_bSpecialFlag;
extern int g_bKioskMode;
extern int g_nReservedSaves;
extern const float g_fFullAlpha;

struct CGUIMainMenuPanel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void SetVisible(int bVisible); // +0x3c

    unsigned char m_pad04[0x24];
    CGUIPanelOwner* m_pOwner;           // +0x28
    unsigned char m_pad2C[0x3ac];
    float m_fAlpha;                     // +0x3d8
    unsigned char m_pad3DC[0x406];
    short m_nSelectedIdx;               // +0x7e2
    unsigned char m_pad7E4[0xa7c];
    int m_bStartingGame;                // +0x1260
    int m_bWarnedDiskSpace;             // +0x1264

    void OnContinue();
    void HandleExtendedAction(CGUIControl* pControl, int nEvent);
    void StartSpecialMode(int bFlag);
    void BeginNewGameTransition(int bFlag, float fDuration);
    static void OnWarningDismissed(void*, void*);

    void OnButtonClicked(CGUIControl* pControl, int nEvent);
};

void CGUIMainMenuPanel::OnButtonClicked(CGUIControl* pControl, int nEvent) {
    CExoString sUnused;
    if (nEvent < -1 || nEvent > 1) {
        nEvent = 1;
    }
    if (nEvent > 0) {
        g_pGameEngine->m_nLastMenuSelection = m_nSelectedIdx;
        g_bSpecialFlag = 0;

        if (pControl->IsActionButton()) {
            if (m_fAlpha == g_fFullAlpha) {
                switch (pControl->m_nControlId) {
                case 0x6f:
                    OnContinue();
                    break;
                case 0x70:
                    SetVisible(0);
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    g_pGameEngine->m_pGuiMgr->OpenPanel(3, 0);
                    g_pGameEngine->m_pGuiMgr->GetPanel(3)->m_bInitialized = 0;
                    break;
                case 0x80:
                    SetVisible(0);
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(4, 0); }
                    break;
                case 0x74:
                    SetVisible(0);
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(8, 0); }
                    break;
                case 0x72:
                    SetVisible(0);
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(0x3a, 0); }
                    break;
                case 0xc0:
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(0x13, 0); }
                    break;
                case 0x0: {
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    CGUIManager* pMgr = g_pGameEngine->m_pGuiMgr;
                    pMgr->OpenPanel(0x26, 0);
                    break;
                }
                case 0x159:
                    break;
                case 0x161e:
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(0x1b, 0); }
                    break;
                case 0x15b8:
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(0x1d, 0); }
                    break;
                case 0x133a:
                    g_pGameEngine->m_pGuiMgr->ClosePanel(1);
                    { CGUIManager* pM = g_pGameEngine->m_pGuiMgr; pM->OpenPanel(5, 0); }
                    break;
                case 0x3d5d: {
                    if (GetIniInt("Render", "NoMovies", 0, 0, 1)) {
                        g_pGameEngine->m_pGuiMgr->OpenPanel(7, 0);
                        CGUIPanelBase* pMsgBox = g_pGameEngine->m_pGuiMgr->GetPanel(7);
                        if (!pMsgBox) {
                            g_pExoBase->m_pDebug->AssertFail(0x2ec, ".\\cpanelmenu.cpp", 0);
                        }
                        pMsgBox->SetMessageByStrRef(0x1fe54);
                        pMsgBox->SetSingleButtonMode(1);
                    } else {
                        g_pGameEngine->m_pGuiMgr->OpenPanel(0x41, 0);
                        {
                            CExoString sMovie("creditmovie");
                            CGUIManager* pGui = g_pGameEngine->m_pGuiMgr;
                            pGui->GetPanel(0x41)->PlayMovie(sMovie);
                        }
                        g_pGameEngine->m_pGuiMgr->GetPanel(0x41)->m_nMovieFlag = 0;
                        g_pGameEngine->m_bPlayingCredits = 1;
                        RunMovieModalLoop(0, 1);
                        g_pGameEngine->m_pGuiMgr->ClosePanel(0x41);
                        g_pGameEngine->m_bPlayingCredits = 0;
                    }
                    g_pAudioSystem->StopAllSounds(0);
                    g_InputManager.ClearState();
                    break;
                }
                case 0x40ce: {
                    CQuitTask* pTask = new CQuitTask();
                    g_pGameEngine->QueueTask(pTask, 0);
                    break;
                }
                case 0x1b869:
                    HandleExtendedAction(pControl, nEvent);
                    break;
                case 0x1d016:
                    g_pGameEngine->RequestExit();
                    break;
                default:
                    return;
                }
                g_pGameEngine->m_pGuiMgr->ClosePanel(0x48);
            }
        } else {
            if (m_bStartingGame) {
                return;
            }
            m_pOwner->NotifyStarting(0);
            if (!g_bKioskMode) {
                WIN32_FIND_DATAA findData;
                void* hFind = FindFirstFileA("C:\\test\\JadeEmpire\\SavedGames\\*", &findData);
                int nSaveCount = 0;
                if (hFind != (void*)-1) {
                    do {
                        ++nSaveCount;
                    } while (g_pfnFindNextFileA(hFind, &findData));
                    FindClose(hFind);
                }
                unsigned __int64 nFreeBytes;
                GetDiskFreeSpaceExA("C:\\", &nFreeBytes, 0, 0);
                if (!m_bWarnedDiskSpace && nFreeBytes < 0x1900000) {
                    g_pGameEngine->m_pGuiMgr->OpenPanel(7, 0);
                    int nNeeded = 0x3200000 - (int)nFreeBytes;
                    g_pExoBase->m_pTlkTable->SetCustomToken(0, CExoString(nNeeded));
                    CGUIPanelBase* pMsgBox = g_pGameEngine->m_pGuiMgr->GetPanel(7);
                    pMsgBox->SetMessageByStrRef(0x1df3e);
                    pMsgBox->m_btnOk.SetCallback(5, this, OnWarningDismissed);
                    m_bWarnedDiskSpace = 1;
                    return;
                }
                if (!m_bWarnedDiskSpace && nSaveCount + g_nReservedSaves + 1 > 0x1000) {
                    g_pGameEngine->m_pGuiMgr->OpenPanel(7, 0);
                    g_pExoBase->m_pTlkTable->SetCustomToken(0, CExoString(nSaveCount + g_nReservedSaves - 0xfff));
                    CGUIPanelBase* pMsgBox = g_pGameEngine->m_pGuiMgr->GetPanel(7);
                    pMsgBox->SetMessageByStrRef(0x19945);
                    pMsgBox->m_btnOk.SetCallback(5, this, OnWarningDismissed);
                    m_bWarnedDiskSpace = 1;
                    return;
                }
                if (g_bSpecialFlag) {
                    g_pGameEngine->m_pGuiMgr->OpenPanel(0x4a, 0);
                    StartSpecialMode(0);
                } else {
                    BeginNewGameTransition(1, 0.25f);
                }
            } else {
                BeginNewGameTransition(1, 0.25f);
            }
        }
    }
}
