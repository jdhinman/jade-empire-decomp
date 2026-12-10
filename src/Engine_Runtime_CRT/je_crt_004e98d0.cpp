// Function: je_crt_004e98d0
// Address:  0x004e98d0 (2976 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:53:54.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e98d0
/*
 * Notes:
 * CPlayerCreature::SavePlayer(CResGFF* pRes, CResStruct* pStruct) serializes the full player-specific state of a Jade Empire player character into a GFF save structure.
 * 
 * Key subsystems & struct layout:
 * - CPlayerCreature fields: m_vPosition (+0x44), m_vOrientation (+0x50), m_CollisionHull (+0x400), m_pJournal (+0x7f0), m_sFirstName (+0x7f4), m_nCurrentXP (+0x808), m_nSkinColor..m_nTatoo2Color (+0x80c..+0x80f), m_aMapFlags[10] (+0x810..+0x837), m_nMapCurrent (+0x838), m_nMapAvailablePoints (+0x83c), m_nLevel (+0x846), m_nClass (+0x847), core attributes m_nBody..m_nDrunkBase (+0x93c..+0x950), m_nUnassignedPts (+0x958), m_nGender (+0x95c), m_nGold (+0x960), m_sSoundSet (+0x964), m_Amulet (+0x998, active flag at +0x9d4), m_sPendingArea (+0x9dc), m_sPendingWP (+0x9e8), m_Gems (+0xa10), m_Recipes (+0xa1c), m_bHenchLock (+0x1170), m_Progress (+0x1184), m_bUseSavedTransform (+0x11c4, pos +0x11c8, dir +0x11d4), m_nFeedbackXP (+0x11e8), m_nFeedbackSilver (+0x11ec), m_FeedbackItems (+0x11f0), m_bPolymorphed (+0x1230), and m_nPlayerOrigApp (+0x12e8).
 * 
 * Algorithm & side effects:
 * 1. If the player amulet is active, deactivates it before saving.
 * 2. If m_bUseSavedTransform is set (e.g., saving during a transition or combat cutscene), temporarily sweeps a collision hull 1.0 unit backward along the saved direction via CArea::SweepTest to place the creature at a safe position before SaveCreatureBase(), then restores the original position/orientation and clears m_bUseSavedTransform.
 * 3. Writes core player GFF fields (omitting default zero/empty values), plus nested GFF structs and lists: Map (Map1..Map10, MapCurrent, MapAvailablePoints), Stats (Body, Mind, Spirit, HealthBase, ChiBase, DrunkBase, UnassignedPts, Gold), Looks (Gender), Journal, Gems, Amulet, Recipes, Progress, Henchmen, optional HenchStore (only when object "j00h_henchstorea" exists), FeedbackItemList (FBPlotItemID, FBPlotItemCount), FeedbackXP, and FeedbackSilver.
 * 
 * Modding notes & compiler details:
 * - Custom player attributes, extra map slots, or modded amulet/gem persistence hook cleanly into this GFF schema.
 * - CCollisionResult uses 32-bit int storage (no char buffer), avoiding /GS stack cookies and yielding an exact 0x104-byte SEH frame with 8 unwind states (0..7).
 */

#include <stddef.h>

struct CVector {
    float x;
    float y;
    float z;

    inline CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    inline CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize(float fScale);
};

inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CVector operator*(const CVector& v, float s) {
    return CVector(v.x * s, v.y * s, v.z * s);
}

CVector ComputeForwardDir(const CVector& vAngles);

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    CExoString();
    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();
    int operator==(const CExoString& other) const;
    int operator!=(const char* szText) const;
    CExoString& operator+=(const CExoString& other);
    const char* CStr() const;
};

struct CExoLocString {
    unsigned char m_pad00[0x14];
    CExoString GetString(int nLang);
};

struct CErrorAssert {
    void Assert(int nLine, const char* szFile, int nUnused);
};

struct CErrorManager {
    unsigned char m_pad00[0x8];
    CErrorAssert* m_pAssert; // 0x08
};

extern CErrorManager* g_pErrorManager;

