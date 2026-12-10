// Function: je_ai_0042db10
// Address:  0x0042db10 (3466 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:00:29.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042db10
/*
 * Notes:
 * CCampaign::LoadCampaignData(CResGFF* pRes, CExoString* psCharName) deserializes the top-level campaign state, area metadata, world clock, minigame list, journal, and conversation history from a save-game GFF archive, then frees pRes on every exit path.
 * 
 * Key structures and offsets on CCampaign:
 * - m_VarStore (+0x10c): campaign-level variable store loaded via CCampaignVarStore::Load.
 * - m_oidCurrentArea (+0x11c), m_pCurrentArea (+0x120), m_pCamera (+0x124), m_resStartArea (+0x128, 16B CResRef), m_pMiniGames (+0x138, heap CResRef array), m_nNumMiniGames (+0x13c), m_nHintNum (+0x140), m_nHintOverride (+0x144).
 * - m_nLoadTime (+0x158, 64-bit high-res timer), m_nTimePlayed (+0x160, 64-bit DWORD64), m_nMinCombatDiff (+0x168), m_nChapter (+0x1a0), m_nLastError (+0x1dc, set to 0x4449 on save version mismatch), m_AreaList (+0x220), m_nCountYPound (+0x31c), m_nLastRing (+0x320), m_nLoadMode (+0x350: 0=normal, 1=JadeMaster character import, 2=JadeMaster campaign), m_bLoadFinished (+0x354).
 * 
 * Algorithm and behavior:
 * 1. Clears m_bLoadFinished and m_AreaList; if IsModeActive(0, 7, 1) holds, unloads or clears the active area, resets state, and assigns INVALID_OBJECT_ID to m_oidCurrentArea.
 * 2. Fetches the GFF top-level struct and nested "Campaign" struct, validating "Version" against g_pAppManager->m_nSaveVersion (setting m_nLastError = 0x4449 on mismatch).
 * 3. When m_nLoadMode != 1: refreshes difficulty and enforces global vs. saved MinCombatDiff (forcing difficulty 3 and m_bJadeMasterMode = 1 for JadeMaster saves), reads ResRef, CameraPos (CVector), CameraOrient (CQuaternion), HintNum, HintOverride, WTCalendar/WTTimeOf into CWorldTimer, TimePlayed, Chapter, and optional RandomSeed into g_pExoBase->m_nRandomSeed; applies camera position/orientation, loads campaign and server global variables, updates MinimapMode, and parses every AreaList entry into CAreaSaveData (ResRef, Tag, AreaState, AreaName CExoLocString, AreaVisits, HintsUsed).
 * 4. Calls LoadObjects(pRes, psCharName). When m_nLoadMode != 1: resizes m_pMiniGames to MiniGameList count and reads each ResRef, loads journal via temporary CJournalLoader().Load(), stamps m_nLoadTime, restores CombatState, replays ConvHistList entries (Speaker, Text with m_bFlag10 cleared, SoundBank) into CGuiConvHistory::AddHistoryEntry, and reads CountYPound and LastRing.
 * 5. Sets m_bLoadFinished = 1, deletes pRes, and returns 1.
 * 
 * Compiler and modding notes:
 * - Uses /GS stack protection driven by CResRef::m_resRef[16] and a 13-state C++ EH unwind table. Modders extending save-game persistence can read custom fields from campaignStruct or per-area structs inside AreaList, or relax the Version check against m_nSaveVersion when loading modded saves.
 */

extern void DebugLog(const char* szFmt, ...);
extern const unsigned int INVALID_OBJECT_ID;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    const char* CStr() const;
};

struct CExoLocString {
    CExoString m_sString;      // 0x00..0x0b
    unsigned int m_nStringRef; // 0x0c
    int m_bFlag10;             // 0x10

    inline CExoLocString() : m_nStringRef(0xffffffff), m_bFlag10(1) {}
    CExoLocString(const CExoLocString& rhs);
    inline CExoLocString& operator=(const CExoLocString& rhs) {
        m_nStringRef = rhs.m_nStringRef;
        m_sString = rhs.m_sString;
        m_bFlag10 = rhs.m_bFlag10;
        return *this;
    }
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef(const char* szResRef);
    CResRef operator=(const CResRef& rhs);
};

