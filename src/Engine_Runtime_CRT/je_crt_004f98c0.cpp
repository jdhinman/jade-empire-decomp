// Function: je_crt_004f98c0
// Address:  0x004f98c0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:43:58.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f98c0
/*
 * Notes:
 * This derived object GFF serialization method saves instance state into a CResStruct via CResGFF. It first calls its base class Save(pGFF, pStruct) and aborts immediately returning 0 if base serialization fails. Otherwise, it writes up to three optional delta-compressed fields so default values are omitted from saved GFF files: (1) m_sName1D0 at offset +0x1d0 via WriteFieldCExoString when it differs from an empty CExoString; (2) m_fVal1CC at offset +0x1cc via WriteFieldFLOAT when it differs from the global default float value; and (3) the low byte of m_bFlag1C8 at offset +0x1c8 via WriteFieldBYTE when non-zero. Returns 1 on completion. Modders inspecting savegame or blueprint GFFs should note that missing fields imply these default values.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szStr);
    ~CExoString();
    int32_t operator==(const CExoString& rhs) const;
};

struct CResStruct;

struct CResGFF {
    int32_t WriteFieldCExoString(CResStruct* pStruct, CExoString* pVal, const char* szField);
    int32_t WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szField);
    int32_t WriteFieldBYTE(CResStruct* pStruct, uint8_t nVal, const char* szField);
};

extern float g_fDefaultVal;

struct CBaseObj {
    int32_t Save(CResGFF* pGFF, CResStruct* pStruct);
};

struct CDerivedObj : public CBaseObj {
    char m_pad0[0x1c8];
    int32_t m_bFlag1C8;
    float m_fVal1CC;
    CExoString m_sName1D0;

    int32_t SaveDerived(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CDerivedObj::SaveDerived(CResGFF* pGFF, CResStruct* pStruct) {
    if (!Save(pGFF, pStruct)) {
        return 0;
    }
    {
        CExoString sEmpty("");
        if (!(m_sName1D0 == sEmpty)) {
            pGFF->WriteFieldCExoString(pStruct, &m_sName1D0, "FieldStr");
        }
    }
    float fVal = m_fVal1CC;
    if (fVal != g_fDefaultVal) {
        pGFF->WriteFieldFLOAT(pStruct, fVal, "FieldFlt");
    }
    int32_t nFlag = m_bFlag1C8;
    if ((nFlag & 0xff) != 0) {
        pGFF->WriteFieldBYTE(pStruct, (uint8_t)nFlag, "FieldByte");
    }
    return 1;
}
