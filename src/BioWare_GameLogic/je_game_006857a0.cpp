// Function: je_game_006857a0
// Address:  0x006857a0 (762 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:07:57.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006857a0
/*
 * Notes:
 * CMiniGame::Go (0x006857a0, 762 bytes, .\cminigame.cpp) initializes and launches Jade Empire's shoot-'em-up flying minigame, tearing down main-game UI, loading stage data, configuring entities and powerups, opening the minigame HUD, and triggering screen fade-in.
 * 
 * Parameters and key structures:
 * - this (ECX): CMiniGame containing m_pRenderContext (+0x3fc), m_nEntityCount (+0x440), CMiniGameEntity* m_pEntities (+0x444, stride 0x298), m_bUseTempState (+0x20e44), bool m_bHasBonusScore (+0x2aae0), CGuiPanel* m_pHudPanel (+0x2ac14), and m_nLevelId (+0x2ac28).
 * - Stack arguments (0x20 bytes, ret 0x20): nArg0/nArg1 (passed to LoadData), nArg2/nArg3 (unused), bool bCreateTempState (+0x14), nMusicId (+0x18), bool bHasBonusScore (+0x1c), and int32_t* pPowerupIds (+0x20).
 * - g_pGameApp (0x76c924): accesses m_pGui (+0xb4), m_pJournal (+0xb8), m_AudioSystem (+0xdc), and m_StateHolder (+0xe658, managing a 0x16c-byte state struct).
 * 
 * Algorithm and side effects:
 * 1. Calls SetRenderFlag(0), sets g_bMiniGameRunning = 1 (0x79e294), and stores m_bUseTempState. When bCreateTempState is true, recreates the 0x16c-byte temp state on g_pGameApp+0xe658 and starts music via m_AudioSystem.PlayTrack(nMusicId, 1).
 * 2. Closes GUI panel 0x3e, allocates a 0x38-byte CMiniGameCameraController under an SEH-guarded new expression, attaches it to m_pRenderContext (vtable +0x8c), updates loading panel 0x41, calls SetScreenMode(0, 1), and calls LoadData(nArg0, nArg1). On failure, logs an error at .\cminigame.cpp line 0x192 and returns.
 * 3. Applies pPowerupIds to all m_nEntityCount entities, closes panel 0x41, signals OnMiniGameReady, scans up to 3 powerup slots for != -1, opens HUD panel 0x5a, sets powerups and clamped high score (>= 0) when m_bHasBonusScore is set, initiates black fade-out and 2.0f fade-in via StartScreenFade, and sets g_bMiniGameInitialized = 1 (0x79e140).
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7). Wrapping the state delete/new inside a subobject at +0xe658 emits add edi, 0xe658; using while (!bHasPowerup && j < 3), if-else for SetHighScore, and caching CJournalManager* before loading m_nLevelId matches all 203/203 instructions exactly.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CExoDebug {
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;
extern int32_t g_bMiniGameRunning;
extern int32_t g_bMiniGameInitialized;

extern "C" void __cdecl SetRenderFlag(int32_t nFlag);
extern "C" void __cdecl SetScreenMode(int32_t nParam1, int32_t nParam2);

struct CMiniGameTempState {
    unsigned char m_data[0x16c];
};

struct CMiniGameStateHolder {
    CMiniGameTempState* m_pState;
    void Reset() {
        delete m_pState;
        m_pState = new CMiniGameTempState;
    }
};

struct CAudioSystem {
    void PlayTrack(int32_t nTrackId, int32_t bLoop);
};

struct CGuiPanel {
    void Update();
    void SetPowerups(int32_t* pPowerupIds);
    void SetHighScore(int32_t nScore);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nPanelId);
    void ClosePanel(int32_t nPanelId);
    void OnMiniGameReady();
    void OpenPanel(int32_t nPanelId, int32_t nFlag);
    void StartScreenFade(int32_t bFadeIn, float fDuration, float fDelay, Vector3 vColor);
};

struct CJournalManager {
    int32_t GetHighScore(int32_t nLevelId);
};

struct CGameApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGui;           // +0xb4
    CJournalManager* m_pJournal;   // +0xb8
    unsigned char m_padBC[0x20];
    CAudioSystem m_AudioSystem;    // +0xdc (1 byte)
    unsigned char m_padDD[0xe57b];
    CMiniGameStateHolder m_StateHolder; // +0xe658
};

extern CGameApp* g_pGameApp;

class CMiniGameCameraController {
public:
    unsigned char m_data[0x38];
    CMiniGameCameraController(void* pDevice);
};

class CRenderContext {
public:
    virtual void V00();
    virtual void* GetDevice(); // +0x04
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34();
    virtual void SetController(CMiniGameCameraController* pCtrl, int32_t bFlag); // +0x8c (35)
};

struct CMiniGameEntity {
    unsigned char m_data[0x298];
    void ApplyPowerups(int32_t* pPowerupIds);
};

class CMiniGame {
public:
    unsigned char m_pad00[0x3fc];
    CRenderContext* m_pRenderContext; // +0x3fc
    unsigned char m_pad400[0x40];
    int32_t m_nEntityCount;           // +0x440
    CMiniGameEntity* m_pEntities;     // +0x444
    unsigned char m_pad448[0x209fc];
    int32_t m_bUseTempState;          // +0x20e44
    unsigned char m_pad20E48[0x9c98];
    bool m_bHasBonusScore;            // +0x2aae0
    unsigned char m_pad2AAE1[0x133];
    CGuiPanel* m_pHudPanel;           // +0x2ac14
    unsigned char m_pad2AC18[0x10];
    int32_t m_nLevelId;               // +0x2ac28

    int32_t LoadData(int32_t nArg0, int32_t nArg1);
    void Go(int32_t nArg0, int32_t nArg1, int32_t nArg2, int32_t nArg3,
            bool bCreateTempState, int32_t nMusicId, bool bHasBonusScore, int32_t* pPowerupIds);
};

void CMiniGame::Go(int32_t nArg0, int32_t nArg1, int32_t nArg2, int32_t nArg3,
                   bool bCreateTempState, int32_t nMusicId, bool bHasBonusScore, int32_t* pPowerupIds) {
    SetRenderFlag(0);
    g_bMiniGameRunning = 1;
    m_bUseTempState = bCreateTempState;

    if (bCreateTempState) {
        g_pGameApp->m_StateHolder.Reset();
        g_pGameApp->m_AudioSystem.PlayTrack(nMusicId, 1);
    }

    g_pGameApp->m_pGui->ClosePanel(0x3e);
    m_pRenderContext->SetController(new CMiniGameCameraController(m_pRenderContext->GetDevice()), 1);
    g_pGameApp->m_pGui->GetPanel(0x41)->Update();
    SetScreenMode(0, 1);

    if (!LoadData(nArg0, nArg1)) {
        g_pExoBase->m_pDebug->LogError(0x192, ".\\cminigame.cpp", "CMiniGame::Go(): Could not load minigame data.");
        return;
    }

    for (int32_t i = 0; i < m_nEntityCount; i++) {
        m_pEntities[i].ApplyPowerups(pPowerupIds);
    }

    g_pGameApp->m_pGui->GetPanel(0x41)->Update();
    g_pGameApp->m_pGui->ClosePanel(0x41);
    g_pGameApp->m_pGui->OnMiniGameReady();

    m_bHasBonusScore = bHasBonusScore;

    int32_t j = 0;
    int32_t bHasPowerup = 0;
    while (!bHasPowerup && j < 3) {
        bHasPowerup = (pPowerupIds[j] != -1);
        j++;
    }

    g_pGameApp->m_pGui->OpenPanel(0x5a, 0);
    m_pHudPanel = g_pGameApp->m_pGui->GetPanel(0x5a);
    if (m_pHudPanel) {
        m_pHudPanel->SetPowerups(pPowerupIds);
        if (m_bHasBonusScore) {
            CJournalManager* pJournal = g_pGameApp->m_pJournal;
            int32_t nHighScore = pJournal->GetHighScore(m_nLevelId);
            if (nHighScore > -1) {
                m_pHudPanel->SetHighScore(nHighScore);
            } else {
                m_pHudPanel->SetHighScore(0);
            }
        }
    }

    g_pGameApp->m_pGui->StartScreenFade(0, 0.0f, 0.0f, Vector3(0.0f, 0.0f, 0.0f));
    g_pGameApp->m_pGui->StartScreenFade(1, 2.0f, 2.0f, Vector3(0.0f, 0.0f, 0.0f));
    g_bMiniGameInitialized = 1;
}
