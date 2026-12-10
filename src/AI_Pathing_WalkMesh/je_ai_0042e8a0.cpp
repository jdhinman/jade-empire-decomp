// Function: je_ai_0042e8a0
// Address:  0x0042e8a0 (3263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:52:34.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042e8a0
/*
 * Notes:
 * CCampaign::SetActiveArea (0x0042e8a0, 3,263 bytes) orchestrates a full area transition for the active Jade Empire campaign, unloading the previous area, updating the loading screen overlay, mounting area-specific animation bip directories and RIM archives, streaming staged resource buckets, loading the scene geometry, and triggering screen fade transitions.
 * 
 * Parameters & Key Offsets:
 * - this (CCampaign*): m_nActiveAreaId (+0x11c), m_pMinigame (+0x120), m_pPlayerObj (+0x124), m_nTransitionState (+0x1a4), m_sPendingArea (+0x1a8), m_sPendingWaypoint (+0x1b4), m_nLoadImageId (+0x2f4), m_nLoadTipId (+0x2f8).
 * - nAreaId (arg1): Area table index packed into a CObjectId via CObjectId::Build(nAreaId, 7, nAreaId, 0, 1, 1).
 * - nArg2 (arg2): Transition/load mode flag forwarded to CAreaObject::LoadArea and CAreaObject::PostLoadArea.
 * - nLoadHintStrRef (arg3): Talk-table string reference for the loading screen hint text.
 * - CGuiLoadScreen overlay 0x41: m_nVisitCount (+0x10b8), m_sAreaName (+0x10bc).
 * 
 * Algorithm & Side Effects:
 * 1. Unloads the current area, stops and cleans up any active minigame host, and snaps the audio listener position to the player object if present.
 * 2. Ensures loading screen overlay 0x41 exists, configures its progress bar (max 30, step 3), load image, hint string, optional area tip (m_nLoadTipId >= 0), and pumps rendering.
 * 3. Builds the area object ID, stores it in m_nActiveAreaId, looks up the game object, and mounts standard player/companion bip directories ("HD0:Data\\players", "alien", "j00h_abbot0" through "j00h_zu0") plus the area-specific "HD0:Data\\Bips\\<resref>" directory via CExoResMan::MountResourceDir.
 * 4. Lazily creates the global scene ("scene"), resolves CAreaObject via AsArea(), records area visit count into the load screen, builds and mounts primary and "-a" area RIM archives with root-data fallback, and executes nine LoadStageResources passes (2, 4, 12, 13, 9, 11, 8, 14, 15) interleaved with Sleep(0) yields.
 * 5. Increments the saved visit count, runs LoadArea and PostLoadArea, opens overlay 0x1e to display the area title banner, closes overlay 0x41, triggers fade-out/fade-in (FadeScreen), activates the area, and clears pending transition strings and state (-1).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) uses 35 SEH unwind states (0x0..0x22) across two scoped CExoString locals sharing stack slot [esp+0x18]. Using inline getters CClientApp::GetGuiMgr() and CGuiManager::GetOverlay(int) reproduces exact scratch-register phase and SEH state 0x22 protection for the by-value CExoString argument passed to SetAreaTitle.
 */

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int dwMilliseconds);

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* pStr);
    CExoString operator+(const CExoString& rhs) const;
    const char* CStr() const;
    void __cdecl Format(const char* pFmt, ...);
};

struct CResRef
{
    int m_nData[4];

    const char* GetResRefStr() const;
};

struct CVector
{
    float m_fX;
    float m_fY;
    float m_fZ;

    CVector() {}
    CVector(float x, float y, float z) : m_fX(x), m_fY(y), m_fZ(z) {}
};

struct CObjectId
{
    unsigned int m_nId;

    void Build(int nAreaId, int nType, int nSub, int nFlag1, int nFlag2, int nFlag3);
};

