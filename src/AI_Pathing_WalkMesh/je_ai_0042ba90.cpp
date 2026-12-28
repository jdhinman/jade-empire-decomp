// Function: je_ai_0042ba90
// Address:  0x0042ba90 (4069 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T20:48:56.185Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042ba90
/*
 * Notes:
 * Replaces the player character from a saved character file, optionally as a row of polymorph.2da. It resolves the in-progress save folder, loads <name>.sav as a GFF (falling back to a packaged SAV resource), and remembers the current position, facing, area, active style and a flag. It then clears styles and effects, loads the creature, and restores what it remembered. With row -1 it clamps body, mind and spirit to at least 1 and recomputes maximum health, chi and focus. With a real row it takes appearance, the three stats, styles, name and up to four items from the table; health and chi become 100 + 10 per point of body or spirit, and focus is 0. On difficulty 3, health is tripled, and for appearance 0x1a with campaign difficulty 3 style damage is tripled too. Original quirk: in that block current chi is set from the health value times 2, not from chi; the chi value is read and never used. Class, field and accessor names are inferred.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& o);
    CExoString operator+(const CExoString& o);
    const char* CStr();
    void __cdecl Format(const char* szFmt, ...);
};

struct CExoLocString : public CExoString {
    int m_nStrRef;

    inline void SetString(const CExoString& s) {
        m_nStrRef = -1;
        CExoString::operator=(s);
    }
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef(const CExoString& sName);
    CResRef(const char* szName);
    CResRef(const CResRef& o);
    CResRef operator=(const CExoString& sName);
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CAssertHandler {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CAliasList {
    CExoString ResolveAlias(const CExoString& sAlias, int nMax, int bFlag);
};

struct CTlkTable {
    CExoString GetString(int nStrRef, int bGender, int bFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;  // +0x08
    CAliasList* m_pAliasList;   // +0x0c
    CTlkTable* m_pTlkTable;     // +0x10
    inline CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;
extern unsigned int g_oidInvalid;

template <typename T>
struct CExoArrayList {
    int m_nAllocated; // +0x00
    int m_nCount;     // +0x04
    int m_nUnused;    // +0x08
    T* m_pElements;   // +0x0c

    inline T operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssert->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CStyleEntry {
    unsigned char m_pad00[0x28];
    float m_fDamageMult; // +0x28
};

struct CResStruct {
    int m_nIndex;
    CResStruct() : m_nIndex(-1) {}
};

struct CResGFF {
    unsigned char m_pad04[0x90];
    int m_bLoaded; // +0x94
    unsigned char m_pad98[0x8]; // total 0xa0

    virtual ~CResGFF();
    CResGFF();
    CResGFF(int nResType, const char* szTag, const CResRef& resRef);
    int ReadGFFFile(const char* szPath);
    int GetTopLevelStruct(CResStruct* pStruct);
};

struct C2DATableBase {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut); // +0x0c
};

struct C2DA {
    unsigned char m_pad04[0x18];
    C2DATableBase m_Table;      // +0x1c
    unsigned char m_pad20[0x64]; // total 0x84

    virtual ~C2DA();
    C2DA(CResRef resRef, int bFlag);
    void Load2DArray();
    void Unload2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOut);
    inline int GetINTEntry(int nRow, int nCol) { int nVal; return GetINTEntry(nRow, nCol, &nVal) ? nVal : 0; }
    int GetCExoStringEntryByName(int nRow, const CExoString& sCol, CExoString* pOut);
};

struct C2DAManager {
    CExoArrayList<C2DA*>* m_pTables;
};

extern C2DAManager* g_p2daManager;

struct CCreatureStaticRes {
    unsigned char m_pad00[0xe8];
    int m_nAppearanceType; // +0xe8
};

struct CPlayerInventory {
    void AddItem(CResRef* pRes);
};

struct CPlayerStyleList {
    unsigned char m_pad00[0x40];
    int GetCount();
};

struct CPlayerCreature {
    unsigned char m_pad04[0x4];
    unsigned int m_oidArea;          // +0x08
    unsigned char m_pad0c[0x10];
    CCreatureStaticRes* m_pStaticRes;// +0x1c
    unsigned char m_pad20[0x24];
    CVector m_vPos;                  // +0x44
    CVector m_vFacing;               // +0x50
    unsigned char m_pad5c[0x408];
    int m_nStyleCount;               // +0x464
    int m_nStyleAlloc;               // +0x468
    CStyleEntry** m_pStyles;         // +0x46c
    float m_fHealth;                 // +0x470
    float m_fPad474;                 // +0x474
    float m_fChi;                    // +0x478
    unsigned char m_pad47c[0xc];
    float m_fFocus;                  // +0x488
    unsigned char m_pad48c[0x40];
    int m_nAppearanceOverride;       // +0x4cc
    unsigned char m_pad4d0[0xb8];
    void* m_pModel;                  // +0x588
    unsigned char m_pad58c[0x264];
    CPlayerInventory* m_pInventory;  // +0x7f0
    CExoLocString m_sFirstName;      // +0x7f4..0x803
    unsigned char m_pad804[0x4];
    int m_nActiveStyle;              // +0x808
    unsigned char m_pad80c[0x4];
    int m_nSecondaryStyle;           // +0x810
    unsigned char m_pad814[0x4];
    int m_nPrimaryStyle;             // +0x818
    unsigned char m_pad81c[0x20];
    int m_nField83c;                 // +0x83c
    unsigned char m_pad840[0x6];
    unsigned char m_bFlag846;        // +0x846
    unsigned char m_pad847[0xf5];
    int m_nBody;                     // +0x93c
    int m_nMind;                     // +0x940
    int m_nSpirit;                   // +0x944
    unsigned char m_pad948[0x1c];
    CExoString m_sSoundSet;          // +0x964..0x96f
    unsigned char m_pad970[0x28];
    CPlayerStyleList m_StyleList;    // +0x998
    inline CPlayerStyleList* GetStyleList() { return &m_StyleList; }
    unsigned char m_pad9d8[0x38];
    int m_nFieldA10;                 // +0xa10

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
    virtual int LoadFromGFF(CResGFF* pGff, CResStruct* pStruct); // +0x4c
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void SetAreaId(unsigned int* pOid);                  // +0x98
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void ResetState(int nArg);                           // +0xb0
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual unsigned int CalcMaxHealth();                        // +0xe0
    virtual unsigned int CalcMaxChi();                           // +0xe4
    virtual unsigned int CalcMaxFocus();                         // +0xe8
    virtual void VEC();
    virtual void SetMaxHealth(unsigned int nVal);                // +0xf0
    virtual void SetMaxChi(unsigned int nVal);                   // +0xf4
    virtual void SetMaxFocus(unsigned int nVal);                 // +0xf8

    void RemoveStyle(int nIndex);
    void ClearEffects();
    void SetPosition(CVector* pPos, int bArg);
    void SetFacing(CVector vFacing, int bArg1, int bArg2, float fSpeed);
    void SetActiveStyle(int nStyle);
    void SetHealth(float fHealth, int bArg);
    void SetChi(float fChi, int bArg);
    void SetFocus(float fFocus);
    void AddStyle(int nStyleId, unsigned char bFlag);
    int GetAppearanceTypeOutOfLine();
    void EquipStyle(int nStyleId);
    void SetDefaultStyle(int nArg);
    void LoadSoundSet(const CExoString& sArg);
    void UpdateModel();

    inline int GetBody() const { return m_nBody; }
    inline void SetBody(int nVal) { m_nBody = nVal; }
    inline int GetMind() const { return m_nMind; }
    inline void SetMind(int nVal) { m_nMind = nVal; }
    inline int GetSpirit() const { return m_nSpirit; }
    inline void SetSpirit(int nVal) { m_nSpirit = nVal; }
    inline CPlayerInventory* GetInventory() { return m_pInventory; }
    inline void SetFirstName(const CExoString& s) { m_sFirstName.SetString(s); }
    inline void SetSoundSet(const CExoString& s) { m_sSoundSet = s; }

    inline CStyleEntry*& GetStyleEntry(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nStyleCount) {
            g_pExoBase->m_pAssert->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pStyles[nIndex];
    }

    inline int GetAppearanceType() {
        if (m_nAppearanceOverride >= 0) {
            return m_nAppearanceOverride;
        }
        if (!m_pStaticRes) {
            g_pExoBase->m_pAssert->AssertFail(
                0x40d,
                "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
                "CCreature::GetAppearanceType() Static CResObject NULL");
        }
        return m_pStaticRes->m_nAppearanceType;
    }
};

struct CHudPanel {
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
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void Refresh(int bArg); // +0x68
};

struct CGuiManager {
    unsigned char m_pad00[0x6c];
    CHudPanel* m_pHud; // +0x6c
};

struct CGameOptions {
    unsigned char m_pad00[0xb0];
    int m_nDifficulty; // +0xb0
};

struct CCampaign {
    unsigned char m_pad00[0x1a0];
    int m_nDifficulty; // +0x1a0

    CPlayerCreature* GetPartyMember(int nIdx, int nType, int nArg3, int nArg4);
    int LoadPlayerPolymorph(CExoString* psName, int nPolymorphRow);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CCampaign* m_pCampaign;     // +0xa0
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager; // +0xb4
    CGameOptions* m_pOptions;   // +0xb8
    inline CCampaign* GetCampaign() { return m_pCampaign; }
    inline CGameOptions* GetOptions() { return m_pOptions; }
};

extern CAppManager* g_pAppManager;

int CCampaign::LoadPlayerPolymorph(CExoString* psName, int nPolymorphRow)
{
    CResStruct resStruct;
    CExoString sSavePath;
    CExoString sDir;
    CVector vSavedPos(0.0f, 0.0f, 0.0f);
    CVector vSavedFacing;
    unsigned int oidSavedArea = g_oidInvalid;

    sDir.Format("SCRATCH:\\%s\\", "INPROGRESS");
    CAliasList* pAlias = g_pExoBase->m_pAliasList;
    sDir = pAlias->ResolveAlias(sDir, 0xffff, 0);
    sSavePath.Format("%s%s", sDir.CStr(), *psName);
    sSavePath = sSavePath + ".sav";

    CResGFF* pGff = new CResGFF();
    if (pGff->ReadGFFFile(sSavePath.CStr()) != 0) {
        if (pGff) {
            delete pGff;
        }
        pGff = new CResGFF(0x809, "SAV ", *psName);
        if (!pGff->m_bLoaded) {
            delete pGff;
            return 0;
        }
    }

    vSavedPos = GetPartyMember(0, 5, 0, 1)->m_vPos;
    vSavedFacing = GetPartyMember(0, 5, 0, 1)->m_vFacing;
    oidSavedArea = GetPartyMember(0, 5, 0, 1)->m_oidArea;
    int nSavedStyle = GetPartyMember(0, 5, 0, 1)->m_nActiveStyle;
    unsigned char bSavedFlag = GetPartyMember(0, 5, 0, 1)->m_bFlag846;

    for (int i = 0; i < g_pAppManager->m_pCampaign->GetPartyMember(0, 5, 0, 1)->GetStyleList()->GetCount(); i++) {
        g_pAppManager->m_pCampaign->GetPartyMember(0, 5, 0, 1)->RemoveStyle(i);
    }

    GetPartyMember(0, 5, 0, 1)->m_nFieldA10 = 0;
    GetPartyMember(0, 5, 0, 1)->ClearEffects();
    GetPartyMember(0, 5, 0, 1)->ResetState(0);

    if (!pGff->GetTopLevelStruct(&resStruct)) {
        return 0;
    }
    if (!GetPartyMember(0, 5, 0, 1)->LoadFromGFF(pGff, &resStruct)) {
        return 0;
    }

    GetPartyMember(0, 5, 0, 1)->SetPosition(&vSavedPos, 1);
    {
        CPlayerCreature* pFacingDst = GetPartyMember(0, 5, 0, 1);
        pFacingDst->SetFacing(vSavedFacing, 1, 0, 360.0f);
    }
    GetPartyMember(0, 5, 0, 1)->SetAreaId(&oidSavedArea);
    GetPartyMember(0, 5, 0, 1)->SetActiveStyle(nSavedStyle);
    GetPartyMember(0, 5, 0, 1)->m_bFlag846 = bSavedFlag;

    if (nPolymorphRow == -1) {
        int nBody = GetPartyMember(0, 5, 0, 1)->GetBody();
        GetPartyMember(0, 5, 0, 1)->SetBody((nBody < 1) ? 1 : nBody);

        int nMind = GetPartyMember(0, 5, 0, 1)->GetMind();
        GetPartyMember(0, 5, 0, 1)->SetMind((nMind < 1) ? 1 : nMind);

        int nSpirit = GetPartyMember(0, 5, 0, 1)->GetSpirit();
        if (nSpirit < 1) nSpirit = 1;
        GetPartyMember(0, 5, 0, 1)->SetSpirit(nSpirit);

        GetPartyMember(0, 5, 0, 1)->SetMaxHealth(GetPartyMember(0, 5, 0, 1)->CalcMaxHealth());
        {
            CPlayerCreature* pSrc = GetPartyMember(0, 5, 0, 1);
            CPlayerCreature* pDst = GetPartyMember(0, 5, 0, 1);
            int nHp = (int)pSrc->m_fHealth;
            pDst->SetHealth((float)nHp, 0);
        }
        GetPartyMember(0, 5, 0, 1)->SetMaxChi(GetPartyMember(0, 5, 0, 1)->CalcMaxChi());
        {
            CPlayerCreature* pSrc = GetPartyMember(0, 5, 0, 1);
            CPlayerCreature* pDst = GetPartyMember(0, 5, 0, 1);
            int nChi = (int)pSrc->m_fChi;
            pDst->SetChi((float)nChi, 0);
        }
        GetPartyMember(0, 5, 0, 1)->SetMaxFocus(GetPartyMember(0, 5, 0, 1)->CalcMaxFocus());
        float fFocus = GetPartyMember(0, 5, 0, 1)->m_fFocus;
        GetPartyMember(0, 5, 0, 1)->SetFocus(fFocus);
    } else {
        C2DA* p2da = new C2DA("polymorph", 0);
        p2da->Load2DArray();

        GetPartyMember(0, 5, 0, 1)->m_nAppearanceOverride = p2da->GetINTEntry(nPolymorphRow, 1);
        GetPartyMember(0, 5, 0, 1)->SetBody(p2da->GetINTEntry(nPolymorphRow, 5));
        GetPartyMember(0, 5, 0, 1)->SetMind(p2da->GetINTEntry(nPolymorphRow, 6));
        GetPartyMember(0, 5, 0, 1)->SetSpirit(p2da->GetINTEntry(nPolymorphRow, 7));

        {
            CPlayerCreature* pPlayer = GetPartyMember(0, 5, 0, 1);
            int nBody = GetPartyMember(0, 5, 0, 1)->GetBody();
            if (nBody < 1) nBody = 1;
            pPlayer->SetMaxHealth((unsigned int)((float)(unsigned int)nBody * 10.0f + 100.0f));
        }
        {
            int nBody = GetPartyMember(0, 5, 0, 1)->GetBody();
            if (nBody < 1) nBody = 1;
            GetPartyMember(0, 5, 0, 1)->SetHealth((float)(unsigned int)nBody * 10.0f + 100.0f, 1);
        }
        {
            CPlayerCreature* pPlayer = GetPartyMember(0, 5, 0, 1);
            int nSpirit = GetPartyMember(0, 5, 0, 1)->GetSpirit();
            if (nSpirit < 1) nSpirit = 1;
            pPlayer->SetMaxChi((unsigned int)((float)(unsigned int)nSpirit * 10.0f + 100.0f));
        }
        {
            int nSpirit = GetPartyMember(0, 5, 0, 1)->GetSpirit();
            if (nSpirit < 1) nSpirit = 1;
            GetPartyMember(0, 5, 0, 1)->SetChi((float)(unsigned int)nSpirit * 10.0f + 100.0f, 1);
        }

        GetPartyMember(0, 5, 0, 1)->SetMaxFocus(0);
        {
            CPlayerCreature* pFocusDst = GetPartyMember(0, 5, 0, 1);
            pFocusDst->SetFocus(0.0f);
        }
        GetPartyMember(0, 5, 0, 1)->m_nField83c = 0;

        int nPrimaryStyle = p2da->GetINTEntry(nPolymorphRow, 3);
        int nSecondaryStyle = p2da->GetINTEntry(nPolymorphRow, 4);

        if (GetPartyMember(0, 5, 0, 1)->GetAppearanceType() == 0x1a && g_pAppManager->GetCampaign()->m_nDifficulty == 3) {
            nPrimaryStyle = 0x6d;
        }
        if (nPrimaryStyle != 0) {
            GetPartyMember(0, 5, 0, 1)->AddStyle(nPrimaryStyle, bSavedFlag);
            GetPartyMember(0, 5, 0, 1)->m_nPrimaryStyle = nPrimaryStyle;
        }

        if (g_pAppManager->GetOptions()->m_nDifficulty == 3) {
            if (GetPartyMember(0, 5, 0, 1)->GetAppearanceTypeOutOfLine() == 0x1a && g_pAppManager->GetCampaign()->m_nDifficulty == 3) {
                int nCount = GetPartyMember(0, 5, 0, 1)->m_nStyleCount;
                for (int j = 0; j < nCount; j++) {
                    GetPartyMember(0, 5, 0, 1)->GetStyleEntry(j)->m_fDamageMult *= 3.0f;
                }
            }
            unsigned int nHp = GetPartyMember(0, 5, 0, 1)->CalcMaxHealth();
            GetPartyMember(0, 5, 0, 1)->SetMaxHealth(nHp * 3);
            nHp = (unsigned int)(int)GetPartyMember(0, 5, 0, 1)->m_fHealth;
            CPlayerCreature* pHpDst = GetPartyMember(0, 5, 0, 1);
            pHpDst->SetHealth((float)(nHp * 3), 0);

            unsigned int nChi = GetPartyMember(0, 5, 0, 1)->CalcMaxChi();
            GetPartyMember(0, 5, 0, 1)->SetMaxChi(nChi * 2);
            nChi = (unsigned int)(int)GetPartyMember(0, 5, 0, 1)->m_fChi;
            CPlayerCreature* pChiDst = GetPartyMember(0, 5, 0, 1);
            pChiDst->SetChi((float)(nHp * 2), 0);
        }

        if (nSecondaryStyle != 0) {
            GetPartyMember(0, 5, 0, 1)->AddStyle(nSecondaryStyle, bSavedFlag);
            GetPartyMember(0, 5, 0, 1)->m_nSecondaryStyle = nSecondaryStyle;
        }

        GetPartyMember(0, 5, 0, 1)->EquipStyle(nPrimaryStyle);
        if (!nPrimaryStyle || !nSecondaryStyle) {
            GetPartyMember(0, 5, 0, 1)->SetDefaultStyle(0);
        }

        int nNameStrRef = p2da->GetINTEntry(nPolymorphRow, 2);
        GetPartyMember(0, 5, 0, 1)->SetFirstName(
            g_pExoBase->GetTlkTable()->GetString(nNameStrRef, 1, 0));

        CExoString sItem;
        CResRef resItem;
        for (int k = 0; k < 4; k++) {
            p2da->m_Table.GetCExoStringEntry(nPolymorphRow, k + 0x11, &sItem);
            resItem = sItem;
            GetPartyMember(0, 5, 0, 1)->GetInventory()->AddItem(&resItem);
        }

        p2da->Unload2DArray();
        delete p2da;
    }

    CGuiManager* pGui = g_pAppManager->m_pGuiManager;
    if (pGui->m_pHud) {
        pGui->m_pHud->Refresh(1);
    }

    CExoString sSoundSet;
    (*g_p2daManager->m_pTables)[3]->GetCExoStringEntryByName(
        GetPartyMember(0, 5, 0, 1)->GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
    GetPartyMember(0, 5, 0, 1)->SetSoundSet(sSoundSet);
    GetPartyMember(0, 5, 0, 1)->LoadSoundSet("");

    if (GetPartyMember(0, 5, 0, 1)->m_pModel) {
        GetPartyMember(0, 5, 0, 1)->UpdateModel();
    }

    if (pGff) {
        delete pGff;
    }

    return 1;
}