struct CVector {
    float x;
    float y;
    float z;

    inline CVector() {}
    inline CVector(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    inline CQuaternion() {}
    inline CQuaternion(float _w, float _x, float _y, float _z) { z = _z; y = _y; x = _x; w = _w; }
};

struct CResStruct {
    int m_nStructId;
    inline CResStruct() : m_nStructId(-1) {}
};

struct CResList {
    int m_nListId;
    int m_nOffset;
    inline CResList() : m_nListId(-1), m_nOffset(-1) {}
};

struct CResGFF {
    virtual ~CResGFF();

    int GetTopLevelStruct(CResStruct* pStruct);
    int GetStructFromStruct(CResStruct* pOut, CResStruct* pParent, const char* szLabel);
    int GetList(CResList* pOut, CResStruct* pParent, const char* szLabel);
    unsigned int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pOut, CResList* pList, unsigned int nIndex);

    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned char nDefault);
    unsigned short ReadFieldWORD(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned short nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned int nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int* pSuccess, int nDefault);
    unsigned __int64 ReadFieldDWORD64(CResStruct* pStruct, const char* szLabel, int* pSuccess, unsigned __int64 nDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CResRef& defaultVal);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CExoString& defaultVal);
    CExoLocString ReadFieldCExoLocString(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CExoLocString& defaultVal);
    CVector ReadFieldVECTOR(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CVector& defaultVal);
    CQuaternion ReadFieldORIENTATION(CResStruct* pStruct, const char* szLabel, int* pSuccess, const CQuaternion& defaultVal);
};

struct CExoTimers {
    unsigned __int64 GetHighResolutionTimer();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimers* m_pTimers;       // 0x04
    unsigned char m_pad08[0x1c];
    unsigned int m_nRandomSeed;  // 0x24
};

extern CExoBase* g_pExoBase;

struct CGameOptions {
    unsigned char m_pad00[0xb0];
    unsigned int m_nDifficulty;  // 0xb0
    unsigned char m_padb4[0x1c];
    int m_nMinimapMode;          // 0xd0

    void RefreshDifficulty();
    inline unsigned int GetDifficulty() { return m_nDifficulty; }
    void SetDifficulty(unsigned int nDiff);
    void SetCombatDifficulty(unsigned int nDiff);
    inline void SetMinimapMode(int nMode) { m_nMinimapMode = nMode; }
};

struct CWorldTimer {
    void GetWorldTime(unsigned int* pCalendar, unsigned int* pTimeOfDay);
    void SetWorldTime(unsigned int nCalendar, unsigned int nTimeOfDay, int bFlag);
};

struct CGuiConvHistory {
    void AddHistoryEntry(CExoLocString* pSpeaker, CExoLocString sText, CResRef* pSoundBank);
};

struct CAppManager {
    unsigned char m_pad00[0x4];
    unsigned int m_nSaveVersion;         // 0x04
    unsigned char m_pad08[0x24];
    int m_bCombatState;                  // 0x2c
    unsigned char m_pad30[0x70];
    CGuiConvHistory* m_pConvHistory;     // 0xa0
    unsigned char m_pada4[0x14];
    CGameOptions* m_pOptions;            // 0xb8
    unsigned char m_padbc[0x14];
    CWorldTimer* m_pWorldTimer;          // 0xd0
    unsigned char m_padd4[0xec7c];
    int m_bJadeMasterMode;               // 0xed50

    inline CGameOptions* GetOptions() { return m_pOptions; }
    inline CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
    inline CGuiConvHistory* GetConvHistory() { return m_pConvHistory; }
};

extern CAppManager* g_pAppManager;

struct CGlobalVarTable {
    void Load(CResGFF* pRes);
};

struct CExoServer {
    unsigned char m_pad00[0x4];
    CGlobalVarTable m_VarTable; // 0x04
};

extern CExoServer* g_pExoServer;

struct CCamera {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual CVector SetPosition(CVector vPos);            // +0x20
    virtual CQuaternion SetOrientation(CQuaternion qOri); // +0x24
};

struct CCurrentArea {
    void Unload();
};

