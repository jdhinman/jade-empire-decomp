// Function: je_crt_0040d9b0
// Address:  0x0040d9b0 (3340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:29:34.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040d9b0
/*
 * Notes:
 * Role & Subsystem:
 * CAppBase::HandleStateChange() in Engine_Runtime_CRT.cpp (original source .\cappbase.cpp) processes queued game state transition requests stored in CAppBase::m_pStateRequest (+0xeb94), handling returns to the main menu/credits, new campaign creation, savegame and memory-save loading, quick-start character initialization, minigame transitions, and application exit.
 * 
 * Key Struct Offsets & Parameters:
 * - `this` (CAppBase*):
 *   - `+0x0a0` m_pCampaign (CCampaign*): campaign/area manager (+0x120 m_pMiniGame, +0x1c0 m_bForceStartArea, +0x2f4/+0x2f8 m_nParam1/2)
 *   - `+0x0b4` m_pGuiManager (CGuiManager*): menu manager (+0x88 m_bInGameHud)
 *   - `+0x0b8` m_pOptions (CGameOptions*): audio/gameplay options (+0x94 m_nMusicVolume)
 *   - `+0x0dc` m_inputManager (CInputManager)
 *   - `+0xeb94` m_pStateRequest (CStateChangeRequest*): queued transition descriptor (+0x00 m_nType 1..7, +0x04/+0x08 params, +0x0c m_nErrorStrRef, +0x60 m_nLoadFlags, +0x64 m_nShowCredits, +0x68..+0x9c character stats/styles/name/difficulty/appearance/gender, +0xa4 save metadata, +0xac quick-start difficulty, +0xf4 m_bLoadFromMemory)
 *   - `+0xeb98` m_pPartyController (CPartyController*)
 *   - `+0xebbc` m_saveMetadata, `+0xed50` m_bLoadedFromMemory
 * - CPlayerCreature: +0x08 m_areaId, +0x464 m_aStyles (CExoArrayList<CCombatStyle*>), +0x4cc m_nAppearance, +0x7f4 m_sName (CTlkString), +0x810 m_quickSlots, +0x838 m_nActiveSlot, +0x93c..+0x944 Body/Spirit/Mind, +0x95c m_nGender, +0x964 m_sSoundSet, +0x9dc m_sStartArea, +0x9e8 m_sStartWaypoint, +0x12e8 m_nBaseAppearance.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 if m_pStateRequest is null; sets g_bInStateTransition = 1. Unless type == 7 (exit), runs CleanupBeforeTransition(), closes all menus, and stops all audio; for type == 7 closes menu 0x41.
 * 2. Dispatches on m_pStateRequest->m_nType (7-entry jump table):
 *    - Case 1: closes menu 0x41, opens credits (0x3a) or main menu (2) with optional modal error dialog (7) when m_nErrorStrRef > 0.
 *    - Case 2: opens main menu (2).
 *    - Cases 3/4/6: closes menu 2, applies options, propagates params to campaign, and runs a nested switch: Case 3 starts a new campaign and initializes player stats, 2 combat styles, quick slots, DefaultSoundSet from appearance 2DA, and difficulty; Case 4 loads either a memory save or disk save and copies save metadata; Case 6 loads a quick-start save and applies player customization. On load/start failure queues a CErrorStateRequest (0xab05 or 0xb768) and returns 0. Then enables in-game HUD, allocates CPartyController(2) if null, resets input, enters either the player's override start area or masked area index with lowercased start tag, and applies music volume.
 *    - Case 5: resets input, starts minigame on CCampaign, and sets the minigame script.
 *    - Case 7: calls exit(0). Default: clears bDeleteRequest.
 * 3. For non-exit transitions, sleeps 100 ms, pumps pending Win32 messages across 100 iterations, updates audio mode (minigame=1, main menu=0, else UpdateVolume), frees m_pStateRequest when bDeleteRequest is set, and returns m_pStateRequest == NULL.
 * 
 * Modding Hooks & Codegen Notes:
 * Modders can customize new-game/quick-start starting styles, attributes, and default sound sets via appearance 2DA DefaultSoundSet and state request fields. Exact codegen depends on inline getters on CStateChangeRequest/CAreaObjectId/CGameOptions, throw() on CErrorStateRequest ctor, inline CExoArrayList::Add(T) wrapper over AddInternal(T const&), __forceinline Clear(), and inline SetStartWaypoint/SetStartArea(const CExoString&).
 */

