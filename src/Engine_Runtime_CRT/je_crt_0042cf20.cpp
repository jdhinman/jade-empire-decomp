// Function: je_crt_0042cf20
// Address:  0x0042cf20 (810 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:56:58.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042cf20
/*
 * Notes:
 * CCampaign::LaunchMiniGame (0x0042cf20, 810 bytes, ccampaign.cpp) initializes and transitions the game engine from normal campaign play into the flyer shooting mini-game.
 * 
 * Parameters & Layout:
 * - this (CCampaign*): m_pMiniGame at +0x120 (CMiniGame*, size 0x2ac30), m_pRenderContext at +0x124 (CRenderContext*), m_nActiveMode at +0x168, m_pModeState at +0x238 (CModeState*, size 4).
 * - Parameters (8 stack args, ret 0x20): nGroupId, nArg2, nArg3, bCreateTempState, nMusicId, bHasBonusScore, pPowerupIds, bDirectMission.
 * - Globals: g_pExoBase (m_pDebug at +0x08, LCG seed m_nRandSeed at +0x24), g_pMiniGameScene (CAurScene*), g_pGameApp (m_pStateManager at +0xb8 with m_nCurrentState at +0xb0, m_pAudioController at +0xc4, m_bMiniGameMode at +0xed50).
 * 
 * Algorithm & Side Effects:
 * 1. If bDirectMission is non-zero, uses nGroupId directly as nMissionId and sets nGroupId to -1.
 * 2. Otherwise allocates a C2DA("mggroups", 0) (0x84 bytes, passing CResRef by value) and calls Load2DArray(). If loaded, scans all rows via m_RowList.GetCount() (vtable +0x08 at +0x1c) and GetIntEntry(i, 0, &nRowGroup), collecting matching row indices into a local CExoArrayList<int32_t>. If at least one mission matches, selects one uniformly using g_pExoBase->Rand() % aMissions.m_nCount with bounds-checked operator[] (exobase.h:0x72b); otherwise logs an error (ccampaign.cpp:0xeb4) and falls back to nMissionId = 0. If mggroups.2da fails to load, logs ccampaign.cpp:0xeba and defaults to 0. Deletes p2DA on both paths.
 * 3. Mutes audio if g_pGameApp->m_pAudioController is non-null, destroys any existing g_pMiniGameScene, creates a fresh "scene" via CreateAurScene("scene"), and prints the launch parameters via LogMiniGamePrintf.
 * 4. Allocates m_pMiniGame = new CMiniGame(), binds g_pMiniGameScene to m_pRenderContext (vtable +0x1c with mode 3), clears the render controller (vtable +0x8c with (0, 1)), assigns m_pMiniGame->m_pRenderContext, calls PrepareForMiniGame(), and launches m_pMiniGame->Go(nMissionId, nGroupId, nArg2, nArg3, bCreateTempState, nMusicId, bHasBonusScore, pPowerupIds).
 * 5. Allocates m_pModeState = new CModeState(3). If g_pGameApp->m_pStateManager->m_nCurrentState == 3, invokes EnterState(3) and ActivateState(3), sets m_nActiveMode = 3, and sets g_pGameApp->m_bMiniGameMode = 1.
 * 
 * Codegen & Edge Cases:
 * - Four C++ EH unwind states cover new C2DA (0), local CExoArrayList<int32_t> (1), new CMiniGame (2), and new CModeState (3).
 * - Defining CExoArrayList<T>::Add and Allocate bodies in-TU enables MSVC 7.1 mod/ref analysis to prove &i is read-only and &aMissions does not escape to globals, keeping i in ebx with write-through to [esp+0x4c] and CSE-ing aMissions.m_nCount in ebx across Rand() and operator[].
 * - Caching m_pRenderContext in a local pointer keeps it in esi across SetScene/SetController/assignment, and using CCampaign::GetMiniGame() aligns the scratch register round-robin phase for CMiniGame::Go and state-manager updates.
 */

struct CExoDebug {
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
    unsigned char m_pad0C[0x18];
    uint32_t m_nRandSeed; // +0x24

    int32_t Rand() {
        uint32_t nSeed = m_nRandSeed * 0x15a4e35 + 1;
        m_nRandSeed = nSeed;
        return (int32_t)((nSeed >> 16) & 0x7fff);
    }
};

extern CExoBase* g_pExoBase;

struct CResRef {
    char m_szName[16];
    CResRef(const char* szName);
};

class C2DARowList {
public:
    virtual void V00();
    virtual void V01();
    virtual int32_t GetCount(); // +0x08
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DARowList m_RowList; // +0x1c
    unsigned char m_pad20[0x64];