struct CAreaObject
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void VStub28();
    virtual void VStub2C();
    virtual void VStub30();
    virtual void VStub34();
    virtual void VStub38();
    virtual void VStub3C();
    virtual void VStub40();
    virtual void VStub44();
    virtual void VStub48();
    virtual void VStub4C();
    virtual void VStub50();
    virtual void VStub54();
    virtual void VStub58();
    virtual void VStub5C();
    virtual void VStub60();
    virtual void VStub64();
    virtual void VStub68();
    virtual void VStub6C();
    virtual void VStub70();
    virtual void VStub74();
    virtual void VStub78();
    virtual void VStub7C();
    virtual void VStub80();
    virtual void VStub84();
    virtual void VStub88();
    virtual void PrepareForScene(); // +0x8c

    int m_pad04[2];       // +0x04..+0x0c
    CResRef m_resArea;    // +0x0c..+0x1c
    int m_nPad1C;         // +0x1c
    CExoString m_sName;   // +0x20..+0x2c

    CResRef* GetLayoutResRef();
    void LoadArea(void* pScene, int nArg2);
    void PostLoadArea(void* pScene, int nArg2);
    void ActivateArea();
};

struct CGameObject
{
    virtual void VStub00();
    virtual void VStub04();
    virtual void VStub08();
    virtual void VStub0C();
    virtual void VStub10();
    virtual void VStub14();
    virtual void VStub18();
    virtual void VStub1C();
    virtual void VStub20();
    virtual void VStub24();
    virtual void GetPosition(CVector* pOut); // +0x28
    virtual CAreaObject* AsArea();           // +0x2c

    int m_pad04[2];     // +0x04..+0x0c
    CResRef m_resRef;   // +0x0c..+0x1c
};

struct CMinigameHost
{
    void StopMinigame();
};

struct CSoundManager
{
    void SetListenerPos(CVector pos);
};

struct CGuiLoadScreen
{
    int m_pad00[1070];        // +0x0000..+0x10b8
    int m_nVisitCount;        // +0x10b8
    CExoString m_sAreaName;   // +0x10bc

    void SetProgressMax(int nMax);
    void SetProgressStep(int nStep);
    void SetLoadImage(int nImageId);
    void SetLoadHint(int nHintStrRef, int nFlag);
    void SetAreaTip(int nTipId, int bFlag);
    void AdvanceProgress();
    void FinalizeTip();
    void SetAreaTitle(CExoString sTitle);
};

struct CGuiManager
{
    CGuiLoadScreen* FindOverlay(int nId);
    CGuiLoadScreen* GetOverlay(int nId) { return FindOverlay(nId); }
    void CreateOverlay(int nId, int nArg);
    void CloseOverlay(int nId);
    void FadeScreen(int bFadeIn, float fSpeed, float fTargetAlpha, CVector color);
};

struct CClientModule
{
    int GetAreaVisitCount(const CExoString* pAreaName);
    void SetAreaVisitCount(const CExoString* pAreaName, int nCount);
};

struct CClientApp
{
    int m_pad00[40];
    CClientModule* m_pModule; // +0xa0
    int m_padA4[4];
    CGuiManager* m_pGuiMgr;   // +0xb4
    CGuiManager* GetGuiMgr() { return m_pGuiMgr; }
};

struct CExoResMan
{
    void MountResourceDir(const CExoString& sPath, int nType);
    int MountRimArchive(const CExoString& sPath, int bFlag1, int bFlag2, int bFlag3);
};

extern CClientApp* g_pClientApp;
extern CSoundManager* g_pSoundMgr;
extern CExoResMan* g_pResMan;
extern void* g_pScene;
extern unsigned int g_nInvalidObjectId;
extern unsigned char g_nObjLookupSuccess;

extern void __cdecl PumpLoadingRender(int nFlag1, int nFlag2);
extern void* __cdecl CreateScene(const char* pName);
extern void __cdecl DebugPrint(const char* pFmt, ...);