#include <stddef.h>
#include <stdlib.h>

struct HWND__;
typedef struct HWND__* HWND;
typedef unsigned int UINT;
typedef unsigned int WPARAM;
typedef long LPARAM;
typedef long LRESULT;
typedef int BOOL;

struct POINT {
    long x;
    long y;
};

struct MSG {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    unsigned long time;
    POINT pt;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    __declspec(dllimport) BOOL __stdcall PeekMessageA(MSG* lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
    __declspec(dllimport) BOOL __stdcall GetMessageA(MSG* lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax);
    __declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG* lpMsg);
    __declspec(dllimport) LRESULT __stdcall DispatchMessageA(const MSG* lpMsg);
}

extern unsigned char g_bInStateTransition;
extern unsigned long g_nGameDifficulty;
extern int g_bUseDefaultStartTag;
extern unsigned long g_nAreaIndexMask;
extern unsigned long g_nAreaIndexShift;
extern HWND g_hMainWindow;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    int m_pad00[2];
    CExoDebug* m_pExoDebug; // +0x08
};
extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* szSource);
    int operator!=(const char* szOther) const;
    int IsEmpty() const;
    CExoString AsLowerCase() const;
};

class CTlkString {
public:
    CExoString m_sText;
    int m_nStrRef;
    int m_nLanguage;

    void operator=(const CExoString& sText) {
        m_nStrRef = -1;
        m_sText = sText;
    }
};

class CResRef {
public:
    char m_resRef[16];
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    __forceinline void Clear() {
        if (m_pElements != 0) {
            operator delete(m_pElements);
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }

    void AddInternal(T const& rElem);
    void Add(T elem) { AddInternal(elem); }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class C2DA {
public:
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* psOut);
};

class CRules {
public:
    C2DA* GetAppearance2DA();
};

struct CRulesHolder {
    CRules* m_pRules;
    CRules* GetRules() { return m_pRules; }
};
extern CRulesHolder* g_pRulesHolder;

class CSoundManager {
public:
    void StopAll();
    void SetMusicState(unsigned short nState);
    void SetMusicVolume(float fVol);
    void SetAudioMode(int nMode);
    void UpdateVolume();
};
extern CSoundManager* g_pSoundManager;

class CMessageBoxMenu {
public:
    void SetModal(int bModal);
    void SetMessageStrRef(unsigned long nStrRef);
};

class CGuiManager {
public:
    int m_pad00[34];
    int m_bInGameHud; // +0x88

    void CloseAllMenus();
    void CloseMenu(int nMenuId);
    void OpenMenu(int nMenuId, int nParam);
    CMessageBoxMenu* GetMenu(int nMenuId);
    void SetInGameHud(int bVal) { m_bInGameHud = bVal; }
};

class CGameOptions {
public:
    int m_pad00[37];
    unsigned long m_nMusicVolume; // +0x94

    void ApplyOptions();
    unsigned long GetMusicVolume() const { return m_nMusicVolume; }
};

class CInputManager {
public:
    int m_pad00[4];
    void ResetInput(unsigned long nParam, int bFlag);
};

class CCombatStyle {
public:
    int m_pad00[68]; // 0x110 bytes
    CCombatStyle();
    void InitStyle(unsigned long nStyleId, int a2, int a3, int nAppearance);
};

struct CQuickSlots {
    unsigned long m_nSlot0;
    unsigned long m_nSlot1;
    void Reset();
};

struct CAreaObjectId {
    unsigned long m_nBits;
    void SetAreaIndex(int nAreaIdx);
    unsigned long GetAreaIndex() const { return (m_nBits & g_nAreaIndexMask) >> g_nAreaIndexShift; }
};

class CPlayerCreature {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void SetMaxHealth(int nHealth); // +0xf0
    virtual void SetMaxFocus(int nFocus);   // +0xf4
    virtual void SetMaxChi(int nChi);       // +0xf8