struct CCampaignVarStore {
    void Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CAreaSaveData {
    CResRef m_resRef;           // 0x00..0x0f
    CExoString m_sTag;          // 0x10..0x1b
    CExoLocString m_sAreaName;  // 0x1c..0x2f
    unsigned short m_nAreaState;// 0x30
    unsigned short m_pad32;     // 0x32
    unsigned int m_nAreaVisits; // 0x34
    unsigned int m_nHintsUsed;  // 0x38

    CAreaSaveData();
    ~CAreaSaveData();
};

struct CAreaSaveDataList {
    int m_nNum;
    void Add(CAreaSaveData* pEntry);
    inline void Clear() {
        if (m_nNum > 0) {
            m_nNum = 0;
        }
    }
};

struct CJournalBase {
    int m_aData[0x17]; // 0x5c bytes, no char[] so /GS places "" above it at -0x20
    ~CJournalBase();
};

struct CJournalLoader : public CJournalBase {
    CJournalLoader();
    void Load(CResGFF* pRes, CResStruct* pStruct);
};

struct CCampaign {
    unsigned char m_pad00[0x10c];
    CCampaignVarStore m_VarStore;  // 0x10c
    unsigned char m_pad10d[0xf];
    unsigned int m_oidCurrentArea; // 0x11c
    CCurrentArea* m_pCurrentArea;  // 0x120
    CCamera* m_pCamera;            // 0x124
    CResRef m_resStartArea;        // 0x128..0x137
    CResRef* m_pMiniGames;         // 0x138
    unsigned int m_nNumMiniGames;  // 0x13c
    unsigned int m_nHintNum;       // 0x140
    unsigned int m_nHintOverride;  // 0x144
    unsigned char m_pad148[0x10];
    unsigned __int64 m_nLoadTime;  // 0x158
    unsigned __int64 m_nTimePlayed;// 0x160
    unsigned int m_nMinCombatDiff; // 0x168
    unsigned char m_pad16c[0x34];
    unsigned int m_nChapter;       // 0x1a0
    unsigned char m_pad1a4[0x38];
    unsigned int m_nLastError;     // 0x1dc
    unsigned char m_pad1e0[0x40];
    CAreaSaveDataList m_AreaList;  // 0x220
    unsigned char m_pad224[0xf8];
    unsigned int m_nCountYPound;   // 0x31c
    int m_nLastRing;               // 0x320
    unsigned char m_pad324[0x2c];
    int m_nLoadMode;               // 0x350
    int m_bLoadFinished;           // 0x354

    int IsModeActive(int nArg1, int nArg2, int nArg3);
    void ClearLoadedArea();
    void ClearPendingArea();
    void ResetState();
    int LoadObjects(CResGFF* pRes, CExoString* psCharName);

