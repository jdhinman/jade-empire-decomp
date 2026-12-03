// Function: je_game_0050fff0
// Address:  0x0050fff0 (1234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:11:04.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fff0
/*
 * Notes:
 * CGameEffect::LoadGameEffect deserializes saved or serialized combat and status effects from a GFF struct (typically inside save-game creature or area effect lists). It reads the 64-bit effect ID (m_nID at +0x00), 16-bit effect type and subtype (+0x08, +0x0A), float duration (+0x0C), SkipOnLoad byte flag (+0xC0), expiry calendar day and time-of-day (+0x10, +0x14), creator object ID (+0x18), spell ID (+0x1C), expose/icon flags (+0x20, +0x24), caster level (+0x2C), and extended Jade Empire effect fields (+0xD4, +0xD8, +0xE0, +0xEC, +0xF0, +0xF4, +0xF8, +0xFC). It then loads four typed parameter arrays from GFF lists: IntList (dynamic count via GetListCount, bounds-checked against 8 entries at +0x38), FloatList (4 floats at +0x58), StringList (6 CExoString entries at +0x68), and ObjectList (4 object IDs at +0xB0). Each setter asserts on out-of-range indices (GameEffect.cpp lines 346, 372, 398, 424). Modders editing saved effects in GFF editors should keep IntList within 8 elements and ensure FloatList (4), StringList (6), and ObjectList (4) contain all expected entries.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, int32_t bFatal);
};

struct CLogHolder {
    uint8_t m_pad[0x08];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId;
    int32_t m_nExtra;
    CResList() : m_nId(-1), m_nExtra(-1) {}
};

struct CResGFF {
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szField);
    uint32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pOut, CResList* pList, uint32_t nIdx);
    uint64_t ReadFieldUINT64(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint64_t nDef);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    uint16_t ReadFieldWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint16_t nDef);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint32_t nDef);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& sDef);
};

struct CGameEffect {
    uint64_t m_nID;
    uint16_t m_nType;
    uint16_t m_nSubType;
    float m_fDuration;
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;
    uint32_t m_nCreator;
    int32_t m_nSpellId;
    int32_t m_bExpose;
    int32_t m_bShowIcon;
    uint32_t m_28;
    int32_t m_nCasterLevel;
    uint32_t m_30;
    uint32_t m_34;
    int32_t m_nParamInteger[8];
    float m_nParamFloat[4];
    CExoString m_sParamString[6];
    uint32_t m_oidParamObjectID[4];
    int32_t m_bSkipOnLoad;
    uint8_t m_pad1[0xd4 - 0xc4];
    int32_t m_d4;
    int32_t m_d8;
    uint32_t m_dc;
    float m_e0;
    uint32_t m_e4;
    uint32_t m_e8;
    int32_t m_ec;
    float m_f0;
    int32_t m_f4;
    int32_t m_f8;
    int32_t m_fc;

    __forceinline void SetInteger(int32_t nIdx, int32_t nVal) {
        if (nIdx < 0 || nIdx >= 8) {
            g_pLogHolder->m_pLog->Assert(0x15a, "GameEffect.cpp", 0);
        }
        m_nParamInteger[nIdx] = nVal;
    }
    __forceinline void SetFloat(int32_t nIdx, float fVal) {
        if (nIdx < 0 || nIdx >= 4) {
            g_pLogHolder->m_pLog->Assert(0x174, "GameEffect.cpp", 0);
        }
        m_nParamFloat[nIdx] = fVal;
    }
    __forceinline void SetString(int32_t nIdx, const CExoString& sVal) {
        if (nIdx < 0 || nIdx >= 6) {
            g_pLogHolder->m_pLog->Assert(0x1a8, "GameEffect.cpp", 0);
        }
        m_sParamString[nIdx] = sVal;
    }
    __forceinline void SetObjectID(int32_t nIdx, uint32_t oidVal) {
        if (nIdx < 0 || nIdx >= 4) {
            g_pLogHolder->m_pLog->Assert(0x18e, "GameEffect.cpp", 0);
        }
        m_oidParamObjectID[nIdx] = oidVal;
    }

    void SetType(uint32_t nType) { m_nType = (uint16_t)nType; }
    void SetSkipOnLoad(int32_t bSkip) { m_bSkipOnLoad = bSkip; }
    void LoadGameEffect(CResGFF* pGFF, CResStruct* pStruct);
};

void CGameEffect::LoadGameEffect(CResGFF* pGFF, CResStruct* pStruct) {
    CResStruct subStruct;
    CResList list;
    CExoString sVal;
    int32_t bSuccess;

    m_nID = pGFF->ReadFieldUINT64(pStruct, "Id", bSuccess, 0);
    SetType(pGFF->ReadFieldWORD(pStruct, "Type", bSuccess, 0));
    m_nSubType = pGFF->ReadFieldWORD(pStruct, "SubType", bSuccess, 0);
    m_fDuration = pGFF->ReadFieldFLOAT(pStruct, "Duration", bSuccess, 0.0f);
    SetSkipOnLoad(pGFF->ReadFieldBYTE(pStruct, "SkipOnLoad", bSuccess, 0));

    uint32_t nDay = pGFF->ReadFieldDWORD(pStruct, "ExpireDay", bSuccess, 0);
    uint32_t nTime = pGFF->ReadFieldDWORD(pStruct, "ExpireTime", bSuccess, 0);
    m_nExpiryCalendarDay = nDay;
    m_nExpiryTimeOfDay = nTime;

    m_nCreator = pGFF->ReadFieldDWORD(pStruct, "CreatorId", bSuccess, 0);
    m_nSpellId = pGFF->ReadFieldINT(pStruct, "SpellId", bSuccess, 0);
    m_bExpose = pGFF->ReadFieldINT(pStruct, "Expose", bSuccess, 0);
    m_bShowIcon = pGFF->ReadFieldINT(pStruct, "ShowIcon", bSuccess, 0);
    m_d8 = pGFF->ReadFieldINT(pStruct, "f1", bSuccess, 0);
    m_d4 = pGFF->ReadFieldINT(pStruct, "f2", bSuccess, 0);
    m_e0 = pGFF->ReadFieldFLOAT(pStruct, "f3", bSuccess, 0.0f);
    m_nCasterLevel = pGFF->ReadFieldINT(pStruct, "CasterLevel", bSuccess, 0);
    m_ec = pGFF->ReadFieldINT(pStruct, "f4", bSuccess, 0);
    m_f0 = pGFF->ReadFieldFLOAT(pStruct, "f5", bSuccess, 0.0f);
    m_f4 = pGFF->ReadFieldINT(pStruct, "f6", bSuccess, 0);
    m_f8 = pGFF->ReadFieldINT(pStruct, "f7", bSuccess, 0);
    m_fc = pGFF->ReadFieldINT(pStruct, "f8", bSuccess, 0);

    pGFF->GetList(&list, pStruct, "IntList");
    for (uint32_t i = 0; i < pGFF->GetListCount(&list); ++i) {
        pGFF->GetListElement(&subStruct, &list, i);
        SetInteger(i, pGFF->ReadFieldINT(&subStruct, "Value", bSuccess, 0));
    }

    pGFF->GetList(&list, pStruct, "FloatList");
    for (uint32_t i = 0; i < 4; ++i) {
        pGFF->GetListElement(&subStruct, &list, i);
        SetFloat(i, pGFF->ReadFieldFLOAT(&subStruct, "Value", bSuccess, 0.0f));
    }

    pGFF->GetList(&list, pStruct, "StringList");
    for (uint32_t i = 0; i < 6; ++i) {
        pGFF->GetListElement(&subStruct, &list, i);
        sVal = pGFF->ReadFieldCExoString(&subStruct, "Value", bSuccess, "");
        SetString(i, sVal);
    }

    pGFF->GetList(&list, pStruct, "ObjectList");
    for (uint32_t i = 0; i < 4; ++i) {
        pGFF->GetListElement(&subStruct, &list, i);
        SetObjectID(i, pGFF->ReadFieldDWORD(&subStruct, "Value", bSuccess, 0));
    }
}
