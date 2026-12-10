// Function: je_game_00692ad0
// Address:  0x00692ad0 (2739 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:48:28.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00692ad0
/*
 * Notes:
 * CMiniGameEventList::Update(float fDeltaTime) drives the time-indexed scripted event sequencer for Jade Empire's Dragonfly aerial shooter mini-game (BioWare_GameLogic.cpp).
 * 
 * Structure & Key Offsets:
 * - CMiniGameEventList holds m_fElapsedTime (+0x00), m_nCurrentEvent (+0x04), m_nEventCount (+0x08), and an inline array m_aEvents (+0x0c, stride 0x64 = 100 bytes per CMiniGameEvent).
 * - Each CMiniGameEvent contains m_bTriggered (+0x00), m_fTriggerTime (+0x04), m_nTag (+0x08), m_szCommand[6] (+0x0c), m_szSubType[18] (+0x12), m_szWaypoint[40] (+0x24), and six float parameters m_fParam0..m_fParam5 (+0x4c..+0x60).
 * - Global CMiniGame (g_pMiniGame) exposes m_bEndOfLevel (+0x328), m_fScrollSpeed (+0x438), m_fCameraHeight (+0x43c), m_EntityMgr (+0x448), and m_fField20e50 (+0x20e50).
 * 
 * Algorithm & Commands:
 * Advances m_fElapsedTime by fDeltaTime; when the current event's trigger time is reached and m_bTriggered is zero, marks it triggered and dispatches case-insensitively via _stricmp:
 * - "sss" / "sch" / "sfph": updates scroll speed, camera height, or flight plane height from m_fParam0.
 * - "eol": flags end-of-level and invokes EndLevel(0).
 * - "ebm": toggles boss mode via EnableBossMode / DisableBossMode based on m_fParam0 != 0.0f.
 * - "popup": shows either panel 0x42 ("NONBLOCKING", sizing panel and inner rect from m_Border inset + 5 and m_Text height) or panel 7 ("BLOCKING"), fetches TLK sound ID via GetTlkTable()->GetSimpleString, plays voice-over, and for StrRef 0x1d28a plays "mg_success", triggers success (2.0f, 1), and ends the level.
 * - "se": spawns enemy archetypes ("Kamikaze", "WayPoint", "Turret", "ENDBOSS", "SPIRITBOSS", "MINE") through m_EntityMgr using GetSpawnPoint / GetPathPoint or inline CVector coordinates.
 * - "spu": spawns a power-up along a path point with type mapped by GetPowerUpType(m_nTag).
 * Finally increments m_nCurrentEvent.
 * 
 * Compiler Codegen Notes:
 * Uses unsigned int StrRef in CTlkTable::GetSimpleString to match the scratch-register phase after GetSimpleStringImpl, implicit const char* conversion in PlaySoundByName("mg_success", -1), CVector(x,y,z) and CGuiRect(x,y,w,h) inline constructors, and inline GetEntityMgr() for edi live-range preservation across GetPowerUpType.
 */

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    CExoString(int nVal);
    ~CExoString();
    CExoString& operator=(const char* szText);
};

struct CTlkString {
    CExoString m_sText;
    unsigned int m_nStrRef;
    int m_bUseStrRef;

    CTlkString() : m_sText(), m_nStrRef(0xffffffff), m_bUseStrRef(1) {}
};

struct CTlkSimpleEntry {
    CExoString m_sText;
    int m_nSoundId;
};

struct CTlkTable {
    unsigned char m_pad00[0xc];
    unsigned char m_bFlag0c;

    void GetSimpleStringImpl(unsigned int nStrRef, CTlkSimpleEntry* pOut, int bArg1, int bArg2);
    inline void GetSimpleString(unsigned int nStrRef, CTlkSimpleEntry* pOut, int bArg1, int bArg2) {
        m_bFlag0c = 0;
        GetSimpleStringImpl(nStrRef, pOut, bArg1, bArg2);
    }
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;
    CGuiRect() {}
    CGuiRect(int _x, int _y, int _w, int _h) : x(_x), y(_y), w(_w), h(_h) {}
};