template <typename T>
struct CExoArray {
    int m_nNum;
    int m_nAllocatedSize;
    T* m_pElement;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pErrorManager->m_pAssert->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CResStruct {
    int m_nIndex;
    inline CResStruct() : m_nIndex(-1) {}
};

struct CResList {
    int m_nIndex;
    int m_nField;
    inline CResList() : m_nIndex(-1), m_nField(-1) {}
};

struct CResGFF {
    int GetStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* szLabel);
    int AddStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* szLabel, int nType);
    int AddList(CResList* pOutList, CResStruct* pParent, const char* szLabel);
    int AddListElement(CResStruct* pOutStruct, CResList* pList, int nType);
    int WriteFieldBYTE(CResStruct* pStruct, unsigned char nVal, const char* szLabel);
    int WriteFieldWORD(CResStruct* pStruct, unsigned short nVal, const char* szLabel);
    int WriteFieldDWORD(CResStruct* pStruct, unsigned int nVal, const char* szLabel);
    int WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel);
    int WriteFieldCExoString(CResStruct* pStruct, const CExoString* pVal, const char* szLabel);

    inline int WriteFieldBYTE(CResStruct* pStruct, unsigned char nVal, const char* szLabel, unsigned char nDefault) {
        if (nVal == nDefault) {
            return 1;
        }
        return WriteFieldBYTE(pStruct, nVal, szLabel);
    }

    inline int WriteFieldDWORD(CResStruct* pStruct, unsigned int nVal, const char* szLabel, unsigned int nDefault) {
        if (nVal == nDefault) {
            return 1;
        }
        return WriteFieldDWORD(pStruct, nVal, szLabel);
    }

    inline int WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel, int nDefault) {
        if (nVal == nDefault) {
            return 1;
        }
        return WriteFieldINT(pStruct, nVal, szLabel);
    }

    inline int WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel, const CExoString& sDefault) {
        if (sVal == sDefault) {
            return 1;
        }
        return WriteFieldCExoString(pStruct, &sVal, szLabel);
    }
};

struct CCollisionResult {
    int m_pad00[24];
    int m_nType; // 0x60
    int m_pad64[2];
    CCollisionResult();
};

struct CArea {
    unsigned char m_pad00[0x20];
    CExoString m_sAreaTag; // 0x20

    int SweepTest(CVector vStart, CVector vDir, float fDist, void* pHull, int nFlag1, CVector* pOutPos, CCollisionResult* pHit, int nFlag2, int nFlag3, int nFlag4);
};

struct CGameServer {
    CArea* GetCurrentArea();
    unsigned int GetAreaIndex(CExoString* pAreaTag);
    unsigned int FindObjectByTag(const CExoString& sTag, int nIndex, int nFlag);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameServer* m_pServer; // 0xa0

    inline CGameServer* GetServer() { return m_pServer; }
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nInvalidObjectId;

struct CJournal {
    unsigned char m_pad00[0x10];
    int m_nEntryCount; // 0x10

    void SaveEntry(CResStruct* pStruct, CResGFF* pRes, int nIndex);
};

struct CGem {
    unsigned char m_pad00[0x4];
    int m_nGemId; // 0x04

    void SaveGem(CResGFF* pRes, CResStruct* pStruct);
};

struct CAmulet {
    unsigned char m_pad00[0x3c];
    unsigned char m_bActive; // 0x3c
    unsigned char m_pad3d[0x3];