    int LoadCampaignData(CResGFF* pRes, CExoString* psCharName);
};

int CCampaign::LoadCampaignData(CResGFF* pRes, CExoString* psCharName)
{
    m_bLoadFinished = 0;
    DebugLog("CCampaign::LoadCampaignData - STARTED\n");

    if (m_nLoadMode == 1) {
        DebugLog("--- Loading JadeMaster Character: %s\n", psCharName->CStr());
    } else if (m_nLoadMode == 2) {
        DebugLog("--- Loading JadeMaster Campaign.\n");
    }

    CResStruct topStruct;
    CResStruct miniGameStruct;
    CResStruct campaignStruct;
    CResList miniGameList;
    CResList convHistList;
    CResStruct convHistStruct;
    int bSuccess = 1;

    m_AreaList.Clear();

    if (IsModeActive(0, 7, 1)) {
        if (m_pCurrentArea) {
            m_pCurrentArea->Unload();
            ClearLoadedArea();
        } else {
            ClearPendingArea();
        }
        ResetState();
        m_oidCurrentArea = INVALID_OBJECT_ID;
    }

    if (!pRes->GetTopLevelStruct(&topStruct)) {
        DebugLog("CCampaign::LoadCampaignData - GetTopLevelStruct FAILED\n");
        delete pRes;
        return 0;
    }

    if (!pRes->GetStructFromStruct(&campaignStruct, &topStruct, "Campaign")) {
        DebugLog("CCampaign::LoadCampaignData - GetStructFromStruct FAILED\n");
        delete pRes;
        return 0;
    }

    unsigned int nExpectedVersion = g_pAppManager->m_nSaveVersion;
    if (pRes->ReadFieldDWORD(&campaignStruct, "Version", &bSuccess, 0) != nExpectedVersion) {
        DebugLog("CCampaign::LoadCampaignData - VERSION FAILED\n");
        m_nLastError = 0x4449;
        delete pRes;
        return 0;
    }

    if (m_nLoadMode != 1) {
        g_pAppManager->GetOptions()->RefreshDifficulty();
        m_nMinCombatDiff = pRes->ReadFieldDWORD(&campaignStruct, "MinCombatDiff", &bSuccess, g_pAppManager->GetOptions()->GetDifficulty());
        DebugLog("Loaded Difficulty: %u\n", m_nMinCombatDiff);

        if (m_nLoadMode == 0 && m_nMinCombatDiff != 3) {
            if (g_pAppManager->GetOptions()->GetDifficulty() < m_nMinCombatDiff) {
                DebugLog("Global Difficulty Lower Than Game: Global=%u, Game=%u\n",
                         g_pAppManager->GetOptions()->GetDifficulty(), m_nMinCombatDiff);
                m_nMinCombatDiff = g_pAppManager->GetOptions()->GetDifficulty();
            }
            g_pAppManager->m_bJadeMasterMode = 0;
        } else {
            g_pAppManager->GetOptions()->SetDifficulty(3);
            g_pAppManager->GetOptions()->SetCombatDifficulty(3);
            m_nMinCombatDiff = 3;
            g_pAppManager->m_bJadeMasterMode = 1;
        }

        m_resStartArea = pRes->ReadFieldCResRef(&campaignStruct, "ResRef", &bSuccess, "");
        CVector camPos;
        camPos = pRes->ReadFieldVECTOR(&campaignStruct, "CameraPos", &bSuccess, CVector(0.0f, 0.0f, 0.0f));
        CQuaternion camOrient;
        camOrient = pRes->ReadFieldORIENTATION(&campaignStruct, "CameraOrient", &bSuccess, CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));

        m_nHintNum = pRes->ReadFieldDWORD(&campaignStruct, "HintNum", &bSuccess, 0);
        m_nHintOverride = pRes->ReadFieldDWORD(&campaignStruct, "HintOverride", &bSuccess, 0xffffffff);

        unsigned int nCalendar;
        unsigned int nTimeOfDay;
        g_pAppManager->GetWorldTimer()->GetWorldTime(&nCalendar, &nTimeOfDay);
        nCalendar = pRes->ReadFieldDWORD(&campaignStruct, "WTCalendar", &bSuccess, nCalendar);
        nTimeOfDay = pRes->ReadFieldDWORD(&campaignStruct, "WTTimeOf", &bSuccess, nTimeOfDay);
        g_pAppManager->GetWorldTimer()->SetWorldTime(nCalendar, nTimeOfDay, 0);

        m_nTimePlayed = pRes->ReadFieldDWORD64(&campaignStruct, "TimePlayed", &bSuccess, 0);
        m_nChapter = pRes->ReadFieldDWORD(&campaignStruct, "Chapter", &bSuccess, 1);

        unsigned int nRandomSeed = pRes->ReadFieldDWORD(&campaignStruct, "RandomSeed", &bSuccess, 0);
        if (bSuccess) {
            g_pExoBase->m_nRandomSeed = nRandomSeed;
        }

        m_pCamera->SetPosition(camPos);
        m_pCamera->SetOrientation(camOrient);

        m_VarStore.Load(pRes, &campaignStruct);
        g_pExoServer->m_VarTable.Load(pRes);

        g_pAppManager->GetOptions()->SetMinimapMode(pRes->ReadFieldINT(&campaignStruct, "MinimapMode", &bSuccess, 0));

        CResList areaList;
        CResStruct areaStruct;
        if (!pRes->GetList(&areaList, &topStruct, "AreaList")) {
            DebugLog("CCampaign::LoadCampaignData - Area List FAILED\n");
            delete pRes;
            return 0;
        }

        unsigned int nNumAreas = pRes->GetListCount(&areaList);
        for (unsigned int i = 0; i < nNumAreas; i++) {
            if (!pRes->GetListElement(&areaStruct, &areaList, i)) {
                DebugLog("CCampaign::LoadCampaignData - GetListElement FAILED\n");
                delete pRes;
                return 0;
            }

            CAreaSaveData areaData;
            areaData.m_resRef = pRes->ReadFieldCResRef(&areaStruct, "ResRef", &bSuccess, "");
            areaData.m_sTag = pRes->ReadFieldCExoString(&areaStruct, "Tag", &bSuccess, "");
            areaData.m_nAreaState = pRes->ReadFieldWORD(&areaStruct, "AreaState", &bSuccess, 3);
            areaData.m_sAreaName = pRes->ReadFieldCExoLocString(&areaStruct, "AreaName", &bSuccess, CExoLocString());
            areaData.m_nAreaVisits = pRes->ReadFieldDWORD(&areaStruct, "AreaVisits", &bSuccess, 0);
            areaData.m_nHintsUsed = pRes->ReadFieldDWORD(&areaStruct, "HintsUsed", &bSuccess, 0);
            m_AreaList.Add(&areaData);
        }
    }