    int m_pad04;                             // +0x04
    CAreaObjectId m_areaId;                  // +0x08
    int m_pad0C[278];                        // +0x0c..0x463
    CExoArrayList<CCombatStyle*> m_aStyles;  // +0x464..0x46f
    int m_pad470[23];                        // +0x470..0x4cb
    unsigned long m_nAppearance;             // +0x4cc
    int m_pad4D0[201];                       // +0x4d0..0x7f3
    CTlkString m_sName;                      // +0x7f4..0x807
    int m_pad808[2];                         // +0x808..0x80f
    CQuickSlots m_quickSlots;                // +0x810..0x817
    int m_pad818[8];                         // +0x818..0x837
    int m_nActiveSlot;                       // +0x838
    int m_pad83C[64];                        // +0x83c..0x93b
    unsigned long m_nBody;                   // +0x93c
    unsigned long m_nSpirit;                 // +0x940
    unsigned long m_nMind;                   // +0x944
    int m_pad948[5];                         // +0x948..0x95b
    unsigned char m_nGender;                 // +0x95c
    unsigned char m_pad95D[3];
    int m_pad960;                            // +0x960
    CExoString m_sSoundSet;                  // +0x964..0x96f
    int m_pad970[27];                        // +0x970..0x9db
    CExoString m_sStartArea;                 // +0x9dc..0x9e7
    CExoString m_sStartWaypoint;             // +0x9e8..0x9f3
    int m_pad9F4[573];                       // +0x9f4..0x12e7
    unsigned long m_nBaseAppearance;         // +0x12e8

    int GetAppearanceId();
    void SetHealth(float fVal, int bFlag);
    void SetChi(float fVal);
    void SetFocus(float fVal, int bFlag);
    void SetStartWaypoint(const CExoString& sWaypoint) { m_sStartWaypoint = sWaypoint; }
    void SetStartArea(const CExoString& sArea) { m_sStartArea = sArea; }
};

class CMiniGame {
public:
    void SetMiniGameScript(CExoString sScript);
};

class CCampaign {
public:
    int m_pad000[72];             // +0x000..0x11f
    CMiniGame* m_pMiniGame;       // +0x120
    int m_pad124[39];             // +0x124..0x1bf
    int m_bForceStartArea;        // +0x1c0
    int m_pad1C4[76];             // +0x1c4..0x2f3
    unsigned long m_nParam1;      // +0x2f4
    unsigned long m_nParam2;      // +0x2f8

    CPlayerCreature* GetPlayer();
    int LoadSaveGame(const CExoString& sPath);
    int LoadMemorySave(const CExoString& sPath);
    int StartNewCampaign();
    int FindAreaIndex(const CExoString& sAreaName);
    void EnterArea(int nAreaIdx, const CExoString& sWaypoint, unsigned long nFlags);
    void StartMiniGame(unsigned long a1, unsigned long a2, unsigned long a3, unsigned char a4, unsigned long a5, unsigned char a6, const CResRef* a7, int a8);
};

struct CStateChangeRequest {
    unsigned long m_nType;         // +0x00
    unsigned long m_nParam1;       // +0x04
    unsigned long m_nParam2;       // +0x08
    unsigned long m_nErrorStrRef;  // +0x0c
    int m_pad10[20];               // +0x10..0x5f
    unsigned long m_nLoadFlags;    // +0x60
    unsigned long m_nShowCredits;  // +0x64
    unsigned long m_nBody;         // +0x68
    unsigned long m_nSpirit;       // +0x6c
    unsigned long m_nMind;         // +0x70 (also m_bMini70 / m_bMini71 / m_szMini72)
    int m_nMaxHealth;              // +0x74
    int m_nMaxChi;                 // +0x78
    int m_nMaxFocus;               // +0x7c
    int GetMaxHealth() const { return m_nMaxHealth; }
    int GetMaxChi() const { return m_nMaxChi; }
    int GetMaxFocus() const { return m_nMaxFocus; }
    unsigned long GetParam1() const { return m_nParam1; }
    unsigned long GetParam2() const { return m_nParam2; }
    unsigned long GetBody() const { return m_nBody; }
    unsigned long GetSpirit() const { return m_nSpirit; }
    unsigned long GetMind() const { return m_nMind; }
    unsigned long GetPrimaryStyle() const { return m_nPrimaryStyle; }
    unsigned long GetSecondaryStyle() const { return m_nSecondaryStyle; }
    unsigned long GetAppearance() const { return m_nAppearance; }
    unsigned char GetGender() const { return m_nGender; }
    unsigned long GetDifficulty() const { return m_nDifficulty; }
    unsigned long GetQuickDifficulty() const { return m_nQuickDifficulty; }
    unsigned long GetShowCredits() const { return m_nShowCredits; }
    unsigned long GetLoadFlags() const { return m_nLoadFlags; }
    unsigned long m_nPrimaryStyle; // +0x80
    unsigned long m_nSecondaryStyle;// +0x84
    CExoString m_sPlayerName;      // +0x88..0x93
    unsigned long m_nDifficulty;   // +0x94
    unsigned long m_nAppearance;   // +0x98
    unsigned char m_nGender;       // +0x9c
    unsigned char m_pad9D[3];
    int m_padA0;                   // +0xa0
    int m_aSaveMetadata[2];        // +0xa4..0xab
    unsigned long m_nQuickDifficulty; // +0xac
    int m_padB0;                   // +0xb0
    CResRef m_rMiniResRef;         // +0xb4..0xc3 (m_bMiniC0 at +0xc0 inside!)
    int m_padC4[12];               // +0xc4..0xf3
    unsigned char m_bLoadFromMemory; // +0xf4