struct CGuiInnerControl {
    virtual void V00();
    virtual void SetRect(CGuiRect* pRect);
};

struct CGuiBorder {
    int m_nDummy;
    int GetInset();
};

struct CGuiTextLayout {
    int m_nDummy;
    int GetHeight(int nMaxWidth);
};

struct CGuiPopupPanel {
    CGuiRect m_Rect;                 // 0x04..0x13
    unsigned char m_pad14[0x60];
    float m_fDuration;               // 0x74
    unsigned char m_pad78[0x5c];
    CGuiInnerControl m_Inner;        // 0xd4
    unsigned char m_padD8[0xec];
    CGuiBorder m_Border;             // 0x1c4
    unsigned char m_pad1c8[0x68];
    CGuiTextLayout m_Text;           // 0x230

    virtual void V00();
    virtual void SetRect(CGuiRect* pRect);

    void SetMessage(CTlkString* pMsg);
    void SetParam(float fParam);
    void SetBlockingFlag(int bBlocking);
    void SetStrRef(int nStrRef);
    void RefreshLayout();
    inline void SetDuration(float fDuration) { m_fDuration = fDuration; }
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int bArg);
    CGuiPopupPanel* GetPanel(int nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager; // 0xb4
    unsigned char m_padB8[0x4];
    CTlkTable* m_pTlkTable;     // 0xbc

    inline CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CAppManager* g_pAppManager;

struct CSoundManager {
    void PlaySoundByName(const CExoString& sName, int nChannel);
};

extern CSoundManager* g_pSoundManager;

struct CVector {
    float x;
    float y;
    float z;
    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CMiniGameEntityMgr {
    void TriggerSuccess(float fDelay, int bArg);
    void SpawnKamikaze(int nId, CVector* pPos, float fParam3, float fParam2, float fSpeed, float fAccel, int nTag);
    void SpawnWayPoint(int nId, int nParam1, char* szWaypoint, int nParam2, float fParam5, float fScale, int nTag);
    void SpawnEndBoss(int nId, CVector* pPos1, CVector* pPos2, float fParam3, int nTag);
    void SpawnSpiritBoss(int nId, CVector* pPos1, CVector* pPos2, float fParam3, int nTag);
    void SpawnTurret(int nId, CVector* pPos, float fScale, float fParam4);
    void SpawnPowerUp(int nType, CVector* pPos, int nTag);
    void SpawnMine(int nId, CVector* pPos, int nArg1, int nArg2);
};

struct CMiniGame {
    unsigned char m_pad00[0x328];
    unsigned char m_bEndOfLevel;     // 0x328
    unsigned char m_pad329[0x10f];
    float m_fScrollSpeed;            // 0x438
    float m_fCameraHeight;           // 0x43c
    unsigned char m_pad440[0x8];
    CMiniGameEntityMgr m_EntityMgr;  // 0x448
    unsigned char m_pad449[0x20a07];
    float m_fField20e50;             // 0x20e50

    void PlayVoiceOver(const CExoString& sVoice);
    void EndLevel(int bArg);
    void EnableBossMode();
    void DisableBossMode();
    inline CMiniGameEntityMgr* GetEntityMgr() { return &m_EntityMgr; }
};

extern CMiniGame* g_pMiniGame;

extern void __cdecl GetSpawnPoint(CVector* pOut, int nSlot, int bArg);
extern int __cdecl GetPowerUpType(int nTag);

struct CMiniGameEvent {
    unsigned char m_bTriggered;  // +0x00 (in parent: +0x0c)
    unsigned char m_pad01[0x3];
    float m_fTriggerTime;        // +0x04 (+0x10)
    int m_nTag;                  // +0x08 (+0x14)
    char m_szCommand[6];         // +0x0c (+0x18)
    char m_szSubType[18];        // +0x12 (+0x1e)
    char m_szWaypoint[40];       // +0x24 (+0x30)
    float m_fParam0;             // +0x4c (+0x58)
    float m_fParam1;             // +0x50 (+0x5c)
    float m_fParam2;             // +0x54 (+0x60)
    float m_fParam3;             // +0x58 (+0x64)
    float m_fParam4;             // +0x5c (+0x68)
    float m_fParam5;             // +0x60 (+0x6c)
};

struct CMiniGameEventList {
    float m_fElapsedTime;        // 0x00
    int m_nCurrentEvent;         // 0x04
    int m_nEventCount;           // 0x08
    CMiniGameEvent m_aEvents[1]; // 0x0c (stride 0x64 = 100 bytes)

    void GetPathPoint(CVector* pOut, float fParam, int bArg);
    void Update(float fDeltaTime);
};

void CMiniGameEventList::Update(float fDeltaTime)
{
    m_fElapsedTime += fDeltaTime;
    if (m_fElapsedTime >= m_aEvents[m_nCurrentEvent].m_fTriggerTime && m_aEvents[m_nCurrentEvent].m_bTriggered == 0) {
        m_aEvents[m_nCurrentEvent].m_bTriggered = 1;

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "sss") == 0) {
            g_pMiniGame->m_fScrollSpeed = m_aEvents[m_nCurrentEvent].m_fParam0;
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "sch") == 0) {
            g_pMiniGame->m_fCameraHeight = m_aEvents[m_nCurrentEvent].m_fParam0;
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "sfph") == 0) {
            g_pMiniGame->m_fField20e50 = m_aEvents[m_nCurrentEvent].m_fParam0;
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "eol") == 0) {
            g_pMiniGame->m_bEndOfLevel = 1;
            g_pMiniGame->EndLevel(0);
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "ebm") == 0) {
            if (m_aEvents[m_nCurrentEvent].m_fParam0 != 0.0f) {
                g_pMiniGame->EnableBossMode();
            } else {
                g_pMiniGame->DisableBossMode();
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "popup") == 0) {
            if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "NONBLOCKING") == 0) {
                g_pAppManager->m_pGuiManager->ShowPanel(0x42, 0);
                CGuiPopupPanel* pPanel = g_pAppManager->m_pGuiManager->GetPanel(0x42);
                CGuiRect r = pPanel->m_Rect;
                CTlkString sTlk;
                sTlk.m_nStrRef = (int)m_aEvents[m_nCurrentEvent].m_fParam0;
                sTlk.m_sText = "";
                pPanel->SetMessage(&sTlk);
                pPanel->SetDuration(m_aEvents[m_nCurrentEvent].m_fParam1);
                pPanel->SetParam(m_aEvents[m_nCurrentEvent].m_fParam2);
                int nPad = pPanel->m_Border.GetInset() + 5;
                r.h = pPanel->m_Text.GetHeight(-1) + 2 * nPad;
                pPanel->SetRect(&r);
                CGuiRect rInner(nPad, nPad, r.w - nPad, r.h - nPad);
                pPanel->m_Inner.SetRect(&rInner);

                CTlkSimpleEntry entry;
                g_pAppManager->GetTlkTable()->GetSimpleString((unsigned int)(int)m_aEvents[m_nCurrentEvent].m_fParam0, &entry, 0, 0);
                g_pMiniGame->PlayVoiceOver(CExoString(entry.m_nSoundId));
                if ((int)m_aEvents[m_nCurrentEvent].m_fParam0 == 0x1d28a) {
                    g_pSoundManager->PlaySoundByName("mg_success", -1);
                    g_pMiniGame->m_EntityMgr.TriggerSuccess(2.0f, 1);
                    g_pMiniGame->EndLevel(0);
                }
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "BLOCKING") == 0) {
                g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
                CGuiPopupPanel* pPanel = g_pAppManager->m_pGuiManager->GetPanel(7);
                pPanel->SetBlockingFlag(1);
                pPanel->SetParam(m_aEvents[m_nCurrentEvent].m_fParam2);
                pPanel->SetStrRef((int)m_aEvents[m_nCurrentEvent].m_fParam0);
                pPanel->RefreshLayout();

                CTlkSimpleEntry entry;
                g_pAppManager->GetTlkTable()->GetSimpleString((unsigned int)(int)m_aEvents[m_nCurrentEvent].m_fParam0, &entry, 0, 0);
                g_pMiniGame->PlayVoiceOver(CExoString(entry.m_nSoundId));
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "se") == 0) {
            if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "Kamikaze") == 0) {
                CVector vPos;
                GetSpawnPoint(&vPos, (int)m_aEvents[m_nCurrentEvent].m_fParam1, 0);
                g_pMiniGame->m_EntityMgr.SpawnKamikaze(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    &vPos,
                    m_aEvents[m_nCurrentEvent].m_fParam3,
                    m_aEvents[m_nCurrentEvent].m_fParam2,
                    2.0f,
                    10.0f,
                    m_aEvents[m_nCurrentEvent].m_nTag);
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "WayPoint") == 0) {
                g_pMiniGame->m_EntityMgr.SpawnWayPoint(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    (int)m_aEvents[m_nCurrentEvent].m_fParam1,
                    m_aEvents[m_nCurrentEvent].m_szWaypoint,
                    (int)m_aEvents[m_nCurrentEvent].m_fParam2,
                    m_aEvents[m_nCurrentEvent].m_fParam5,
                    1.0f,
                    m_aEvents[m_nCurrentEvent].m_nTag);
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "Turret") == 0) {
                CVector vPos(
                    m_aEvents[m_nCurrentEvent].m_fParam1,
                    m_aEvents[m_nCurrentEvent].m_fParam2,
                    m_aEvents[m_nCurrentEvent].m_fParam3);
                g_pMiniGame->m_EntityMgr.SpawnTurret(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    &vPos,
                    1.0f,
                    m_aEvents[m_nCurrentEvent].m_fParam4);
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "ENDBOSS") == 0) {
                CVector vPos1;
                CVector vPos2;
                GetSpawnPoint(&vPos1, (int)m_aEvents[m_nCurrentEvent].m_fParam1, 0);
                GetSpawnPoint(&vPos2, (int)m_aEvents[m_nCurrentEvent].m_fParam2, 0);
                g_pMiniGame->m_EntityMgr.SpawnEndBoss(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    &vPos1,
                    &vPos2,
                    m_aEvents[m_nCurrentEvent].m_fParam3,
                    m_aEvents[m_nCurrentEvent].m_nTag);
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "SPIRITBOSS") == 0) {
                CVector vPos1;
                CVector vPos2;
                GetSpawnPoint(&vPos1, (int)m_aEvents[m_nCurrentEvent].m_fParam1, 0);
                GetSpawnPoint(&vPos2, (int)m_aEvents[m_nCurrentEvent].m_fParam2, 0);
                g_pMiniGame->m_EntityMgr.SpawnSpiritBoss(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    &vPos1,
                    &vPos2,
                    m_aEvents[m_nCurrentEvent].m_fParam3,
                    m_aEvents[m_nCurrentEvent].m_nTag);
            } else if (_stricmp(m_aEvents[m_nCurrentEvent].m_szSubType, "MINE") == 0) {
                CVector vPos;
                GetPathPoint(&vPos, m_aEvents[m_nCurrentEvent].m_fParam1, 0);
                g_pMiniGame->m_EntityMgr.SpawnMine(
                    (int)m_aEvents[m_nCurrentEvent].m_fParam0,
                    &vPos,
                    0,
                    1);
            }
        }

        if (_stricmp(m_aEvents[m_nCurrentEvent].m_szCommand, "spu") == 0) {
            CVector vPos;
            GetPathPoint(&vPos, m_aEvents[m_nCurrentEvent].m_fParam1, 0);
            g_pMiniGame->GetEntityMgr()->SpawnPowerUp(
                GetPowerUpType(m_aEvents[m_nCurrentEvent].m_nTag),
                &vPos,
                m_aEvents[m_nCurrentEvent].m_nTag);
        }

        m_nCurrentEvent++;
    }
}
