// Function: je_ui_0046bf60
// Address:  0x0046bf60 (1931 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:55:43.678Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046bf60
/*
 * Notes:
 * CStyleInstance::SaveToGFF (0x0046bf60, 1,931 bytes) serializes a combat style instance into a GFF resource structure using delta/default-elision encoding so that fields matching their default values are omitted from the saved archive.
 * 
 * Parameters & Key Offsets:
 * - this (CStyleInstance*): 0xc0-byte style state record containing m_nStyleId (+0x00), m_nStyleSchool (+0x04), m_nStyleLevel (+0x05), m_nStyleAdvanceInfo (+0x08), m_nStyleLevelInfo (+0x10, 64-bit bitfield), 14 float combat modifiers (+0x18..+0x4c: Health/Chi/Focus/Drunk Mod, Health/Chi/Focus/Drunk/Effect Opp, Health/Chi/Focus/Drunk/Effect Blk), visual/impact effect IDs and attachment node string (+0x50..+0x60), speed/heal/chi cost/time/channeling floats (+0x64..+0x74), talk-table NameRef/DescRef (+0x78/+0x7c), IconRef (+0x80), Duration (+0x8c), primary and secondary weapon counts and resref strings (+0x90..+0xaf), unconditional multipliers DurationMult/RangeMult/AOEMult (+0xb0..+0xb8), and m_bFillByChoices (+0xbc).
 * - pRes (CResGFF*): Target GFF writer.
 * - pStruct (CResStruct*): Destination GFF struct representing this style entry.
 * 
 * Algorithm & Side Effects:
 * Initializes an integer accumulator bSuccess to 1 and bitwise-ANDs the result of 40 sequential GFF field writes:
 * - 36 conditional writes via inline CResGFF::WriteField*IfNotDefault helpers that return 1 immediately when the value matches its default (0 for most ints/bytes/u64/TimeSpentInStyle, 1 for StyleLevel, 1.0f for all multiplier floats, -1 for VisualEffect/ImpactEffect, "Root" for VisualEffectNode, and "" for IconRef/WeaponRef/SecWeaponRef).
 * - 4 unconditional writes at the end: DurationMult, RangeMult, AOEMult, and FirstLoad (always written as 0 to mark the style as already initialized on subsequent loads).
 * Returns the accumulated bSuccess flag (1 if all writes succeeded, 0 otherwise).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc) inlines every WriteField*IfNotDefault helper, spilling byte and float parameters into the dead pStruct argument slot [esp+0x3c] and creating four SEH unwind states (0..3) for the implicit CExoString default temporaries across two 12-byte stack slots ([esp+0x10] for the first three and [esp+0x1c] for SecWeaponRef).
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    ~CExoString();
    int operator==(const CExoString& rhs) const;
};

struct CResStruct
{
    int m_nStructId;
};

struct CResGFF
{
    int WriteFieldBYTE(CResStruct* pStruct, unsigned char nVal, const char* szLabel);
    int WriteFieldDWORD(CResStruct* pStruct, unsigned int nVal, const char* szLabel);
    int WriteFieldINT(CResStruct* pStruct, int nVal, const char* szLabel);
    int WriteFieldDWORD64(CResStruct* pStruct, unsigned __int64 nVal, const char* szLabel);
    int WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szLabel);
    int WriteFieldCExoString(CResStruct* pStruct, const CExoString& sVal, const char* szLabel);

    int WriteFieldBYTEIfNotDefault(CResStruct* pStruct, unsigned char nVal, const char* szLabel, unsigned char nDefault)
    {
        if (nVal == nDefault) return 1;
        return WriteFieldBYTE(pStruct, nVal, szLabel);
    }
    int WriteFieldDWORDIfNotDefault(CResStruct* pStruct, unsigned int nVal, const char* szLabel, unsigned int nDefault)
    {
        if (nVal == nDefault) return 1;
        return WriteFieldDWORD(pStruct, nVal, szLabel);
    }
    int WriteFieldINTIfNotDefault(CResStruct* pStruct, int nVal, const char* szLabel, int nDefault)
    {
        if (nVal == nDefault) return 1;
        return WriteFieldINT(pStruct, nVal, szLabel);
    }
    int WriteFieldDWORD64IfNotDefault(CResStruct* pStruct, unsigned __int64 nVal, const char* szLabel, unsigned __int64 nDefault)
    {
        if (nVal == nDefault) return 1;
        return WriteFieldDWORD64(pStruct, nVal, szLabel);
    }
    int WriteFieldFLOATIfNotDefault(CResStruct* pStruct, float fVal, const char* szLabel, float fDefault)
    {
        if (fVal == fDefault) return 1;
        return WriteFieldFLOAT(pStruct, fVal, szLabel);
    }
    int WriteFieldCExoStringIfNotDefault(CResStruct* pStruct, const CExoString& sVal, const char* szLabel, const CExoString& sDefault)
    {
        if (sVal == sDefault) return 1;
        return WriteFieldCExoString(pStruct, sVal, szLabel);
    }
};

class CStyleInstance
{
public:
    unsigned int m_nStyleId;          // +0x00
    unsigned char m_nStyleSchool;     // +0x04
    unsigned char m_nStyleLevel;      // +0x05
    unsigned short m_nPad06;          // +0x06
    unsigned int m_nStyleAdvanceInfo; // +0x08
    unsigned int m_nPad0C;            // +0x0c
    unsigned __int64 m_nStyleLevelInfo; // +0x10
    float m_fStyleHealthMod;          // +0x18
    float m_fStyleChiMod;             // +0x1c
    float m_fStyleFocusMod;           // +0x20
    float m_fStyleDrunkMod;           // +0x24
    float m_fStyleHealthOpp;          // +0x28
    float m_fStyleChiOpp;             // +0x2c
    float m_fStyleFocusOpp;           // +0x30
    float m_fStyleDrunkOpp;           // +0x34
    float m_fStyleEffectOpp;          // +0x38
    float m_fStyleHealthBlk;          // +0x3c
    float m_fStyleChiBlk;             // +0x40
    float m_fStyleFocusBlk;           // +0x44
    float m_fStyleDrunkBlk;           // +0x48
    float m_fStyleEffectBlk;          // +0x4c
    int m_nVisualEffect;              // +0x50
    CExoString m_sVisualEffectNode;   // +0x54
    int m_nImpactEffect;              // +0x60
    float m_fSpeedMult;               // +0x64
    float m_fHealSpeed;               // +0x68
    float m_fChiHealCost;             // +0x6c
    float m_fTimeSpentInStyle;        // +0x70
    float m_fChiChMult;               // +0x74
    int m_nNameRef;                   // +0x78
    int m_nDescRef;                   // +0x7c
    CExoString m_sIconRef;            // +0x80
    int m_nDuration;                  // +0x8c
    int m_nWeaponCount;               // +0x90
    CExoString m_sWeaponRef;          // +0x94
    int m_nSecWeaponCount;            // +0xa0
    CExoString m_sSecWeaponRef;       // +0xa4
    float m_fDurationMult;            // +0xb0
    float m_fRangeMult;               // +0xb4
    float m_fAOEMult;                 // +0xb8
    unsigned char m_bFillByChoices;   // +0xbc

    int SaveToGFF(CResGFF* pRes, CResStruct* pStruct);
};

int CStyleInstance::SaveToGFF(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess = 1;
    bSuccess &= pRes->WriteFieldDWORDIfNotDefault(pStruct, m_nStyleId, "StyleId", 0);
    bSuccess &= pRes->WriteFieldBYTEIfNotDefault(pStruct, m_nStyleSchool, "StyleSchool", 0);
    bSuccess &= pRes->WriteFieldBYTEIfNotDefault(pStruct, m_nStyleLevel, "StyleLevel", 1);
    bSuccess &= pRes->WriteFieldDWORDIfNotDefault(pStruct, m_nStyleAdvanceInfo, "StyleAdvanceInfo", 0);
    bSuccess &= pRes->WriteFieldDWORD64IfNotDefault(pStruct, m_nStyleLevelInfo, "StyleLevelInfo", 0);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleHealthMod, "StyleHealthMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleChiMod, "StyleChiMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleFocusMod, "StyleFocusMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleDrunkMod, "StyleDrunkMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleHealthOpp, "StyleHealthOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleChiOpp, "StyleChiOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleFocusOpp, "StyleFocusOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleDrunkOpp, "StyleDrunkOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleEffectOpp, "StyleEffectOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleHealthBlk, "StyleHealthBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleChiBlk, "StyleChiBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleFocusBlk, "StyleFocusBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleDrunkBlk, "StyleDrunkBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fStyleEffectBlk, "StyleEffectBlk", 1.0f);
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nVisualEffect, "VisualEffect", -1);
    bSuccess &= pRes->WriteFieldCExoStringIfNotDefault(pStruct, m_sVisualEffectNode, "VisualEffectNode", "Root");
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nImpactEffect, "ImpactEffect", -1);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fSpeedMult, "SpeedMult", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fHealSpeed, "HealSpeed", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fChiHealCost, "ChiHealCost", 1.0f);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fChiChMult, "ChiChMult", 1.0f);
    bSuccess &= pRes->WriteFieldBYTEIfNotDefault(pStruct, m_bFillByChoices, "FillByChoices", 0);
    bSuccess &= pRes->WriteFieldFLOATIfNotDefault(pStruct, m_fTimeSpentInStyle, "TimeSpentInStyle", 0.0f);
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nNameRef, "NameRef", 0);
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nDescRef, "DescRef", 0);
    bSuccess &= pRes->WriteFieldCExoStringIfNotDefault(pStruct, m_sIconRef, "IconRef", "");
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nDuration, "Duration", 0);
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nWeaponCount, "WeaponCount", 0);
    bSuccess &= pRes->WriteFieldCExoStringIfNotDefault(pStruct, m_sWeaponRef, "WeaponRef", "");
    bSuccess &= pRes->WriteFieldINTIfNotDefault(pStruct, m_nSecWeaponCount, "SecWeaponCount", 0);
    bSuccess &= pRes->WriteFieldCExoStringIfNotDefault(pStruct, m_sSecWeaponRef, "SecWeaponRef", "");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fDurationMult, "DurationMult");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fRangeMult, "RangeMult");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fAOEMult, "AOEMult");
    bSuccess &= pRes->WriteFieldINT(pStruct, 0, "FirstLoad");
    return bSuccess;
}