    if (!LoadObjects(pRes, psCharName)) {
        DebugLog("CCampaign::LoadCampaignData - Load objects FAILED\n");
        delete pRes;
        return 0;
    }

    if (m_nLoadMode != 1) {
        if (!pRes->GetList(&miniGameList, &topStruct, "MiniGameList")) {
            DebugLog("CCampaign::LoadCampaignData - Load MiniGame FAILED\n");
            delete pRes;
            return 0;
        }

        if (pRes->GetListCount(&miniGameList) != m_nNumMiniGames) {
            if (m_pMiniGames) {
                delete[] m_pMiniGames;
                m_pMiniGames = 0;
            }
            m_nNumMiniGames = pRes->GetListCount(&miniGameList);
            if (m_nNumMiniGames != 0) {
                m_pMiniGames = new CResRef[m_nNumMiniGames];
            }
        }

        for (unsigned int i = 0; i < m_nNumMiniGames; i++) {
            if (!pRes->GetListElement(&miniGameStruct, &miniGameList, i)) {
                DebugLog("CCampaign::LoadCampaignData - Save Game Data FAILED\n");
                delete pRes;
                return 0;
            }

            m_pMiniGames[i] = pRes->ReadFieldCResRef(&miniGameStruct, "ResRef", &bSuccess, "");
            if (!bSuccess) {
                DebugLog("CCampaign::LoadCampaignData - NWCAMPAIGN_OBJECTRESREF FAILED\n");
                delete pRes;
                return 0;
            }
        }

        CJournalLoader().Load(pRes, &campaignStruct);

        m_nLoadTime = g_pExoBase->m_pTimers->GetHighResolutionTimer();

        if (pRes->ReadFieldINT(&campaignStruct, "CombatState", &bSuccess, 0)) {
            g_pAppManager->m_bCombatState = 1;
        }

        if (pRes->GetList(&convHistList, &campaignStruct, "ConvHistList")) {
            CExoLocString sSpeaker;
            CExoLocString sText;
            CResRef resSoundBank;

            unsigned int nNumHist = pRes->GetListCount(&convHistList);
            for (unsigned int i = 0; i < nNumHist; i++) {
                if (pRes->GetListElement(&convHistStruct, &convHistList, i)) {
                    sSpeaker = pRes->ReadFieldCExoLocString(&convHistStruct, "Speaker", &bSuccess, CExoLocString());
                    sText = pRes->ReadFieldCExoLocString(&convHistStruct, "Text", &bSuccess, CExoLocString());
                    sText.m_bFlag10 = 0;
                    resSoundBank = pRes->ReadFieldCResRef(&convHistStruct, "SoundBank", &bSuccess, "");
                    g_pAppManager->GetConvHistory()->AddHistoryEntry(&sSpeaker, sText, &resSoundBank);
                }
            }
        }

        m_nCountYPound = pRes->ReadFieldBYTE(&campaignStruct, "CountYPound", &bSuccess, 1);
        m_nLastRing = pRes->ReadFieldINT(&campaignStruct, "LastRing", &bSuccess, 0);
    }

    m_bLoadFinished = 1;
    DebugLog("CCampaign::LoadCampaignData - FINISHED\n");
    delete pRes;
    return 1;
}