    CStateChangeRequest();
    CExoString GetLoadPath() const;
    CExoString GetQuickStartPath() const;
};

struct CMiniGameRequest {
    unsigned long m_nType;        // +0x00
    unsigned long m_nParam1;      // +0x04
    int m_pad08[22];              // +0x08..0x5f
    unsigned long m_nField60;     // +0x60
    unsigned long m_nField64;     // +0x64
    unsigned long m_nInputParam;  // +0x68
    unsigned long m_nField6C;     // +0x6c
    unsigned char m_bField70;     // +0x70
    unsigned char m_bField71;     // +0x71
    char m_szScript[66];          // +0x72..0xb3
    CResRef m_rFieldB4;           // +0xb4..0xc3 (wait: +0xc0 is byte!)
};

struct CErrorStateRequest {
    unsigned long m_nType;
    unsigned long m_nParam1;
    unsigned long m_nParam2;
    unsigned long m_nErrorStrRef;
    int m_pad10[23]; // 0x6c bytes total!
    CErrorStateRequest() throw();
};

class CPartyController {
public:
    int m_nMode;
    CPartyController(int nMode);
};

struct CSaveMetadata {
    int m_data[8];
    void CopyFrom(const void* pSrc);
};

class CAppBase {
public:
    int m_pad000[40];                // +0x000..0x09f
    CCampaign* m_pCampaign;          // +0x0a0
    int m_pad0A4[4];                 // +0x0a4..0x0b3
    CGuiManager* m_pGuiManager;      // +0x0b4
    CGameOptions* m_pOptions;        // +0x0b8
    int m_pad0BC[8];                 // +0x0bc..0x0db
    CInputManager m_inputManager;    // +0x0dc
    int m_pad0EC[15018];             // +0x0ec..0xeb93
    CStateChangeRequest* m_pStateRequest; // +0xeb94
    CPartyController* m_pPartyController; // +0xeb98
    int m_padEB9C[8];                // +0xeb9c..0xebbb
    CSaveMetadata m_saveMetadata;    // +0xebbc
    int m_padEBDC[93];               // +0xebdc..0xed4f
    int m_bLoadedFromMemory;         // +0xed50

    void CleanupBeforeTransition();
    void SetStateRequest(CErrorStateRequest* pReq, int bFlag);
    CGameOptions* GetOptions() { return m_pOptions; }