    void Deactivate();
    void SaveAmulet(CResGFF* pRes, CResStruct* pStruct);
};

struct CProgressTracker {
    unsigned char m_pad00[0x4];
    void SaveProgress(CResGFF* pRes, CResStruct* pStruct);
};

struct CPlayerCreature {
    unsigned char m_pad04[0x40];
    CVector m_vPosition;                        // 0x44
    CVector m_vOrientation;                     // 0x50
    unsigned char m_pad5c[0x3a4];
    unsigned char m_CollisionHull[0x3f0];       // 0x400
    CJournal* m_pJournal;                       // 0x7f0
    CExoLocString m_sFirstName;                 // 0x7f4 (0x14 bytes)
    unsigned int m_nCurrentXP;                  // 0x808
    unsigned char m_nSkinColor;                 // 0x80c
    unsigned char m_nHairColor;                 // 0x80d
    unsigned char m_nTatoo1Color;               // 0x80e
    unsigned char m_nTatoo2Color;               // 0x80f
    unsigned int m_aMapFlags[10];               // 0x810..0x837
    unsigned int m_nMapCurrent;                 // 0x838
    unsigned int m_nMapAvailablePoints;         // 0x83c
    unsigned char m_pad840[0x6];
    unsigned char m_nLevel;                     // 0x846
    unsigned char m_nClass;                     // 0x847
    unsigned char m_pad848[0xf4];
    unsigned int m_nBody;                       // 0x93c
    unsigned int m_nMind;                       // 0x940
    unsigned int m_nSpirit;                     // 0x944
    unsigned int m_nHealthBase;                 // 0x948
    unsigned int m_nChiBase;                    // 0x94c
    unsigned int m_nDrunkBase;                  // 0x950
    unsigned char m_pad954[0x4];
    unsigned int m_nUnassignedPts;              // 0x958
    unsigned char m_nGender;                    // 0x95c
    unsigned char m_pad95d[0x3];
    unsigned int m_nGold;                       // 0x960
    CExoString m_sSoundSet;                     // 0x964
    unsigned char m_pad970[0x28];
    CAmulet m_Amulet;                           // 0x998 (0x40 bytes -> 0x9d8)
    unsigned char m_pad9d8[0x4];
    CExoString m_sPendingArea;                  // 0x9dc
    CExoString m_sPendingWP;                    // 0x9e8
    unsigned char m_pad9f4[0x1c];
    CExoArray<CGem*> m_Gems;                    // 0xa10 (0x0c bytes)
    CExoArray<int> m_Recipes;                   // 0xa1c (0x0c bytes)
    unsigned char m_pada28[0x748];
    int m_bHenchLock;                           // 0x1170
    unsigned char m_pad1174[0x10];
    CProgressTracker m_Progress;                // 0x1184
    unsigned char m_pad1188[0x3c];
    int m_bUseSavedTransform;                   // 0x11c4
    CVector m_vSavedPos;                        // 0x11c8
    CVector m_vSavedDir;                        // 0x11d4
    unsigned char m_pad11e0[0x8];
    int m_nFeedbackXP;                          // 0x11e8
    int m_nFeedbackSilver;                      // 0x11ec
    CExoArray<unsigned short> m_FeedbackItems;  // 0x11f0 (0x0c bytes)
    unsigned char m_pad11fc[0x34];
    int m_bPolymorphed;                         // 0x1230
    unsigned char m_pad1234[0xb4];
    int m_nPlayerOrigApp;                       // 0x12e8

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void SetPosition(const CVector& vPos, int bUpdate); // +0x58

    void SetOrientation(const CVector& vOrient);
    int SaveCreatureBase(CResGFF* pRes, CResStruct* pStruct);
    CArea* GetArea();
    void SaveHenchmen(CResGFF* pRes, CResStruct* pStruct);
    void SaveHenchStore(CResGFF* pRes, CResStruct* pStruct);

    inline CAmulet* GetAmulet() { return &m_Amulet; }