class CCampaign
{
public:
    int m_pad00[71];               // +0x000..+0x11c
    unsigned int m_nActiveAreaId;  // +0x11c
    CMinigameHost* m_pMinigame;    // +0x120
    CGameObject* m_pPlayerObj;     // +0x124
    int m_pad128[31];              // +0x128..+0x1a4
    int m_nTransitionState;        // +0x1a4
    CExoString m_sPendingArea;     // +0x1a8
    CExoString m_sPendingWaypoint; // +0x1b4
    int m_pad1c0[77];              // +0x1c0..+0x2f4
    int m_nLoadImageId;            // +0x2f4
    int m_nLoadTipId;              // +0x2f8

    void UnloadCurrentArea();
    void CleanupMinigame();
    unsigned char GetGameObject(const CObjectId* pId, CGameObject** ppOut);
    void LoadStageResources(int nStage);
    void SetActiveArea(int nAreaId, int nArg2, int nLoadHintStrRef);
};

void CCampaign::SetActiveArea(int nAreaId, int nArg2, int nLoadHintStrRef)
{
    CObjectId objId;
    objId.m_nId = g_nInvalidObjectId;
    CGameObject* pGameObj = 0;

    UnloadCurrentArea();
    if (m_pMinigame != 0)
    {
        m_pMinigame->StopMinigame();
        CleanupMinigame();
    }

    if (m_pPlayerObj != 0)
    {
        CVector vPos;
        m_pPlayerObj->GetPosition(&vPos);
        g_pSoundMgr->SetListenerPos(vPos);
    }

    if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) == 0)
    {
        g_pClientApp->GetGuiMgr()->CreateOverlay(0x41, 0);
        g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->SetProgressMax(0x1e);
        g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->SetProgressStep(3);
        { CGuiLoadScreen* pScr = g_pClientApp->GetGuiMgr()->FindOverlay(0x41); pScr->SetLoadImage(m_nLoadImageId); }
        g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->SetLoadHint(nLoadHintStrRef, 0);
    }

    if (m_nLoadTipId >= 0)
    {
        CGuiLoadScreen* pScr = g_pClientApp->GetGuiMgr()->FindOverlay(0x41); pScr->SetAreaTip(m_nLoadTipId, 1);
    }

    if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) != 0)
    {
        g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->AdvanceProgress();
    }
    PumpLoadingRender(0, 1);

    objId.Build(nAreaId, 7, nAreaId, 0, 1, 1);
    m_nActiveAreaId = objId.m_nId;

    if (GetGameObject(&objId, &pGameObj) == g_nObjLookupSuccess)
    {
        if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) != 0)
        {
            g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->AdvanceProgress();
            PumpLoadingRender(0, 1);
        }

        CExoString sBipPath;
        sBipPath.Format("HD0:Data\\Bips\\%s", pGameObj->m_resRef.GetResRefStr());
        g_pResMan->MountResourceDir("HD0:Data\\players", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\alien", 2);
        g_pResMan->MountResourceDir(sBipPath, 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_abbot0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_bwind0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_dhand0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_dstar0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_ho0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_kang0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_sfox0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_sky0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_wflower0", 2);
        g_pResMan->MountResourceDir("HD0:Data\\bips\\j00h_zu0", 2);
    }

    if (m_nLoadTipId >= 0)
    {
        g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->FinalizeTip();
    }

    if (g_pScene == 0)
    {
        g_pScene = CreateScene("scene");
    }

    if (pGameObj != 0)
    {
        if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) != 0)
        {
            g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->AdvanceProgress();
            PumpLoadingRender(0, 1);
        }

        CAreaObject* pArea = pGameObj->AsArea();
        if (pArea != 0)
        {
            int nVisits = g_pClientApp->m_pModule->GetAreaVisitCount(&pArea->m_sName);
            g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->m_nVisitCount = nVisits;
            { CGuiLoadScreen* pScr = g_pClientApp->GetGuiMgr()->FindOverlay(0x41); pScr->m_sAreaName = pArea->m_sName; }

            if (g_pScene != 0)
            {
                CExoString sRimPath;
                pArea->PrepareForScene();
                DebugPrint("******\nCCampaign::SetActiveArea:\n");
                DebugPrint("  Area:%s RRS:%s\n******\n", pArea->m_sName.CStr(), pArea->m_resArea.GetResRefStr());

                sRimPath = "HD0:\\Data\\";
                sRimPath = sRimPath + pArea->m_resArea.GetResRefStr();
                sRimPath = sRimPath + "\\";
                sRimPath = sRimPath + pArea->GetLayoutResRef()->GetResRefStr();

                if (g_pResMan->MountRimArchive(sRimPath, 1, 0, 1) == 0)
                {
                    sRimPath = "HD0:\\Data\\";
                    sRimPath = sRimPath + pArea->GetLayoutResRef()->GetResRefStr();
                    g_pResMan->MountRimArchive(sRimPath, 1, 0, 1);
                }

                if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) != 0)
                {
                    g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->AdvanceProgress();
                    PumpLoadingRender(0, 1);
                }

                g_pResMan->MountRimArchive(sRimPath, 0, 0, 1);

                sRimPath = "HD0:\\Data\\";
                sRimPath = sRimPath + pArea->m_resArea.GetResRefStr();
                sRimPath = sRimPath + "\\";
                sRimPath = sRimPath + pArea->GetLayoutResRef()->GetResRefStr();
                sRimPath = sRimPath + "-a";

                if (g_pResMan->MountRimArchive(sRimPath, 1, 0, 1) == 0)
                {
                    sRimPath = "HD0:\\Data\\";
                    sRimPath = sRimPath + pArea->GetLayoutResRef()->GetResRefStr();
                    sRimPath = sRimPath + "-a";
                    g_pResMan->MountRimArchive(sRimPath, 1, 0, 1);
                }

                if (g_pClientApp->GetGuiMgr()->FindOverlay(0x41) != 0)
                {
                    g_pClientApp->GetGuiMgr()->FindOverlay(0x41)->AdvanceProgress();
                    PumpLoadingRender(0, 1);
                }

                g_pResMan->MountRimArchive(sRimPath, 0, 0, 1);

                LoadStageResources(2);
                Sleep(0);
                LoadStageResources(4);
                Sleep(0);
                LoadStageResources(12);
                Sleep(0);
                LoadStageResources(13);
                Sleep(0);
                LoadStageResources(9);
                Sleep(0);
                LoadStageResources(11);
                Sleep(0);
                LoadStageResources(8);
                Sleep(0);
                LoadStageResources(14);
                Sleep(0);
                LoadStageResources(15);
                Sleep(0);

                ++nVisits;
                g_pClientApp->m_pModule->SetAreaVisitCount(&pArea->m_sName, nVisits);
                pArea->LoadArea(g_pScene, nArg2);
                pArea->PostLoadArea(g_pScene, nArg2);

                if (g_pClientApp->GetGuiMgr()->FindOverlay(0x1e) == 0)
                {
                    g_pClientApp->GetGuiMgr()->CreateOverlay(0x1e, 0);
                }
                g_pClientApp->GetGuiMgr()->GetOverlay(0x1e)->SetAreaTitle(pArea->m_sName);
            }
        }
    }

    m_nLoadTipId = -1;
    g_pClientApp->GetGuiMgr()->CloseOverlay(0x41);
    g_pClientApp->GetGuiMgr()->FadeScreen(0, 0.0f, 0.0f, CVector(0.0f, 0.0f, 0.0f));
    g_pClientApp->GetGuiMgr()->FadeScreen(1, 10.0f, 1.0f, CVector(0.0f, 0.0f, 0.0f));

    if (pGameObj != 0 && pGameObj->AsArea() != 0)
    {
        pGameObj->AsArea()->ActivateArea();
    }

    m_sPendingArea = "";
    m_sPendingWaypoint = "";
    m_nTransitionState = -1;
}
