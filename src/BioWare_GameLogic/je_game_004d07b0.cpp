// Function: je_game_004d07b0
// Address:  0x004d07b0 (1765 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:47:23.744Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d07b0
/*
 * Notes:
 * Implements CNWSCreature::SetAppearance(int32_t nAppearance, int32_t nSubAppearance) in Jade Empire: Special Edition, responsible for switching a creature model appearance while preserving visual scales and rebuilding its bone/animation bindings. Validates that nAppearance >= 0 and that the creature visual and primary visual part (slot 0xff) exist. Saves the current scale (+0x570) and part scales for slots 0xff and 0xfe, assigns m_4cc and m_4d0, applies the appearance ResRef to slot 0xfe, and synchronizes appearance metadata through m_524 and its sub-object. Rebuilds the 0x64-byte combat animation controller (+0x37c), clears and repopulates the sorted bone ID array (+0x388) via qsort, and reads creature appearance attributes from the appearance 2DA table (storing flags/indices at +0x394, +0x380, +0x560, +0x55c, +0x558, and string label at +0x564). Reapplies creature position (+0x44), orientation (+0x50), animation hooks (+0x374, +0x378), weapon state (+0x588), saved scale (+0x190/+0x570), and part scales. Triggers mode-dependent effects based on m_4b4 (cases 0..2), then kicks both visual parts (0xff and 0xfe) through an idle animation advance of 0.001f seconds so the new skeleton pose takes effect immediately. Modders adding custom creature appearances should ensure matching 2DA rows and valid 0xff/0xfe model slots.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void* __cdecl malloc(uint32_t n);
extern "C" void __cdecl free(void* p);
extern "C" void __cdecl qsort(void* base, uint32_t num, uint32_t width, int (__cdecl *cmp)(const void*, const void*));
extern int __cdecl CompareBoneIds(const void* a, const void* b);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const char* sz);
};

struct CResRef {
    uint32_t m_data[4];
    CResRef(const char* sz);
};

struct CLogSink {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint8_t m_pad[8];
    CLogSink* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CIntArray {
    int32_t* m_pData;
    int32_t m_nLen;
    int32_t m_nCap;

    __forceinline void Allocate(int32_t nNewCap) {
        int32_t* pNew = (nNewCap > 0) ? (int32_t*)malloc(nNewCap * 4) : 0;
        int32_t* pOld = m_pData;
        int32_t nCopy = (nNewCap < m_nLen) ? nNewCap : m_nLen;
        m_nCap = nNewCap;
        m_pData = pNew;
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            free(pOld);
        }
    }
    __forceinline void Clear() {
        Allocate(0);
        m_nLen = 0;
    }
};

struct CVisualPart {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Advance(float fDt);
    virtual void PlayAnim(const char* szAnim, float fSpeed, int32_t nFlags, int32_t a, float fBlend, int32_t b);
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void* RegisterAnim(const char* a, const char* b, void* pOwner, float fVal, int32_t nFlag);
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void Pada0();
    virtual void Pada4();
    virtual void Pada8();
    virtual void Padac();
    virtual void Padb0();
    virtual void Padb4();
    virtual void Padb8();
    virtual void Padbc();
    virtual void Padc0();
    virtual void Padc4();
    virtual void Padc8();
    virtual void Padcc();
    virtual void Padd0();
    virtual void Padd4();
    virtual void Padd8();
    virtual void Paddc();
    virtual void Pade0();
    virtual void Pade4();
    virtual void Pade8();
    virtual void Padec();
    virtual void Padf0();
    virtual void Padf4();
    virtual void Padf8();
    virtual void Padfc();
    virtual void Pad100();
    virtual void Pad104();
    virtual void Pad108();
    virtual void Pad10c();
    virtual void Pad110();
    virtual void Pad114();
    virtual void Pad118();
    virtual void Pad11c();
    virtual void Pad120();
    virtual void Pad124();
    virtual void Pad128();
    virtual void Pad12c();
    virtual void Pad130();
    virtual void Pad134();
    virtual void Pad138();
    virtual void Pad13c();
    virtual void Pad140();
    virtual void Pad144();
    virtual void Pad148();
    virtual void Pad14c();
    virtual void Pad150();
    virtual void Pad154();
    virtual void Pad158();
    virtual void Pad15c();
    virtual void Pad160();
    virtual void Pad164();
    virtual void Pad168();
    virtual void Pad16c();
    virtual void Pad170();
    virtual void Pad174();
    virtual void Pad178();
    virtual void Pad17c();
    virtual void Pad180();
    virtual void Pad184();
    virtual void Pad188();
    virtual void CollectBones(const char* szPrefix, CIntArray* pOut);
    virtual void Pad190();
    virtual void Pad194();
    virtual void Pad198();
    virtual void Pad19c();
    virtual void Pad1a0();
    virtual void Pad1a4();
    virtual void Pad1a8();
    virtual void Pad1ac();
    virtual void Pad1b0();
    virtual void Pad1b4();
    virtual void Pad1b8();
    virtual void Pad1bc();
    virtual void Pad1c0();
    virtual void Pad1c4();
    virtual void Pad1c8();
    virtual void Pad1cc();
    virtual void Pad1d0();
    virtual void Pad1d4();
    virtual void SetScale(float fScale, int32_t bFlag);
    virtual float GetScale();
};

struct CVisual {
    virtual void Pad00();
    virtual void Pad04();
    virtual void SetFlags(int32_t nFlags);
    virtual CVisualPart* GetPart(int32_t nPartId);
};

struct CCreatureStats {
    uint8_t m_pad[0x1c8];
    int32_t m_1c8;
};

struct CCombatAnim {
    uint8_t m_data[0x64 - 4];
    CCombatAnim(void* pOwner, int32_t nInfo);
    virtual ~CCombatAnim();
};

struct CSubInfo {
    void Func3(int32_t v);
    void Func4(int32_t v);
};

struct CAppearanceInfo {
    CSubInfo* m_pSub;
    int32_t m_4;
    uint8_t m_pad[0x54 - 8];
    int32_t m_54;
    int32_t GetInfo() { return m_54; }

    void Func1(int32_t v);
    void Func2(int32_t v);
    void Func5(int32_t v);
    void PostSync(int32_t v);
};

struct C2DA {
    int32_t GetIntEntry(int32_t nRow, const CExoString* pCol, int32_t* pOut);
};

struct CRules {
    C2DA* GetAppearance2DA();
};

struct CRulesHolder {
    CRules* m_pRules;
};

extern CRulesHolder* g_pRulesHolder;

struct CWeaponCtrl {
    void SetFlag(int32_t nFlag);
};

struct CNWSCreature {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void SetPosition(void* pPos, int32_t bFlag);
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9c();
    virtual void Pada0();
    virtual void Pada4();
    virtual void Pada8();
    virtual void Padac();
    virtual void Padb0();
    virtual void Padb4();
    virtual void Padb8();
    virtual void Padbc();
    virtual void Padc0();
    virtual void Padc4();
    virtual void Padc8();
    virtual CVisual* GetVisual();
    virtual void Padd0();
    virtual void Padd4();
    virtual void Padd8();
    virtual void Paddc();
    virtual void Pade0();
    virtual void Pade4();
    virtual void Pade8();
    virtual void Padec();
    virtual void Padf0();
    virtual void Padf4();
    virtual void Padf8();
    virtual void Padfc();
    virtual void Pad100();
    virtual void Pad104();
    virtual void SetVisualResRef(const CResRef* pRef, int32_t nSlot);

    uint8_t m_pad0[0x44 - 8];
    int32_t m_44;
    uint8_t m_pad1[0x50 - 0x48];
    int32_t m_50;
    uint8_t m_pad2[0x190 - 0x54];
    double m_190;
    uint8_t m_pad3[0x358 - 0x198];
    CWeaponCtrl* m_358;
    uint8_t m_pad4[0x374 - 0x35c];
    void* m_374;
    void* m_378;
    CCombatAnim* m_37c;
    int32_t m_380;
    int32_t m_384;
    CIntArray m_388;
    int32_t m_394;
    uint8_t m_pad5[0x3e0 - 0x398];
    int32_t m_3e0;
    uint8_t m_pad6[0x4b4 - 0x3e4];
    int32_t m_4b4;
    uint8_t m_pad7[0x4cc - 0x4b8];
    int32_t m_4cc;
    int32_t m_4d0;
    uint8_t m_pad8[0x520 - 0x4d4];
    CVisual* m_520;
    CAppearanceInfo* m_524;
    CAppearanceInfo* GetAppearanceInfo() { return m_524; }
    uint8_t m_pad9[0x558 - 0x528];
    int32_t m_558;
    int32_t m_55c;
    int32_t m_560;
    CExoString m_564;
    float m_570;
    uint8_t m_pad10[0x588 - 0x574];
    int32_t m_588;

    int32_t GetBaseId();
    int32_t GetHelperA(int32_t v);
    int32_t GetHelperB();
    CCreatureStats* GetStats();
    void EnableSomething(int32_t v);
    void SetOrientation(void* pOrient);
    void UpdateVisuals();
    void UpdateWeapon();
    void PostUpdate1();
    void PostUpdate2();
    void PostUpdate3(int32_t v);
    void ApplyEffect(int32_t a, int32_t b, int32_t c, float d);

    void SetAppearance(int32_t nAppearance, int32_t nSubAppearance);
};

void CNWSCreature::SetAppearance(int32_t nAppearance, int32_t nSubAppearance) {
    if (nAppearance < 0) return;
    if (GetVisual() == 0) return;
    if (GetVisual()->GetPart(0xff) == 0) return;

    m_3e0 = GetBaseId();
    float fSavedScale = m_570;
    float fScaleA = GetVisual()->GetPart(0xff)->GetScale();
    float fScaleB = fScaleA;
    if (GetVisual()->GetPart(0xfe) != 0) {
        fScaleB = GetVisual()->GetPart(0xfe)->GetScale();
    }

    m_4cc = nAppearance;
    m_4d0 = nSubAppearance;
    {
        CResRef ref("app");
        SetVisualResRef(&ref, 0xfe);
    }

    { CAppearanceInfo* p = m_524; p->Func1(GetBaseId()); }
    { CAppearanceInfo* p = m_524; p->Func2(GetHelperA(0)); }
    { CAppearanceInfo* p = m_524; p->m_pSub->Func3(GetHelperB()); }
    { CAppearanceInfo* p = m_524; p->m_pSub->Func4(GetHelperB()); }
    { CAppearanceInfo* p = m_524; p->Func5(GetBaseId()); }

    if (GetVisual() == 0) {
        g_pLogHolder->m_pLog->LogError(0x5e4, "creature.cpp", "No visual");
    }
    if (GetStats() == 0) {
        g_pLogHolder->m_pLog->LogError(0x5e5, "creature.cpp", "No stats");
    }
    CVisual* pVis = GetVisual();
    int32_t nFlags = GetStats()->m_1c8;
    pVis->SetFlags(nFlags);

    if (m_37c != 0) {
        delete m_37c;
    }
    m_37c = new CCombatAnim(this, GetAppearanceInfo()->GetInfo());

    m_388.Clear();

    CVisualPart* pPart = m_520->GetPart(0xff);
    pPart->CollectBones("bone", &m_388);
    qsort(m_388.m_pData, m_388.m_nLen, 4, CompareBoneIds);

    C2DA* p2DA = g_pRulesHolder->m_pRules->GetAppearance2DA();
    {
        CExoString col("c1");
        int32_t nRow = m_524->m_4;
        p2DA->GetIntEntry(nRow, &col, &m_394);
    }
    if (m_394 != 0) {
        EnableSomething(0);
    }
    {
        CExoString col("c2");
        int32_t nRow = m_524->m_4;
        p2DA->GetIntEntry(nRow, &col, &m_380);
    }
    int32_t bHasField;
    {
        CExoString col("c3");
        int32_t nRow = m_524->m_4;
        bHasField = p2DA->GetIntEntry(nRow, &col, &m_560);
    }
    if (bHasField != 0) {
        m_560 = 0;
        m_55c = 0;
        m_558 = 0;
        m_564 = "def";
    } else {
        {
            CExoString col("c4");
            int32_t nRow = m_524->m_4;
            p2DA->GetIntEntry(nRow, &col, &m_55c);
        }
        {
            CExoString col("c5");
            int32_t nRow = m_524->m_4;
            p2DA->GetIntEntry(nRow, &col, &m_558);
        }
        m_564 = "alt";
    }

    SetPosition(&m_44, 1);
    SetOrientation(&m_50);
    UpdateVisuals();

    if (m_374 == 0) {
        m_374 = GetVisual()->GetPart(0xff)->RegisterAnim("a", "b", this, 10.0f, 1);
    }
    if (m_378 == 0) {
        m_378 = GetVisual()->GetPart(0xff)->RegisterAnim("c", "d", this, 10.0f, 1);
    }
    if (m_588 != 0) {
        UpdateWeapon();
        m_358->SetFlag(0);
    }

    m_190 = (double)fSavedScale;
    m_570 = fSavedScale;
    GetVisual()->GetPart(0xff)->SetScale(fScaleA, 1);
    if (GetVisual()->GetPart(0xfe) != 0) {
        GetVisual()->GetPart(0xfe)->SetScale(fScaleB, 1);
    }

    PostUpdate1();
    PostUpdate2();
    PostUpdate3(1);
    ApplyEffect(5, 0, -1, 2.0f);

    switch (m_4b4) {
        case 0:
            ApplyEffect(0x16, 0, -1, 2.0f);
            break;
        case 1:
            ApplyEffect(0x13, 0, -1, 2.0f);
            ApplyEffect(0x14, 0, -1, 2.0f);
            ApplyEffect(0x15, 0, -1, 2.0f);
            break;
        case 2:
            ApplyEffect(0x17, 0, -1, 2.0f);
            break;
    }

    { CAppearanceInfo* p = m_524; p->PostSync(GetBaseId()); }

    CVisualPart* pMain = m_520->GetPart(0xff);
    if (pMain != 0) {
        pMain->PlayAnim("idle", 1.0f, 3, 0, -1.0f, 0);
        pMain->Advance(0.001f);
        pMain->PlayAnim(0, 1.0f, 0, 0, -1.0f, 0);
    }
    CVisualPart* pSub = m_520->GetPart(0xfe);
    if (pSub != 0) {
        pSub->PlayAnim("idle", 1.0f, 3, 0, -1.0f, 0);
        pSub->Advance(0.001f);
        pSub->PlayAnim(0, 1.0f, 0, 0, -1.0f, 0);
    }
}
