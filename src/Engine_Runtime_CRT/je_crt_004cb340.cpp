// Function: je_crt_004cb340
// Address:  0x004cb340 (2194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:25:38.138Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cb340
/*
 * Notes:
 * Subsystem & Purpose: CCreature::Save (VA 0x004cb340, 2,194 bytes, 679 instructions, Engine_Runtime_CRT.cpp / BioWare creature serialization) serializes a CCreature instance into a BioWare GFF struct for savegame persistence and area transitions. It exits active special states (flags 9 or 8 when +0x74c != 0), clears object bit 0x8, delegates base serialization to the parent SaveActorToGFF method (0x004d8840), and writes Movement, Stats, Other, and CombatProb GFF substructs plus creature reward overrides (RRewardXP..RRewardVictoryMusic) and vital overrides (BHealthOver..NDrunkOver), invoking SaveStyles (0x00456550) and virtual sub-object Save at +0x520 (vtable +0x10).
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall with CCreature* this in ECX (preserved in ESI), CResGFF* pGFF at [esp+0x4] (in EDI), and CResStruct* pStruct at [esp+0x8] (in EBX), callee-cleaned via ret 0x8 with a 0x20-byte local frame for four CResStruct handles (sMovement, sStats, sOther, sCombatProb) and temporary CExoString. Returns int (1 on success, 0 if base save or any AddStruct fails).
 * 
 * Key Struct Layouts & Callees: CCreature fields span +0x04..+0x7d4, including m_pAISubsystem (volatile pointer at +0x520, virtual Save at vtable +0x10), m_nAnimCurrent (+0x52c), m_pCombatController (+0x620 -> AttackPattern), m_StateFlags (+0x678, HasFlag at 0x0058b910), m_fScalePreset (+0x744, mapping 0.95f->1, 1.05f->2, other!=1.0f->3 for GFF Size), combat probability floats (+0x4fc..+0x510), reward fields (+0x3a8..+0x3d8), and vital override pairs (+0x7b0..+0x7cc). Uses CResGFF WriteField* (0x00652490/00652510/00652650/00652710) and default-eliding helpers.
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: Returns 0 early if SaveActorToGFF or any AddStruct (Movement, Stats, Other, CombatProb) fails; skips default-valued fields to keep save GFFs compact. Under cl.exe 13.10 (/O2 /Ob2 /Oi /Oy /GS /EHsc), qualifying m_pAISubsystem at +0x520 as CAISubsystem* volatile prevents CSE from hoisting mov ecx,[esi+0x520] before the null check, emitting the exact cmp DWORD PTR [esi+0x520],0x0; je; mov ecx,DWORD PTR [esi+0x520] sequence at L522..L524 and matching all 679/679 instructions (2,194 bytes, stack_delta=0).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* sText);
    ~CExoString();
};

struct CResStruct {
    int m_nID;

    CResStruct() : m_nID(-1) {}
};

class CResGFF {
public:
    int AddStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* sLabel, unsigned int nStructId);
    int WriteFieldBYTE(CResStruct* pStruct, unsigned char nValue, const char* sLabel);
    int WriteFieldWORD(CResStruct* pStruct, unsigned short nValue, const char* sLabel);
    int WriteFieldDWORD(CResStruct* pStruct, unsigned int nValue, const char* sLabel);
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* sLabel);
    int WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* sLabel);

    int WriteFieldFLOATDefault(CResStruct* pStruct, float fValue, const char* sLabel, float fDefault);
    int WriteFieldDWORDDefault(CResStruct* pStruct, unsigned int nValue, const char* sLabel, unsigned int nDefault);
    int WriteFieldINTDefault(CResStruct* pStruct, int nValue, const char* sLabel, int nDefault);
    int WriteFieldCExoStringDefault(CResStruct* pStruct, const CExoString& sValue, const char* sLabel, const CExoString& sDefault);

    void WriteFieldINTIfNonZero(CResStruct* pStruct, int nValue, const char* sLabel) {
        if (nValue != 0) {
            WriteFieldINT(pStruct, nValue, sLabel);
        }
    }

    void WriteFieldBYTEIfNonZero(CResStruct* pStruct, unsigned char nValue, const char* sLabel) {
        if (nValue != 0) {
            WriteFieldBYTE(pStruct, nValue, sLabel);
        }
    }

    void WriteFieldWORDIfNonZero(CResStruct* pStruct, unsigned short nValue, const char* sLabel) {
        if (nValue != 0) {
            WriteFieldWORD(pStruct, nValue, sLabel);
        }
    }

    void WriteFieldFLOATIfNotDefault(CResStruct* pStruct, float fValue, const char* sLabel, float fDefault) {
        if (fValue != fDefault) {
            WriteFieldFLOAT(pStruct, fValue, sLabel);
        }
    }
};

class CStateFlagSet {
public:
    int HasFlag(int nFlag);
};

class CFocusStats {
public:
    void SaveToGFF(CResGFF* pGFF, CResStruct* pStruct);
};

class CCombatController {
public:
    unsigned char m_pad00[0x108];
    int m_nAttackPattern; // +0x108
};

class CAISubsystem {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void SaveToGFF(CResGFF* pGFF, CResStruct* pStruct); // +0x10
};

enum ECreatureScalePreset {
    SCALE_SMALL  = 0x3f733333,
    SCALE_NORMAL = 0x3f800000,
    SCALE_LARGE  = 0x3f866666
};

class CActor {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8C();
    virtual void Pad90();
    virtual void Pad94();
    virtual void Pad98();
    virtual void Pad9C();
    virtual void PadA0();
    virtual void PadA4();
    virtual void PadA8();
    virtual void PadAC();
    virtual void OnExitSpecialState(int nParam); // +0xB0

    unsigned int m_nObjectFlags; // +0x004

    int SaveActorToGFF(CResGFF* pGFF, CResStruct* pStruct);
};

class CCreature : public CActor {
public:
    unsigned char m_pad008[0x3a0];
    int m_nRewardXP;                   // +0x3A8
    int m_nRewardSilver;               // +0x3AC
    int m_nRewardTreasure;             // +0x3B0
    int m_pad3B4;                      // +0x3B4
    CExoString m_sRewardPUpClass;      // +0x3B8..+0x3C3
    int m_nRewardPUpChance;            // +0x3C4
    int m_nRewardWeight;               // +0x3C8
    int m_nRewardRefresh;              // +0x3CC
    int m_nRewardVictoryAnimation;     // +0x3D0
    int m_nRewardVictoryMusic;         // +0x3D4
    int m_nRewardWOver;                // +0x3D8
    int m_nRewardActive;               // +0x3DC
    unsigned char m_pad3E0[0x0C];
    float m_fIlluminationDuration;     // +0x3EC
    float m_fIlluminationR;            // +0x3F0
    float m_fIlluminationG;            // +0x3F4
    float m_fIlluminationB;            // +0x3F8
    unsigned char m_pad3FC[0x54];
    float m_fStrafe;                   // +0x450
    float m_fSpeed;                    // +0x454
    unsigned char m_pad458[0x18];
    float m_fHealth;                   // +0x470
    int m_pad474;                      // +0x474
    float m_fChi;                      // +0x478
    unsigned char m_pad47C[0x08];
    CFocusStats m_FocusStats;          // +0x484
    unsigned char m_pad485[0x43];
    int m_nMinimumHealth;              // +0x4C8
    int m_nAppearance;                 // +0x4CC
    int m_nHeadType;                   // +0x4D0
    int m_nMatOver;                    // +0x4D4
    unsigned char m_bPlotGiver;        // +0x4D8
    unsigned char m_pad4D9[0x03];
    unsigned char m_bTravelGiver;      // +0x4DC
    unsigned char m_pad4DD[0x03];
    int m_nOverrideBody;               // +0x4E0
    int m_nOverrideHead;               // +0x4E4
    int m_nAlignment;                  // +0x4E8
    int m_pad4EC;                      // +0x4EC
    unsigned short m_wAggressiveness;  // +0x4F0
    unsigned short m_wCombatTeam;      // +0x4F2
    unsigned short m_wRecoveryTime;    // +0x4F4
    unsigned short m_pad4F6;           // +0x4F6
    unsigned short m_wFavoredMove;     // +0x4F8
    unsigned short m_pad4FA;           // +0x4FA
    float m_fProbAttack;               // +0x4FC
    float m_fProbBlock;                // +0x500
    float m_fProbHeal;                 // +0x504
    float m_fProbMove;                 // +0x508
    float m_fProbSwitchStyle;          // +0x50C
    float m_fProbIdle;                 // +0x510
    unsigned char m_pad514[0x0C];
    CAISubsystem* volatile m_pAISubsystem; // +0x520
    CAISubsystem* GetAISubsystem() { return m_pAISubsystem; }
    unsigned char m_pad524[0x08];
    unsigned int m_nAnimCurrent;       // +0x52C
    unsigned int GetAnimCurrent() const { return m_nAnimCurrent; }
    unsigned char m_pad530[0x10];
    int m_nPauseType;                  // +0x540
    unsigned char m_pad544[0xDC];
    CCombatController* m_pCombatController; // +0x620
    unsigned char m_pad624[0x24];
    unsigned char m_bObtainPowerUp;    // +0x648
    unsigned char m_pad649[0x03];
    unsigned char m_bUseDefaultStyleAI;// +0x64C
    unsigned char m_pad64D[0x03];
    unsigned short m_wCombatTemplate;  // +0x650
    unsigned char m_pad652[0x0E];
    unsigned char m_bDisableCombatAI;  // +0x660
    unsigned char m_pad661[0x17];
    CStateFlagSet m_StateFlags;        // +0x678
    unsigned char m_pad679[0x8F];
    int m_nCharm;                      // +0x708
    int m_nIntimidate;                 // +0x70C
    int m_nIntuition;                  // +0x710
    unsigned char m_pad714[0x30];
    float m_fScalePreset;       // +0x744
    int m_pad748;                      // +0x748
    int m_nField74C;                   // +0x74C
    unsigned char m_pad750[0x30];
    int m_nNeutralBehavior;            // +0x780
    unsigned char m_pad784[0x0C];
    float m_fDestAlpha;                // +0x790
    int m_nUseDefaultDeath;            // +0x794
    unsigned char m_pad798[0x18];
    unsigned int m_bHealthOver;        // +0x7B0
    unsigned int m_nHealthOver;        // +0x7B4
    unsigned int m_bChiOver;           // +0x7B8
    unsigned int m_nChiOver;           // +0x7BC
    unsigned int m_bFocusOver;         // +0x7C0
    unsigned int m_nFocusOver;         // +0x7C4
    unsigned int m_bDrunkOver;         // +0x7C8
    unsigned int m_nDrunkOver;         // +0x7CC
    int m_pad7D0;                      // +0x7D0
    int m_nEnOrientChange;             // +0x7D4

    void SaveStylesToGFF(CResGFF* pGFF, CResStruct* pStruct);
    int SaveCreatureToGFF(CResGFF* pGFF, CResStruct* pStruct);
};

int CCreature::SaveCreatureToGFF(CResGFF* pGFF, CResStruct* pStruct)
{
    if ((m_StateFlags.HasFlag(9) || m_StateFlags.HasFlag(8)) && m_nField74C != 0) {
        OnExitSpecialState(0);
    }

    m_nObjectFlags &= ~8;

    if (!SaveActorToGFF(pGFF, pStruct)) {
        return 0;
    }

    CResStruct sMovement;
    CResStruct sStats;
    CResStruct sOther;
    CResStruct sCombatProb;

    if (m_nEnOrientChange != 1) {
        pGFF->WriteFieldINT(pStruct, m_nEnOrientChange, "EnOrientChange");
    }
    if (m_nMatOver != 0) {
        pGFF->WriteFieldINT(pStruct, m_nMatOver, "MatOver");
    }
    if (m_nUseDefaultDeath != 1) {
        pGFF->WriteFieldINT(pStruct, m_nUseDefaultDeath, "UseDefaultDeath");
    }
    pGFF->WriteFieldBYTEIfNonZero(pStruct, m_bPlotGiver, "PlotGiver");
    pGFF->WriteFieldBYTEIfNonZero(pStruct, m_bTravelGiver, "TravelGiver");
    if (m_nPauseType != 1) {
        pGFF->WriteFieldINT(pStruct, m_nPauseType, "PauseType");
    }
    if (m_nOverrideBody != 0) {
        pGFF->WriteFieldINT(pStruct, m_nOverrideBody, "OverrideBody");
    }
    if (m_nOverrideHead != 0) {
        pGFF->WriteFieldINT(pStruct, m_nOverrideHead, "OverrideHead");
    }

    if (!pGFF->AddStruct(&sMovement, pStruct, "Movement", 0)) {
        return 0;
    }

    pGFF->WriteFieldFLOATIfNotDefault(&sMovement, m_fSpeed, "Speed", 0.0f);
    pGFF->WriteFieldFLOATIfNotDefault(&sMovement, m_fStrafe, "Strafe", 0.0f);

    if (!pGFF->AddStruct(&sStats, pStruct, "Stats", 0)) {
        return 0;
    }

    pGFF->WriteFieldFLOATIfNotDefault(&sStats, m_fChi, "Chi", 10.0f);
    pGFF->WriteFieldFLOATIfNotDefault(&sStats, m_fHealth, "Health", 10.0f);

    if (m_nCharm != 0) {
        pGFF->WriteFieldINT(&sStats, m_nCharm, "Charm");
    }
    if (m_nIntimidate != 0) {
        pGFF->WriteFieldINT(&sStats, m_nIntimidate, "Intimidate");
    }
    if (m_nIntuition != 0) {
        pGFF->WriteFieldINT(&sStats, m_nIntuition, "Intuition");
    }
    if (m_nMinimumHealth != 0) {
        pGFF->WriteFieldINT(&sStats, m_nMinimumHealth, "MinimumHealth");
    }
    if (m_nAlignment != 0x7f) {
        pGFF->WriteFieldINT(&sStats, m_nAlignment, "Alignment");
    }

    CResStruct sFocus;
    pGFF->AddStruct(&sFocus, &sStats, "Focus", 0);
    m_FocusStats.SaveToGFF(pGFF, &sFocus);

    if (m_nAppearance >= 0 && m_nAppearance != -1) {
        pGFF->WriteFieldINT(&sStats, m_nAppearance, "Appearance");
    }
    if (m_nHeadType >= 0 && m_nHeadType != -1) {
        pGFF->WriteFieldINT(&sStats, m_nHeadType, "HeadType");
    }

    SaveStylesToGFF(pGFF, &sStats);

    if (!pGFF->AddStruct(&sOther, pStruct, "Other", 0)) {
        return 0;
    }

    pGFF->WriteFieldBYTEIfNonZero(&sOther, m_bUseDefaultStyleAI, "UseDefaultStyleAI");
    pGFF->WriteFieldWORDIfNonZero(&sOther, m_wCombatTemplate, "CombatTemplate");
    pGFF->WriteFieldWORDIfNonZero(&sOther, m_wAggressiveness, "Aggressiveness");
    pGFF->WriteFieldWORDIfNonZero(&sOther, m_wCombatTeam, "CombatTeam");
    pGFF->WriteFieldWORDIfNonZero(&sOther, m_wRecoveryTime, "RecoveryTime");
    pGFF->WriteFieldWORDIfNonZero(&sOther, m_wFavoredMove, "FavoredMove");
    pGFF->WriteFieldBYTEIfNonZero(&sOther, m_bObtainPowerUp, "ObtainPowerUp");
    if (m_nNeutralBehavior != 0) {
        pGFF->WriteFieldINT(&sOther, m_nNeutralBehavior, "NeutralBehavior");
    }
    pGFF->WriteFieldFLOATDefault(&sOther, m_fDestAlpha, "DestAlpha", 1.0f);
    pGFF->WriteFieldBYTEIfNonZero(&sOther, m_bDisableCombatAI, "DisableCombatAI");

    if (m_fIlluminationDuration > 0.0f) {
        pGFF->WriteFieldFLOATDefault(&sOther, m_fIlluminationDuration, "IlluminationDuration", 0.0f);
        pGFF->WriteFieldFLOATDefault(&sOther, m_fIlluminationR, "IlluminationR", 0.0f);
        pGFF->WriteFieldFLOATDefault(&sOther, m_fIlluminationG, "IlluminationG", 0.0f);
        pGFF->WriteFieldFLOATDefault(&sOther, m_fIlluminationB, "IlluminationB", 0.0f);
    }

    CCombatController* pCtrl = m_pCombatController;
    if (pCtrl->m_nAttackPattern != 0) {
        pGFF->WriteFieldINT(&sOther, pCtrl->m_nAttackPattern, "AttackPattern");
    }

    if (m_fScalePreset != 1.0f) {
        int nSize;
        if (m_fScalePreset == 1.05f) {
            nSize = 2;
        } else if (m_fScalePreset == 0.95f) {
            nSize = 1;
        } else {
            nSize = 3;
        }
        pGFF->WriteFieldBYTE(&sOther, (unsigned char)nSize, "Size");
    }

    if (!pGFF->AddStruct(&sCombatProb, &sOther, "CombatProb", 0)) {
        return 0;
    }

    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbAttack, "Attack", 0.4f);
    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbBlock, "Block", 0.15f);
    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbHeal, "Heal", 0.15f);
    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbMove, "Move", 0.2f);
    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbSwitchStyle, "SwitchStyle", 0.05f);
    pGFF->WriteFieldFLOATDefault(&sCombatProb, m_fProbIdle, "Idle", 0.05f);

    pGFF->WriteFieldDWORDDefault(pStruct, GetAnimCurrent(), "AnimCurrent", 0xFFFFFFFF);

    if (GetAISubsystem()) {
        GetAISubsystem()->SaveToGFF(pGFF, pStruct);
    }

    pGFF->WriteFieldINTDefault(pStruct, m_nRewardXP, "RRewardXP", 0);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardSilver, "RRewardSilver", 0);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardTreasure, "RRewardTreasure", 0);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardPUpChance, "RRewardPUpChance", 0);
    {
        CExoString sEmpty("");
        pGFF->WriteFieldCExoStringDefault(pStruct, m_sRewardPUpClass, "RRewardPUpClass", sEmpty);
    }
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardWeight, "RRewardWeight", 1);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardRefresh, "RRewardRefresh", 1);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardWOver, "RRewardWOver", 0);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardActive, "RRewardActive", 0);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardVictoryAnimation, "RRewardVictoryAnimation", -2);
    pGFF->WriteFieldINTDefault(pStruct, m_nRewardVictoryMusic, "RRewardVictoryMusic", -2);

    pGFF->WriteFieldDWORDDefault(pStruct, m_bHealthOver, "BHealthOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_nHealthOver, "NHealthOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_bChiOver, "BChiOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_nChiOver, "NChiOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_bFocusOver, "BFocusOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_nFocusOver, "NFocusOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_bDrunkOver, "BDrunkOver", 0);
    pGFF->WriteFieldDWORDDefault(pStruct, m_nDrunkOver, "NDrunkOver", 0);

    return 1;
}
