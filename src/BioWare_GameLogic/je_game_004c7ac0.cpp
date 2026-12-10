// Function: je_game_004c7ac0
// Address:  0x004c7ac0 (3207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:54:40.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c7ac0
/*
 * Notes:
 * CCreature::LoadCreature (0x004c7ac0, 3,207 bytes) deserializes a creature instance from a GFF resource structure after delegating base object initialization to CGameObject::LoadObject.
 * 
 * Parameters & Key Offsets:
 * - this (CCreature*): inherits CGameObject (m_idObject at +0x08, m_sTag at +0x20, m_vOrientation at +0x50). Key creature fields include reward data (+0x3a8..+0x3dc, m_sRewardPUpClass at +0x3b8), illumination duration/color (+0x3ec..+0x3fc), movement strafe/speed (+0x450/+0x454), health/chi/focus (+0x470/+0x478/+0x484), appearance/head/mat/givers/overrides/alignment (+0x4c8..+0x4e8), combat AI parameters and action probabilities (+0x4f2..+0x510, m_pCombatAI at +0x620, +0x648..+0x660), persuasion stats Charm/Intimidate/Intuition (+0x708..+0x710), scale (+0x744), saved orientation copies (+0x758/+0x764), neutral behavior/alpha/death (+0x780..+0x794), stat override fields (+0x7b0..+0x7cc), and orientation change flag (+0x7d4).
 * - pRes (CResGFF*): GFF archive reader.
 * - pStruct (CResStruct*): Root creature GFF struct.
 * 
 * Algorithm & Side Effects:
 * 1. Calls CGameObject::LoadObject(pRes, pStruct); returns 0 on failure. Copies m_vOrientation into both saved vector slots (+0x758, +0x764).
 * 2. Reads top-level flags (EnOrientChange, MatOver, UseDefaultDeath, PlotGiver, TravelGiver, PauseType) and optional "Movement" substruct (Speed, Strafe).
 * 3. Requires the "Other" substruct (returns 0 if absent). Reads IlluminationDuration; if > 0.0f loads RGB components, otherwise zeroes m_vIlluminationColor. Loads combat AI settings, aggressiveness, attack pattern, body/head overrides, and either reads "CombatProb" weights or applies defaults (0.4, 0.15, 0.15, 0.2, 0.05, 0.05).
 * 4. Maps the "Size" byte to m_fScale: 1 -> 0.95f, 2 -> 1.05f, 3 -> deterministic hash of m_sTag characters via IntPow(10, i) + 1 producing 0.95f + (nHash % 10) * 0.01f, default -> 1.0f.
 * 5. Requires the "Stats" substruct (returns 0 if absent). Conditionally skips Alignment (load mode 1 for player) and core stats/rewards (load mode 2 for player). Supports both legacy integer (type 5) and float encodings for Chi/Health, and float (type 8) or substruct (type 14) encodings for Focus.
 * 6. If AnimCurrent >= 0, constructs a 0x30-byte CAnimRequest with flag 0x20 and queues it via CAnimSystem::QueueRequest. Calls LoadInventoryAndStyles, then reads reward fields and stat overrides, returning 1.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) emits three SEH states (0 for CAnimRequest, 1-2 for the implicit "" CExoString default and return value of ReadFieldCExoString). Storing the tag character into a local int in the Size==3 loop keeps ebx free for the loop index, matching all 860 instructions with exact 0x5c frame size.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int GetLength() const;
    char operator[](int nIdx) const;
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

    CObjectId(const CObjectId& rhs)
    {
        if (this != &rhs)
        {
            m_nId = rhs.m_nId;
        }
    }
};

struct CResStruct
{
    int m_nStructId;

    CResStruct() : m_nStructId(-1) {}
};

struct CResGFF
{
    unsigned int GetFieldType(CResStruct* pStruct, const char* szField, unsigned int nIndex);
    int GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* szField);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* szField, int* pbSuccess, unsigned char nDefault);
    unsigned short ReadFieldWORD(CResStruct* pStruct, const char* szField, int* pbSuccess, unsigned short nDefault);
    int ReadFieldLONG(CResStruct* pStruct, const char* szField, int* pbSuccess, int nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* szField, int* pbSuccess, int nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int* pbSuccess, float fDefault);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int* pbSuccess, const CExoString& sDefault);
};

struct CAnimRequest
{
    int m_pad00[7];
    unsigned short m_nPad1C;
    unsigned char m_nFlags; // +0x1e
    unsigned char m_nPad1F;
    int m_pad20[4];

    CAnimRequest(int nAnimId, CObjectId idObj, int nPriority);
    ~CAnimRequest();
};

struct CAnimSystem
{
    void QueueRequest(CAnimRequest* pReq);
};

struct CClientModule
{
    int m_pad00[212];
    int m_nLoadMode; // +0x350
};

struct CClientApp
{
    int m_pad00[40];
    CClientModule* m_pModule; // +0xa0
    CClientModule* GetModule() { return m_pModule; }
    int m_padA4[15039];
    CAnimSystem* m_pAnimSys;  // +0xeba0
};

struct CCombatAI
{
    void SetAttackPattern(int nPattern);
};

struct CFocusPool
{
    int m_pad00[16];

    void SetValue(float fVal, int bInit);
    void LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

extern CClientApp* g_pClientApp;
extern int __cdecl IntPow(int nBase, int nExp);

class CGameObject
{
public:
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
    virtual int IsPlayer(); // +0x28

    int m_nPad04;          // +0x04
    CObjectId m_idObject;  // +0x08
    int m_pad0C[5];        // +0x0c..+0x20
    CExoString m_sTag;     // +0x20..+0x2c
    int m_pad2C[9];        // +0x2c..+0x50
    CVector m_vOrientation;// +0x50..+0x5c

    int LoadObject(CResGFF* pRes, CResStruct* pStruct);
};

class CCreature : public CGameObject
{
public:
    int m_pad5C[211];              // +0x05c..+0x3a8
    int m_nRewardXP;               // +0x3a8
    int m_nRewardSilver;           // +0x3ac
    int m_nRewardTreasure;         // +0x3b0
    int m_nPad3B4;                 // +0x3b4
    CExoString m_sRewardPUpClass;  // +0x3b8
    int m_nRewardPUpChance;        // +0x3c4
    int m_nRewardWeight;           // +0x3c8
    int m_nRewardRefresh;          // +0x3cc
    int m_nRewardVictoryAnimation; // +0x3d0
    int m_nRewardVictoryMusic;     // +0x3d4
    int m_nRewardWOver;            // +0x3d8
    int m_nRewardActive;           // +0x3dc
    int m_pad3E0[3];               // +0x3e0..+0x3ec
    float m_fIlluminationDuration; // +0x3ec
    CVector m_vIlluminationColor;  // +0x3f0..+0x3fc
    int m_pad3FC[21];              // +0x3fc..+0x450
    float m_fStrafe;               // +0x450
    float m_fSpeed;                // +0x454
    int m_pad458[6];               // +0x458..+0x470
    float m_fHealth;               // +0x470
    int m_nPad474;                 // +0x474
    float m_fChi;                  // +0x478
    float m_fChiTimer;             // +0x47c
    int m_nPad480;                 // +0x480
    CFocusPool m_focusPool;        // +0x484..+0x4c4
    int m_nPad4C4;                 // +0x4c4
    int m_nMinimumHealth;          // +0x4c8
    int m_nAppearance;             // +0x4cc
    int m_nHeadType;               // +0x4d0
    int m_nMatOver;                // +0x4d4
    int m_bPlotGiver;              // +0x4d8
    int m_bTravelGiver;            // +0x4dc
    int m_nOverrideBody;           // +0x4e0
    int m_nOverrideHead;           // +0x4e4
    int m_nAlignment;              // +0x4e8
    int m_nPad4EC;                 // +0x4ec
    unsigned short m_nPad4F0;      // +0x4f0
    unsigned short m_nCombatTeam;  // +0x4f2
    unsigned short m_nRecoveryTime;// +0x4f4
    unsigned short m_nPad4F6;      // +0x4f6
    unsigned short m_nFavoredMove; // +0x4f8
    unsigned short m_nPad4FA;      // +0x4fa
    float m_fProbAttack;           // +0x4fc
    float m_fProbBlock;            // +0x500
    float m_fProbHeal;             // +0x504
    float m_fProbMove;             // +0x508
    float m_fProbSwitchStyle;      // +0x50c
    float m_fProbIdle;             // +0x510
    int m_pad514[6];               // +0x514..+0x52c
    int m_nAnimCurrent;            // +0x52c
    int m_pad530[4];               // +0x530..+0x540
    int m_nPauseType;              // +0x540
    int m_pad544[55];              // +0x544..+0x620
    CCombatAI* m_pCombatAI;        // +0x620
    int m_pad624[9];               // +0x624..+0x648
    int m_bObtainPowerUp;          // +0x648
    int m_bUseDefaultStyleAI;      // +0x64c
    unsigned short m_nCombatTemplate; // +0x650
    unsigned short m_nPad652;      // +0x652
    int m_pad654[3];               // +0x654..+0x660
    int m_bDisableCombatAI;        // +0x660
    int m_pad664[41];              // +0x664..+0x708
    int m_nCharm;                  // +0x708
    int m_nIntimidate;             // +0x70c
    int m_nIntuition;              // +0x710
    int m_pad714[12];              // +0x714..+0x744
    float m_fScale;                // +0x744
    int m_pad748[4];               // +0x748..+0x758
    CVector m_vSavedPos1;          // +0x758..+0x764
    CVector m_vSavedPos2;          // +0x764..+0x770
    int m_pad770[4];               // +0x770..+0x780
    int m_nNeutralBehavior;        // +0x780
    int m_pad784[3];               // +0x784..+0x790
    float m_fDestAlpha;            // +0x790
    int m_nUseDefaultDeath;        // +0x794
    int m_pad798[6];               // +0x798..+0x7b0
    int m_nBHealthOver;            // +0x7b0
    int m_nNHealthOver;            // +0x7b4
    int m_nBChiOver;               // +0x7b8
    int m_nNChiOver;               // +0x7bc
    int m_nBFocusOver;             // +0x7c0
    int m_nNFocusOver;             // +0x7c4
    int m_nBDrunkOver;             // +0x7c8
    int m_nNDrunkOver;             // +0x7cc
    int m_nPad7D0;                 // +0x7d0
    int m_nEnOrientChange;         // +0x7d4

    void SetAggressiveness(unsigned short nVal);
    void LoadCombatStats(CResGFF* pRes, CResStruct* pStruct);
    void LoadInventoryAndStyles(CResGFF* pRes, CResStruct* pStruct);
    int LoadCreature(CResGFF* pRes, CResStruct* pStruct);
};

int CCreature::LoadCreature(CResGFF* pRes, CResStruct* pStruct)
{
    if (!LoadObject(pRes, pStruct))
    {
        return 0;
    }

    m_vSavedPos1 = m_vOrientation;
    m_vSavedPos2 = m_vOrientation;

    int bSuccess;
    CResStruct sMovement;
    CResStruct sStats;
    CResStruct sOther;
    CResStruct sCombatProb;

    m_nEnOrientChange = pRes->ReadFieldINT(pStruct, "EnOrientChange", &bSuccess, 1);
    m_nMatOver = pRes->ReadFieldINT(pStruct, "MatOver", &bSuccess, 0);
    m_nUseDefaultDeath = pRes->ReadFieldINT(pStruct, "UseDefaultDeath", &bSuccess, 1);
    m_bPlotGiver = pRes->ReadFieldBYTE(pStruct, "PlotGiver", &bSuccess, 0);
    m_bTravelGiver = pRes->ReadFieldBYTE(pStruct, "TravelGiver", &bSuccess, 0);
    m_nPauseType = pRes->ReadFieldINT(pStruct, "PauseType", &bSuccess, 1);

    if (pRes->GetStructFromStruct(&sMovement, pStruct, "Movement"))
    {
        m_fSpeed = pRes->ReadFieldFLOAT(&sMovement, "Speed", &bSuccess, 0.0f);
        m_fStrafe = pRes->ReadFieldFLOAT(&sMovement, "Strafe", &bSuccess, 0.0f);
    }

    if (!pRes->GetStructFromStruct(&sOther, pStruct, "Other"))
    {
        return 0;
    }

    m_fIlluminationDuration = pRes->ReadFieldFLOAT(&sOther, "IlluminationDuration", &bSuccess, 0.0f);
    if (m_fIlluminationDuration > 0.0f)
    {
        m_vIlluminationColor.m_fX = pRes->ReadFieldFLOAT(&sOther, "IlluminationR", &bSuccess, 0.0f);
        m_vIlluminationColor.m_fY = pRes->ReadFieldFLOAT(&sOther, "IlluminationG", &bSuccess, 0.0f);
        m_vIlluminationColor.m_fZ = pRes->ReadFieldFLOAT(&sOther, "IlluminationB", &bSuccess, 0.0f);
    }
    else
    {
        m_vIlluminationColor = CVector(0.0f, 0.0f, 0.0f);
    }

    SetAggressiveness(pRes->ReadFieldWORD(&sOther, "Aggressiveness", &bSuccess, 0));
    m_bUseDefaultStyleAI = pRes->ReadFieldBYTE(&sOther, "UseDefaultStyleAI", &bSuccess, 0);
    m_nCombatTemplate = pRes->ReadFieldWORD(&sOther, "CombatTemplate", &bSuccess, 0);
    m_nCombatTeam = pRes->ReadFieldWORD(&sOther, "CombatTeam", &bSuccess, 0);
    m_nRecoveryTime = pRes->ReadFieldWORD(&sOther, "RecoveryTime", &bSuccess, 0);
    m_nFavoredMove = pRes->ReadFieldWORD(&sOther, "FavoredMove", &bSuccess, 0);
    m_bObtainPowerUp = pRes->ReadFieldBYTE(&sOther, "ObtainPowerUp", &bSuccess, 0);
    m_nNeutralBehavior = pRes->ReadFieldINT(&sOther, "NeutralBehavior", &bSuccess, 0);
    m_fDestAlpha = pRes->ReadFieldFLOAT(&sOther, "DestAlpha", &bSuccess, 1.0f);
    m_bDisableCombatAI = pRes->ReadFieldBYTE(&sOther, "DisableCombatAI", &bSuccess, 0);
    m_pCombatAI->SetAttackPattern(pRes->ReadFieldINT(&sOther, "AttackPattern", &bSuccess, 0));

    m_nOverrideBody = pRes->ReadFieldINT(pStruct, "OverrideBody", &bSuccess, 0);
    m_nOverrideHead = pRes->ReadFieldINT(pStruct, "OverrideHead", &bSuccess, 0);

    if (!pRes->GetStructFromStruct(&sCombatProb, &sOther, "CombatProb"))
    {
        m_fProbAttack = 0.4f;
        m_fProbBlock = 0.15f;
        m_fProbHeal = 0.15f;
        m_fProbMove = 0.2f;
        m_fProbSwitchStyle = 0.05f;
        m_fProbIdle = 0.05f;
    }
    else
    {
        m_fProbAttack = pRes->ReadFieldFLOAT(&sCombatProb, "Attack", &bSuccess, 0.4f);
        m_fProbBlock = pRes->ReadFieldFLOAT(&sCombatProb, "Block", &bSuccess, 0.15f);
        m_fProbHeal = pRes->ReadFieldFLOAT(&sCombatProb, "Heal", &bSuccess, 0.15f);
        m_fProbMove = pRes->ReadFieldFLOAT(&sCombatProb, "Move", &bSuccess, 0.2f);
        m_fProbSwitchStyle = pRes->ReadFieldFLOAT(&sCombatProb, "SwitchStyle", &bSuccess, 0.05f);
        m_fProbIdle = pRes->ReadFieldFLOAT(&sCombatProb, "Idle", &bSuccess, 0.05f);
    }

    {
    unsigned char nSize = pRes->ReadFieldBYTE(&sOther, "Size", &bSuccess, 0);
    unsigned int nHash = 0;
    switch (nSize)
    {
    case 1:
        m_fScale = 0.95f;
        break;
    case 2:
        m_fScale = 1.05f;
        break;
    case 3:
    {
        for (int i = 0; i < m_sTag.GetLength(); ++i)
        {
            int nChar = m_sTag[i];
            nHash += (IntPow(10, i) + 1) * nChar;
        }
        m_fScale = 0.95f + (float)(nHash % 10) * 0.01f;
        break;
    }
    default:
        m_fScale = 1.0f;
        break;
    }
    }

    if (!pRes->GetStructFromStruct(&sStats, pStruct, "Stats"))
    {
        return 0;
    }

    if (!IsPlayer() || g_pClientApp->GetModule()->m_nLoadMode != 1)
    {
        m_nAlignment = pRes->ReadFieldINT(&sStats, "Alignment", &bSuccess, 0x7f);
    }

    if (!IsPlayer() || g_pClientApp->GetModule()->m_nLoadMode != 2)
    {
        if (pRes->GetFieldType(&sStats, "Chi", 0) == 5)
        {
            m_fChi = (float)pRes->ReadFieldINT(&sStats, "Chi", &bSuccess, 10);
        }
        else
        {
            m_fChi = pRes->ReadFieldFLOAT(&sStats, "Chi", &bSuccess, 10.0f);
        }

        if (pRes->GetFieldType(&sStats, "Health", 0) == 5)
        {
            m_fHealth = (float)pRes->ReadFieldINT(&sStats, "Health", &bSuccess, 10);
        }
        else
        {
            m_fHealth = pRes->ReadFieldFLOAT(&sStats, "Health", &bSuccess, 10.0f);
        }

        unsigned int nFocusType = pRes->GetFieldType(&sStats, "Focus", 0);
        if (nFocusType == 8)
        {
            float fFocus = pRes->ReadFieldFLOAT(&sStats, "Focus", &bSuccess, 0.0f);
            m_focusPool.SetValue(fFocus, 1);
        }
        else if (nFocusType == 14)
        {
            CResStruct sFocus;
            pRes->GetStructFromStruct(&sFocus, &sStats, "Focus");
            m_focusPool.LoadFromGFF(pRes, &sFocus);
        }

        m_fChiTimer = 0.0f;
        m_nCharm = pRes->ReadFieldINT(&sStats, "Charm", &bSuccess, 0);
        m_nIntimidate = pRes->ReadFieldINT(&sStats, "Intimidate", &bSuccess, 0);
        m_nIntuition = pRes->ReadFieldINT(&sStats, "Intuition", &bSuccess, 0);
        m_nMinimumHealth = pRes->ReadFieldINT(&sStats, "MinimumHealth", &bSuccess, 0);
        m_nAppearance = pRes->ReadFieldINT(&sStats, "Appearance", &bSuccess, -1);
        m_nHeadType = pRes->ReadFieldINT(&sStats, "HeadType", &bSuccess, -1);
        LoadCombatStats(pRes, &sStats);
    }

    int nAnimCurrent = pRes->ReadFieldLONG(pStruct, "AnimCurrent", &bSuccess, -1);
    if (nAnimCurrent >= 0)
    {
        m_nAnimCurrent = nAnimCurrent;
        CAnimSystem* pAnimSys = g_pClientApp->m_pAnimSys;
        CAnimRequest animReq(nAnimCurrent, m_idObject, 3);
        animReq.m_nFlags |= 0x20;
        pAnimSys->QueueRequest(&animReq);
    }

    LoadInventoryAndStyles(pRes, pStruct);

    if (!IsPlayer() || g_pClientApp->GetModule()->m_nLoadMode != 2)
    {
        m_nRewardXP = pRes->ReadFieldINT(&sStats, "RRewardXP", &bSuccess, 0);
        m_nRewardSilver = pRes->ReadFieldINT(&sStats, "RRewardSilver", &bSuccess, 0);
        m_nRewardTreasure = pRes->ReadFieldINT(&sStats, "RRewardTreasure", &bSuccess, 0);
        m_nRewardPUpChance = pRes->ReadFieldINT(&sStats, "RRewardPUpChance", &bSuccess, 0);
        m_sRewardPUpClass = pRes->ReadFieldCExoString(&sStats, "RRewardPUpClass", &bSuccess, "");
        m_nRewardWeight = pRes->ReadFieldINT(&sStats, "RRewardWeight", &bSuccess, 1);
        m_nRewardRefresh = pRes->ReadFieldINT(&sStats, "RRewardRefresh", &bSuccess, 1);
        m_nRewardVictoryAnimation = pRes->ReadFieldINT(&sStats, "RRewardVictoryAnimation", &bSuccess, -2);
        m_nRewardVictoryMusic = pRes->ReadFieldINT(&sStats, "RRewardVictoryMusic", &bSuccess, -2);
        m_nRewardWOver = pRes->ReadFieldINT(&sStats, "RRewardWOver", &bSuccess, 0);
        m_nRewardActive = pRes->ReadFieldINT(&sStats, "RRewardActive", &bSuccess, 0);

        m_nBHealthOver = pRes->ReadFieldLONG(pStruct, "BHealthOver", &bSuccess, 0);
        m_nNHealthOver = pRes->ReadFieldLONG(pStruct, "NHealthOver", &bSuccess, 0);
        m_nBChiOver = pRes->ReadFieldLONG(pStruct, "BChiOver", &bSuccess, 0);
        m_nNChiOver = pRes->ReadFieldLONG(pStruct, "NChiOver", &bSuccess, 0);
        m_nBFocusOver = pRes->ReadFieldLONG(pStruct, "BFocusOver", &bSuccess, 0);
        m_nNFocusOver = pRes->ReadFieldLONG(pStruct, "NFocusOver", &bSuccess, 0);
        m_nBDrunkOver = pRes->ReadFieldLONG(pStruct, "BDrunkOver", &bSuccess, 0);
        m_nNDrunkOver = pRes->ReadFieldLONG(pStruct, "NDrunkOver", &bSuccess, 0);
    }

    return 1;
}
