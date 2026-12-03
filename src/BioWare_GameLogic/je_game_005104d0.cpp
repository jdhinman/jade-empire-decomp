// Function: je_game_005104d0
// Address:  0x005104d0 (1150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:54.058Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005104d0
/*
 * Notes:
 * Purpose: CGameEffect::SaveEffect (sub_005104d0) serializes a gameplay effect instance into a BioWare GFF structure via CResGFF::WriteField* and CResGFF::AddList/AddListElement, omitting default/zero scalar values and empty string entries to keep save-game GFF payloads compact.
 * 
 * Struct Layout (CGameEffect): +0x00 uint64_t m_nID (WriteFieldUINT64); +0x08 uint16_t m_nType and +0x0a uint16_t m_nSubType (WriteFieldWORD); +0x0c float m_fDuration (WriteFieldFLOAT); +0x10 uint32_t m_nExpiryCalendarDay and +0x14 uint32_t m_nExpiryTimeOfDay (hoisted together before branching, matching GetExpiryTime); +0x18 m_oidCreator, +0x1c m_nSpellId, +0x20 uint32_t (WriteFieldDWORD); +0x24 int32_t (WriteFieldINT); +0x2c int32_t m_bExpose (writes literal 1 when non-zero); +0x38 int32_t m_nParamInteger[8] (IntList, 8 entries); +0x58 float m_fParamFloat[4] (FloatList, 4 entries); +0x68 CEffectString m_sParamString[6] (StringList, 6 12-byte string objects); +0xb0 uint32_t m_oidParamObject[4] (ObjectList, 4 entries); +0xc0 uint32_t m_bSkipOnLoad (tested via low byte and written with WriteFieldBYTE); +0xd4/+0xd8/+0xec/+0xf4/+0xfc int32_t (WriteFieldINT); +0xe0/+0xf0 float (WriteFieldFLOAT); +0xf8 uint32_t (WriteFieldDWORD).
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function (this in ecx->ebx, pRes in esi, pStruct in ebp before loops then reloaded from [esp+0x3c] so ebp can hold the induction pointer across all four loops). Local stack frame is 0x18 bytes: 4-byte CResStruct and 8-byte CResList initialized to -1 (0xffffffff), plus a 12-byte CEffectString empty sentinel inside the StringList loop whose destructor installs the /EHsc SEH frame (state 0 across Assert/operator==/WriteFieldCExoString, reset to -1 before destruction). Inline float-write elision reuses dead arg1 slot [esp+0x38] as the x87 fucompp spill slot across all four float checks.
 * 
 * Edge Cases: Each parameter list uses an unsigned loop counter (uint32_t) passed to signed inline accessors (GetInteger/GetFloat/GetString/GetObjectID) that retain signed bounds-check assertions (g_pExoBase->m_pDebug->Assert at source lines 0x14c, 0x167, 0x19b, 0x181) because MSVC 2003 does not eliminate range checks across induction variables. Float comparisons use unordered fucompp with test ah,0x44; jnp so NaN values are still serialized.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResList {
    int32_t m_nId;
    int32_t m_nCount;
    CResList() : m_nId(-1), m_nCount(-1) {}
};

class CEffectString {
public:
    char* m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    CEffectString(const char* szStr);
    ~CEffectString();
    int32_t operator==(const CEffectString& rhs) const;
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CResGFF {
public:
    int32_t WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, const char* szFieldID);
    int32_t WriteFieldWORD(CResStruct* pStruct, uint16_t nValue, const char* szFieldID);
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldID);
    int32_t WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szFieldID);
    int32_t WriteFieldUINT64(CResStruct* pStruct, uint64_t nValue, const char* szFieldID);
    int32_t WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szFieldID);
    int32_t WriteFieldCExoString(CResStruct* pStruct, const CEffectString& sValue, const char* szFieldID);
    int32_t AddList(CResList* pList, CResStruct* pStruct, const char* szFieldID);
    int32_t AddListElement(CResStruct* pStruct, CResList* pList, uint32_t nStructID);

    void WriteFieldFLOAT_Opt(CResStruct* pStruct, float fValue, const char* szFieldID) {
        if (fValue != 0.0f) {
            WriteFieldFLOAT(pStruct, fValue, szFieldID);
        }
    }
};

inline void SaveFloat(CResGFF* pRes, CResStruct* pStruct, float fValue, const char* szFieldID) {
    if (fValue != 0.0f) {
        pRes->WriteFieldFLOAT(pStruct, fValue, szFieldID);
    }
}


class CGameEffect {
public:
    uint64_t m_nID;
    uint16_t m_nType;
    uint16_t m_nSubType;
    float m_fDuration;
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;
    uint32_t m_oidCreator;
    uint32_t m_nSpellId;
    uint32_t m_nField20;
    int32_t m_nField24;
    uint32_t m_pad28;
    int32_t m_bExpose;
    uint32_t m_pad30[2];
    int32_t m_nParamInteger[8];
    float m_fParamFloat[4];
    CEffectString m_sParamString[6];
    uint32_t m_oidParamObject[4];
    uint32_t m_bSkipOnLoad;
    uint32_t m_padC4[4];
    int32_t m_nFieldD4;
    int32_t m_nFieldD8;
    uint32_t m_padDC;
    float m_fFieldE0;
    uint32_t m_padE4[2];
    int32_t m_nFieldEC;
    float m_fFieldF0;
    int32_t m_nFieldF4;
    uint32_t m_nFieldF8;
    int32_t m_nFieldFC;

    int32_t GetInteger(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= 8) {
            g_pExoBase->m_pDebug->Assert(0x14c, "GameEffect.cpp", 0);
        }
        return m_nParamInteger[nIndex];
    }

    float GetFloat(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= 4) {
            g_pExoBase->m_pDebug->Assert(0x167, "GameEffect.cpp", 0);
        }
        return m_fParamFloat[nIndex];
    }

    const CEffectString& GetString(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= 6) {
            g_pExoBase->m_pDebug->Assert(0x19b, "GameEffect.cpp", 0);
        }
        return m_sParamString[nIndex];
    }

    uint32_t GetObjectID(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= 4) {
            g_pExoBase->m_pDebug->Assert(0x181, "GameEffect.cpp", 0);
        }
        return m_oidParamObject[nIndex];
    }

    void sub_005104d0(CResGFF* pRes, CResStruct* pStruct);
};

void CGameEffect::sub_005104d0(CResGFF* pRes, CResStruct* pStruct) {
    CResStruct elemStruct;
    CResList list;

    if (m_nID != 0) {
        pRes->WriteFieldUINT64(pStruct, m_nID, "ID");
    }
    if (m_nType != 0) {
        pRes->WriteFieldWORD(pStruct, m_nType, "Type");
    }
    if (m_nSubType != 0) {
        pRes->WriteFieldWORD(pStruct, m_nSubType, "SubType");
    }
    SaveFloat(pRes, pStruct, m_fDuration, "Duration");
    uint32_t bSkip = m_bSkipOnLoad;
    if ((uint8_t)bSkip != 0) {
        pRes->WriteFieldBYTE(pStruct, (uint8_t)bSkip, "SkipOnLoad");
    }
    uint32_t nExpireDay = m_nExpiryCalendarDay;
    uint32_t nExpireTime = m_nExpiryTimeOfDay;
    if (nExpireDay != 0) {
        pRes->WriteFieldDWORD(pStruct, nExpireDay, "ExpireDay");
    }
    if (nExpireTime != 0) {
        pRes->WriteFieldDWORD(pStruct, nExpireTime, "ExpireTime");
    }
    if (m_oidCreator != 0) {
        pRes->WriteFieldDWORD(pStruct, m_oidCreator, "CreatorId");
    }
    if (m_nSpellId != 0) {
        pRes->WriteFieldDWORD(pStruct, m_nSpellId, "SpellId");
    }
    if (m_nField20 != 0) {
        pRes->WriteFieldDWORD(pStruct, m_nField20, "Field20");
    }
    if (m_nField24 != 0) {
        pRes->WriteFieldINT(pStruct, m_nField24, "Field24");
    }
    if (m_nFieldD8 != 0) {
        pRes->WriteFieldINT(pStruct, m_nFieldD8, "FieldD8");
    }
    if (m_nFieldD4 != 0) {
        pRes->WriteFieldINT(pStruct, m_nFieldD4, "FieldD4");
    }
    SaveFloat(pRes, pStruct, m_fFieldE0, "FieldE0");
    if (m_bExpose != 0) {
        pRes->WriteFieldINT(pStruct, 1, "Expose");
    }
    if (m_nFieldEC != 0) {
        pRes->WriteFieldINT(pStruct, m_nFieldEC, "FieldEC");
    }
    SaveFloat(pRes, pStruct, m_fFieldF0, "FieldF0");
    if (m_nFieldF4 != 0) {
        pRes->WriteFieldINT(pStruct, m_nFieldF4, "FieldF4");
    }
    if (m_nFieldF8 != 0) {
        pRes->WriteFieldDWORD(pStruct, m_nFieldF8, "FieldF8");
    }
    if (m_nFieldFC != 0) {
        pRes->WriteFieldINT(pStruct, m_nFieldFC, "FieldFC");
    }

    pRes->AddList(&list, pStruct, "IntList");
    for (uint32_t i = 0; i < 8; ++i) {
        pRes->AddListElement(&elemStruct, &list, 0);
        int32_t nVal = GetInteger(i);
        if (nVal != 0) {
            pRes->WriteFieldINT(&elemStruct, nVal, "Value");
        }
    }

    pRes->AddList(&list, pStruct, "FloatList");
    for (uint32_t i = 0; i < 4; ++i) {
        pRes->AddListElement(&elemStruct, &list, 0);
        SaveFloat(pRes, &elemStruct, GetFloat(i), "Value");
    }

    pRes->AddList(&list, pStruct, "StringList");
    for (uint32_t i = 0; i < 6; ++i) {
        pRes->AddListElement(&elemStruct, &list, 0);
        CEffectString sEmpty("");
        const CEffectString& sVal = GetString(i);
        if (!(sVal == sEmpty)) {
            pRes->WriteFieldCExoString(&elemStruct, sVal, "Value");
        }
    }

    pRes->AddList(&list, pStruct, "ObjectList");
    for (uint32_t i = 0; i < 4; ++i) {
        pRes->AddListElement(&elemStruct, &list, 0);
        uint32_t oidVal = GetObjectID(i);
        if (oidVal != 0) {
            pRes->WriteFieldDWORD(&elemStruct, oidVal, "Value");
        }
    }
}