    int SavePlayer(CResGFF* pRes, CResStruct* pStruct);
};

int CPlayerCreature::SavePlayer(CResGFF* pRes, CResStruct* pStruct) {
    CResList journalList;
    CResList gemsList;
    CResList recipesList;
    CResList feedbackItemList;

    CResStruct journalStruct;
    CResStruct gemStruct;
    CResStruct recipeStruct;
    CResStruct amuletStruct;
    CResStruct progressStruct;
    CResStruct henchmenStruct;
    CResStruct henchStoreStruct;
    CResStruct feedbackItemStruct;

    CVector vSavedPos;
    CVector vSavedOrient;

    if (GetAmulet() && GetAmulet()->m_bActive) {
        GetAmulet()->Deactivate();
    }

    if (m_bUseSavedTransform) {
        vSavedPos = m_vPosition;
        vSavedOrient = m_vOrientation;

        CVector vDir = ComputeForwardDir(m_vSavedDir) * -1.0f;
        vDir.Normalize(1.0f);

        CCollisionResult hit;
        hit.m_nType = 3;
        CVector vOutPos;

        if (g_pAppManager->GetServer()->GetCurrentArea()->SweepTest(
                m_vSavedPos + vDir, vDir, 1.0f, m_CollisionHull, 1, &vOutPos, &hit, 1, 1, 1)) {
            SetPosition(m_vSavedPos + vDir, 1);
        } else {
            SetPosition(vOutPos, 1);
        }
    }

    if (!SaveCreatureBase(pRes, pStruct)) {
        return 0;
    }

    if (m_bUseSavedTransform) {
        SetPosition(vSavedPos, 1);
        SetOrientation(vSavedOrient);
        m_bUseSavedTransform = 0;
    }

    CArea* pArea = g_pAppManager->GetServer()->GetCurrentArea();
    unsigned int nAreaIdx = g_pAppManager->GetServer()->GetAreaIndex(&pArea->m_sAreaTag);
    pRes->WriteFieldDWORD(pStruct, nAreaIdx, "CurrentArea", 0);
    pRes->WriteFieldINT(pStruct, m_nPlayerOrigApp, "PlayerOrigApp");

    if (m_sPendingArea != "") {
        pRes->WriteFieldCExoString(pStruct, &m_sPendingArea, "PendingArea");
        {
            CExoString sEmpty("");
            if (!(m_sPendingWP == sEmpty)) {
                pRes->WriteFieldCExoString(pStruct, &m_sPendingWP, "PendingWP");
            }
        }
        {
            CExoString sEmpty("");
            CArea* pPendingArea = GetArea();
            pRes->WriteFieldCExoString(pStruct, pPendingArea->m_sAreaTag, "PendingAreaFrom", sEmpty);
        }
    }

    {
        CExoString sEmpty("");
        pRes->WriteFieldCExoString(pStruct, m_sFirstName.GetString(0), "FirstName", sEmpty);
    }
    pRes->WriteFieldDWORD(pStruct, m_nCurrentXP, "CurrentXP", 0);
    pRes->WriteFieldBYTE(pStruct, m_nLevel, "Level", 0);
    pRes->WriteFieldBYTE(pStruct, m_nClass, "Class", 0);
    pRes->WriteFieldBYTE(pStruct, m_nSkinColor, "SkinColor", 0);
    pRes->WriteFieldBYTE(pStruct, m_nHairColor, "HairColor", 0);
    pRes->WriteFieldBYTE(pStruct, m_nTatoo1Color, "Tatoo1Color", 0);
    pRes->WriteFieldBYTE(pStruct, m_nTatoo2Color, "Tatoo2Color", 0);
    {
        CExoString sEmpty("");
        if (!(m_sSoundSet == sEmpty)) {
            pRes->WriteFieldCExoString(pStruct, &m_sSoundSet, "SoundSet");
        }
    }
    pRes->WriteFieldINT(pStruct, m_bPolymorphed, "Polymorphed", 0);
    pRes->WriteFieldINT(pStruct, m_bHenchLock, "HenchLock", 0);

    CResStruct mapStruct;
    if (pRes->AddStruct(&mapStruct, pStruct, "Map", 0)) {
        for (int i = 0; i < 10; i++) {
            CExoString sKey("Map");
            sKey += CExoString(i + 1);
            pRes->WriteFieldDWORD(&mapStruct, m_aMapFlags[i], sKey.CStr());
        }
        pRes->WriteFieldDWORD(&mapStruct, m_nMapCurrent, "MapCurrent", 0);
        pRes->WriteFieldDWORD(&mapStruct, m_nMapAvailablePoints, "MapAvailablePoints", 0);
    }

    CResStruct statsStruct;
    if (!pRes->GetStruct(&statsStruct, pStruct, "Stats")) {
        if (!pRes->AddStruct(&statsStruct, pStruct, "Stats", 0)) {
            return 0;
        }
    }

    pRes->WriteFieldDWORD(&statsStruct, m_nBody, "Body", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nMind, "Mind", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nSpirit, "Spirit", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nHealthBase, "HealthBase", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nChiBase, "ChiBase", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nDrunkBase, "DrunkBase", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nUnassignedPts, "UnassignedPts", 0);
    pRes->WriteFieldDWORD(&statsStruct, m_nGold, "Gold", 0);

    CResStruct looksStruct;
    if (!pRes->AddStruct(&looksStruct, pStruct, "Looks", 0)) {
        return 0;
    }

    int bResult = pRes->WriteFieldBYTE(&looksStruct, m_nGender, "Gender", 0);

    int nJournalCount = !m_pJournal ? 0 : m_pJournal->m_nEntryCount;
    if (!pRes->AddList(&journalList, pStruct, "Journal")) {
        return 0;
    }
    for (int i = 0; i < nJournalCount; i++) {
        pRes->AddListElement(&journalStruct, &journalList, 0);
        m_pJournal->SaveEntry(&journalStruct, pRes, i);
    }

    int nNumGems = m_Gems.m_nNum;
    if (nNumGems > 0) {
        if (!pRes->AddList(&gemsList, pStruct, "Gems")) {
            return 0;
        }
        for (int i = 0; i < m_Gems.m_nNum; i++) {
            pRes->AddListElement(&gemStruct, &gemsList, 0);
            CGem* pGem = m_Gems[i];
            if (pGem->m_nGemId) {
                pGem->SaveGem(pRes, &gemStruct);
            }
        }
    }

    if (GetAmulet()) {
        if (pRes->AddStruct(&amuletStruct, pStruct, "Amulet", 0)) {
            GetAmulet()->SaveAmulet(pRes, &amuletStruct);
        }
    }

    if (m_Recipes.m_nNum != 0) {
        if (pRes->AddList(&recipesList, pStruct, "Recipes")) {
            for (int i = 0; i < m_Recipes.m_nNum; i++) {
                pRes->AddListElement(&recipeStruct, &recipesList, 0);
                pRes->WriteFieldINT(&recipeStruct, m_Recipes[i], "Recipe", 0);
            }
        }
    }

    if (pRes->AddStruct(&progressStruct, pStruct, "Progress", 0)) {
        m_Progress.SaveProgress(pRes, &progressStruct);
    }

    if (pRes->AddStruct(&henchmenStruct, pStruct, "Henchmen", 0)) {
        SaveHenchmen(pRes, &henchmenStruct);
    }

    bool bHasStore;
    {
        CExoString sTag("j00h_henchstorea");
        CGameServer* pSrv = g_pAppManager->GetServer();
        unsigned int nInv = g_nInvalidObjectId;
        bHasStore = (pSrv->FindObjectByTag(sTag, 0, 0) != nInv);
    }
    if (bHasStore) {
        if (pRes->AddStruct(&henchStoreStruct, pStruct, "HenchStore", 0)) {
            SaveHenchStore(pRes, &henchStoreStruct);
        }
    }

    if (m_FeedbackItems.m_nNum > 0) {
        if (!pRes->AddList(&feedbackItemList, pStruct, "FeedbackItemList")) {
            return 0;
        }
        for (int i = 0; i < m_FeedbackItems.m_nNum; i++) {
            pRes->AddListElement(&feedbackItemStruct, &feedbackItemList, 0);
            unsigned short wItemId = m_FeedbackItems[i];
            if (wItemId) {
                pRes->WriteFieldWORD(&feedbackItemStruct, wItemId, "FBPlotItemID");
                pRes->WriteFieldINT(&feedbackItemStruct, 1, "FBPlotItemCount");
            }
        }
    }

    if (m_nFeedbackXP > 0) {
        bResult = pRes->WriteFieldINT(pStruct, m_nFeedbackXP, "FeedbackXP", 0);
    }
    if (m_nFeedbackSilver > 0) {
        bResult = pRes->WriteFieldINT(pStruct, m_nFeedbackSilver, "FeedbackSilver", 0);
    }

    return bResult;
}