    C2DA(CResRef resRef, int32_t bKeepLoaded);
    virtual ~C2DA();
    int32_t Load2DArray();
    int32_t GetIntEntry(int32_t nRow, int32_t nColumn, int32_t* pValue);
};

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pData;           // +0x08

    CExoArrayList() : m_nCount(0), m_nAllocated(0), m_pData(0) {}
    ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    __declspec(noinline) void Allocate(int32_t nSize) {
        T* pNew = new T[nSize];
        for (int32_t k = 0; k < m_nCount; k++) pNew[k] = m_pData[k];
        if (m_pData) delete[] m_pData;
        m_pData = pNew;
        m_nAllocated = nSize;
    }

    __declspec(noinline) void Add(const T& item) {
        if (m_nCount > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pData[m_nCount] = item;
        m_nCount++;
    }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CAurScene {
public:
    virtual ~CAurScene();
};

extern CAurScene* g_pMiniGameScene;
extern "C" CAurScene* __cdecl CreateAurScene(const char* szName);
extern "C" void __cdecl LogMiniGamePrintf(const char* szFormat, ...);

class CRenderContext {
public:
    virtual void V00();
    virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06();
    virtual void SetScene(CAurScene* pScene, int32_t nMode); // +0x1c
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34();
    virtual void SetController(void* pController, int32_t bFlag); // +0x8c
};

class CMiniGame {
public:
    unsigned char m_pad00[0x3fc];
    CRenderContext* m_pRenderContext; // +0x3fc
    unsigned char m_pad400[0x2a830];

    CMiniGame();
    void Go(int32_t nMissionId, int32_t nGroupId, int32_t nArg2, int32_t nArg3,
            int32_t bCreateTempState, int32_t nMusicId, int32_t bHasBonusScore, int32_t* pPowerupIds);
};

struct CModeState {
    int32_t m_nMode;
    CModeState(int32_t nMode);
};

struct CGameStateManager {
    unsigned char m_pad00[0xb0];
    int32_t m_nCurrentState; // +0xb0

    void EnterState(int32_t nState);
    void ActivateState(int32_t nState);
};

struct CAudioController {
    void SetMuted(int32_t bMuted);
};

struct CGameApp {
    unsigned char m_pad00[0xb8];
    CGameStateManager* m_pStateManager; // +0xb8
    unsigned char m_padBC[0x08];
    CAudioController* m_pAudioController; // +0xc4
    unsigned char m_padC8[0xec88];
    int32_t m_bMiniGameMode; // +0xed50
};

extern CGameApp* g_pGameApp;

class CCampaign {
public:
    unsigned char m_pad00[0x120];
    CMiniGame* m_pMiniGame;           // +0x120
    CMiniGame* GetMiniGame() { return m_pMiniGame; }
    CRenderContext* m_pRenderContext; // +0x124
    unsigned char m_pad128[0x40];
    int32_t m_nActiveMode;            // +0x168
    unsigned char m_pad16C[0xcc];
    CModeState* m_pModeState;         // +0x238

    void PrepareForMiniGame();
    void LaunchMiniGame(int32_t nGroupId, int32_t nArg2, int32_t nArg3, int32_t bCreateTempState,
                        int32_t nMusicId, int32_t bHasBonusScore, int32_t* pPowerupIds, int32_t bDirectMission);
};

void CCampaign::LaunchMiniGame(int32_t nGroupId, int32_t nArg2, int32_t nArg3, int32_t bCreateTempState,
                               int32_t nMusicId, int32_t bHasBonusScore, int32_t* pPowerupIds, int32_t bDirectMission) {
    int32_t nMissionId;
    if (bDirectMission) {
        nMissionId = nGroupId;
        nGroupId = -1;
    } else {
        C2DA* p2DA = new C2DA("mggroups", 0);
        if (p2DA && p2DA->Load2DArray()) {
            CExoArrayList<int32_t> aMissions;
            for (int32_t i = 0; i < p2DA->m_RowList.GetCount(); i++) {
                int32_t nRowGroup;
                p2DA->GetIntEntry(i, 0, &nRowGroup);
                if (nRowGroup == nGroupId) {
                    aMissions.Add(i);
                }
            }
            if (aMissions.m_nCount > 0) {
                nMissionId = aMissions[g_pExoBase->Rand() % aMissions.m_nCount];
            } else {
                nMissionId = 0;
                g_pExoBase->m_pDebug->LogError(0xeb4, ".\\ccampaign.cpp",
                    "CCampaign::LaunchMiniGame(): No missions in selected mission group.");
            }
        } else {
            nMissionId = 0;
            g_pExoBase->m_pDebug->LogError(0xeba, ".\\ccampaign.cpp",
                "CCampaign::LaunchMiniGame(): Couldn't load mggroups.2da");
        }
        delete p2DA;
    }

    if (g_pGameApp->m_pAudioController) {
        g_pGameApp->m_pAudioController->SetMuted(1);
    }

    if (g_pMiniGameScene) {
        delete g_pMiniGameScene;
    }

    g_pMiniGameScene = CreateAurScene("scene");
    LogMiniGamePrintf("CMiniGame::LaunchMiniGame: %i %i %i %i\n", nMissionId, nGroupId, nArg2, nArg3);

    m_pMiniGame = new CMiniGame();
    CRenderContext* pRenderContext = m_pRenderContext;
    pRenderContext->SetScene(g_pMiniGameScene, 3);
    pRenderContext->SetController(0, 1);
    GetMiniGame()->m_pRenderContext = pRenderContext;
    PrepareForMiniGame();
    m_pMiniGame->Go(nMissionId, nGroupId, nArg2, nArg3, bCreateTempState, nMusicId, bHasBonusScore, pPowerupIds);

    m_pModeState = new CModeState(3);
    if (g_pGameApp->m_pStateManager->m_nCurrentState == 3) {
        g_pGameApp->m_pStateManager->EnterState(3);
        g_pGameApp->m_pStateManager->ActivateState(3);
        m_nActiveMode = 3;
        g_pGameApp->m_bMiniGameMode = 1;
    }
}