    int HandleStateChange();
};
extern CAppBase* g_pAppBase;

static inline void LogDebugTag(const CExoString&) {}

int CAppBase::HandleStateChange() {
    if (m_pStateRequest == 0) {
        return 0;
    }

    g_bInStateTransition = 1;
    unsigned long nInitType = m_pStateRequest->m_nType;
    if (nInitType != 7) {
        CleanupBeforeTransition();
        m_pGuiManager->CloseAllMenus();
        g_pSoundManager->StopAll();
    } else {
        m_pGuiManager->CloseMenu(0x41);
    }

    int bDeleteRequest = 1;
    CStateChangeRequest* pReq = m_pStateRequest;
    switch (pReq->m_nType) {
    case 1:
        if (pReq->m_nShowCredits != 0) {
            m_pGuiManager->CloseMenu(0x41);
            m_pGuiManager->OpenMenu(0x3a, 0);
        } else {
            m_pGuiManager->CloseMenu(0x41);
            m_pGuiManager->OpenMenu(2, 0);
            g_pSoundManager->SetMusicState(0);
            CStateChangeRequest* pErrReq = m_pStateRequest;
            if (pErrReq->m_nErrorStrRef > 0) {
                m_pGuiManager->OpenMenu(7, 0);
                CMessageBoxMenu* pMsgBox = m_pGuiManager->GetMenu(7);
                pMsgBox->SetModal(1);
                pMsgBox->SetMessageStrRef(pErrReq->m_nErrorStrRef);
            }
        }
        break;

    case 2:
        m_pGuiManager->OpenMenu(2, 0);
        break;

    case 3:
    case 4:
    case 6:
        {
            m_pGuiManager->CloseMenu(2);
            CStateChangeRequest* pGameReq = m_pStateRequest;
            if (pGameReq == 0) {
                g_pExoBase->m_pExoDebug->Assert(0x10c2, ".\\cappbase.cpp", 0);
            }
            m_pOptions->ApplyOptions();
            CCampaign* pCampaign = m_pCampaign;
            pCampaign->m_nParam1 = pGameReq->GetParam1();
            pCampaign->m_nParam2 = pGameReq->GetParam2();

            switch (m_pStateRequest->m_nType) {
            case 3:
                {
                    CStateChangeRequest* pSubReq = m_pStateRequest;
                    if (pSubReq == 0) {
                        g_pExoBase->m_pExoDebug->Assert(0x10d1, ".\\cappbase.cpp", 0);
                    }
                    if (!pCampaign->StartNewCampaign()) {
                        CErrorStateRequest* pErr = new CErrorStateRequest();
                        pErr->m_nErrorStrRef = 0xab05;
                        SetStateRequest(pErr, 0);
                        return 0;
                    }
                    CPlayerCreature* pPlayer = pCampaign->GetPlayer();
                    pPlayer->m_nAppearance = pSubReq->GetAppearance();
                    pPlayer->m_nBaseAppearance = pSubReq->GetAppearance();
                    pPlayer->m_nGender = pSubReq->GetGender();
                    pPlayer->m_nBody = pSubReq->GetBody();
                    pPlayer->m_nSpirit = pSubReq->GetSpirit();
                    pPlayer->m_nMind = pSubReq->GetMind();
                    pPlayer->SetMaxHealth(pSubReq->GetMaxHealth());
                    pPlayer->SetMaxChi(pSubReq->GetMaxChi());
                    pPlayer->SetMaxFocus(pSubReq->GetMaxFocus());
                    pPlayer->SetHealth((float)pSubReq->GetMaxHealth(), 0);
                    pPlayer->SetChi((float)pSubReq->GetMaxChi());
                    pPlayer->SetFocus((float)pSubReq->GetMaxFocus(), 0);
                    pPlayer->m_sName = pSubReq->m_sPlayerName;

                    pPlayer->m_aStyles.Clear();
                    pPlayer->m_aStyles.Add(new CCombatStyle());
                    pPlayer->m_aStyles.Add(new CCombatStyle());
                    pPlayer->m_aStyles[0]->InitStyle(pSubReq->GetPrimaryStyle(), 1, 0, pPlayer->GetAppearanceId());
                    pPlayer->m_aStyles[1]->InitStyle(pSubReq->GetSecondaryStyle(), 1, 0, pPlayer->GetAppearanceId());

                    pPlayer->m_quickSlots.Reset();
                    pPlayer->m_quickSlots.m_nSlot0 = pSubReq->GetPrimaryStyle();
                    pPlayer->m_quickSlots.m_nSlot1 = pSubReq->GetSecondaryStyle();
                    pPlayer->m_nActiveSlot = 0;

                    CExoString sSoundSet;
                    g_pRulesHolder->GetRules()->GetAppearance2DA()->GetCExoStringEntry(pPlayer->GetAppearanceId(), "DefaultSoundSet", &sSoundSet);
                    pPlayer->m_sSoundSet = sSoundSet;
                    g_nGameDifficulty = pSubReq->GetDifficulty();
                }
                break;

            case 4:
                {
                    CStateChangeRequest* pSubReq = m_pStateRequest;
                    if (pSubReq == 0) {
                        g_pExoBase->m_pExoDebug->Assert(0x110d, ".\\cappbase.cpp", 0);
                    }
                    g_nGameDifficulty = pSubReq->m_nDifficulty;
                    if (pSubReq->m_bLoadFromMemory != 0) {
                        int nErr = pCampaign->LoadMemorySave(pSubReq->GetLoadPath());
                        if (nErr) {
                            CErrorStateRequest* pErr = new CErrorStateRequest();
                            pErr->m_nErrorStrRef = 0xb768;
                            SetStateRequest(pErr, 0);
                            return 0;
                        }
                        if (!pCampaign->StartNewCampaign()) {
                            CErrorStateRequest* pErr = new CErrorStateRequest();
                            pErr->m_nErrorStrRef = 0xab05;
                            SetStateRequest(pErr, 0);
                            return 0;
                        }
                        m_bLoadedFromMemory = 1;
                    } else {
                        int nErr = pCampaign->LoadSaveGame(pSubReq->GetLoadPath());
                        if (nErr) {
                            CErrorStateRequest* pErr = new CErrorStateRequest();
                            pErr->m_nErrorStrRef = 0xb768;
                            SetStateRequest(pErr, 0);
                            return 0;
                        }
                    }
                    m_saveMetadata.CopyFrom(pSubReq->m_aSaveMetadata);
                }
                break;

            case 6:
                {
                    CStateChangeRequest* pSubReq = m_pStateRequest;
                    if (pSubReq == 0) {
                        g_pExoBase->m_pExoDebug->Assert(0x1144, ".\\cappbase.cpp", 0);
                    }
                    int nErr = pCampaign->LoadSaveGame(pSubReq->GetQuickStartPath());
                    if (nErr) {
                        CErrorStateRequest* pErr = new CErrorStateRequest();
                        pErr->m_nErrorStrRef = 0xb768;
                        SetStateRequest(pErr, 0);
                        return 0;
                    }
                    CPlayerCreature* pPlayer = pCampaign->GetPlayer();
                    pPlayer->m_nAppearance = pSubReq->GetAppearance();
                    pPlayer->m_nGender = pSubReq->GetGender();
                    pPlayer->m_nBody = pSubReq->GetBody();
                    pPlayer->m_nSpirit = pSubReq->GetSpirit();
                    pPlayer->m_nMind = pSubReq->GetMind();
                    pPlayer->SetMaxHealth(pSubReq->GetMaxHealth());
                    pPlayer->SetMaxChi(pSubReq->GetMaxChi());
                    pPlayer->SetMaxFocus(pSubReq->GetMaxFocus());
                    pPlayer->SetHealth((float)pSubReq->GetMaxHealth(), 0);
                    pPlayer->SetChi((float)pSubReq->GetMaxChi());
                    pPlayer->SetFocus((float)pSubReq->GetMaxFocus(), 0);
                    pPlayer->m_sName = pSubReq->m_sPlayerName;

                    pPlayer->m_aStyles.Clear();
                    pPlayer->m_aStyles.Add(new CCombatStyle());
                    pPlayer->m_aStyles.Add(new CCombatStyle());
                    pPlayer->m_aStyles[0]->InitStyle(pSubReq->GetPrimaryStyle(), 1, 0, pPlayer->GetAppearanceId());
                    pPlayer->m_aStyles[1]->InitStyle(pSubReq->GetSecondaryStyle(), 1, 0, pPlayer->GetAppearanceId());

                    pPlayer->m_quickSlots.Reset();
                    pPlayer->m_quickSlots.m_nSlot0 = pSubReq->GetPrimaryStyle();
                    pPlayer->m_quickSlots.m_nSlot1 = pSubReq->GetSecondaryStyle();
                    pPlayer->m_nActiveSlot = 0;

                    CExoString sSoundSet;
                    g_pRulesHolder->GetRules()->GetAppearance2DA()->GetCExoStringEntry(pPlayer->GetAppearanceId(), "DefaultSoundSet", &sSoundSet);
                    pPlayer->m_sSoundSet = sSoundSet;
                    g_nGameDifficulty = pSubReq->GetQuickDifficulty();
                }
                break;
            }

            m_pGuiManager->SetInGameHud(1);
            if (m_pPartyController == 0) {
                m_pPartyController = new CPartyController(2);
            }
            m_inputManager.ResetInput(pGameReq->GetShowCredits(), 0);

            CPlayerCreature* pPlayer = pCampaign->GetPlayer();
            CExoString sStartTag;
            if (pPlayer->m_sStartArea != "") {
                int nAreaIdx = pCampaign->FindAreaIndex(pPlayer->m_sStartArea);
                if (nAreaIdx != -1) {
                    pPlayer->m_areaId.SetAreaIndex(nAreaIdx);
                }
                pCampaign->m_bForceStartArea = 1;
                pCampaign->EnterArea(nAreaIdx, pPlayer->m_sStartWaypoint, pGameReq->GetLoadFlags());
                pPlayer->SetStartWaypoint("");
                pPlayer->SetStartArea("");
            } else {
                if (g_bUseDefaultStartTag != 0 && sStartTag.IsEmpty()) {
                    sStartTag = "start";
                }
                pCampaign->EnterArea(pPlayer->m_areaId.GetAreaIndex(), sStartTag.AsLowerCase(), pGameReq->GetLoadFlags());
            }

            g_pSoundManager->SetMusicVolume(g_pAppBase->GetOptions()->GetMusicVolume() * 0.01f);
        }
        break;

    case 5:
        {
            CInputManager* pInput = &m_inputManager;
            if (pInput != 0) {
                pInput->ResetInput(((CMiniGameRequest*)pReq)->m_nInputParam, 0);
            }
            if (m_pCampaign != 0) {
                CMiniGameRequest* pMiniReq = (CMiniGameRequest*)pReq;
                m_pCampaign->StartMiniGame(
                    pMiniReq->m_nField64,
                    pMiniReq->m_nParam1,
                    pMiniReq->m_nField60,
                    pMiniReq->m_bField70,
                    pMiniReq->m_nField6C,
                    pMiniReq->m_bField71,
                    &pMiniReq->m_rFieldB4,
                    *((unsigned char*)pMiniReq + 0xc0)
                );
                if (m_pCampaign->m_pMiniGame != 0) {
                    m_pCampaign->m_pMiniGame->SetMiniGameScript(pMiniReq->m_szScript);
                }
            }
        }
        break;

    case 7:
        exit(0);

    default:
        bDeleteRequest = 0;
        break;
    }

    if (g_pAppBase->m_pStateRequest->m_nType != 7) {
        Sleep(100);
        for (int i = 0; i < 100; ++i) {
            MSG msg;
            while (PeekMessageA(&msg, g_hMainWindow, 0, 0, 0)) {
                if (GetMessageA(&msg, g_hMainWindow, 0, 0)) {
                    TranslateMessage(&msg);
                    DispatchMessageA(&msg);
                }
            }
            Sleep(0);
        }
        if (m_pCampaign->m_pMiniGame != 0) {
            LogDebugTag("minigame");
            g_pSoundManager->SetAudioMode(1);
        } else if (g_pAppBase->m_pStateRequest != 0 && g_pAppBase->m_pStateRequest->m_nType == 1) {
            g_pSoundManager->SetAudioMode(0);
        } else {
            g_pSoundManager->UpdateVolume();
        }
    }

    if (bDeleteRequest) {
        operator delete(m_pStateRequest);
        m_pStateRequest = 0;
    }
    return m_pStateRequest == 0;
}
