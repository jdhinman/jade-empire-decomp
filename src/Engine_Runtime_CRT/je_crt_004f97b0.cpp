// Function: je_crt_004f97b0
// Address:  0x004f97b0 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:08:15.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f97b0
/*
 * Notes:
 * GFF deserialization method for a derived game/entity subclass. It initializes a local bSuccess flag to 1 and first calls CBase::Load(pGFF, pStruct); if base loading fails, it returns 0 immediately. Otherwise it reads three GFF fields from pStruct: a CExoString stored at +0x1d0 (using a default string via ReadFieldCExoString), a float stored at +0x1cc (defaulting to -1.0f via ReadFieldFLOAT), and an unsigned byte zero-extended into an int32_t at +0x1c8 (defaulting to 0 via ReadFieldBYTE), before returning 1. Modders inspecting GFF blueprint/save structures for this class can use these exact offsets and default values.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CResStruct;

struct CResGFF {
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, const CExoString& sDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, float fDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t* pbSuccess, uint8_t nDefault);
};

struct CBase {
    int32_t Load(CResGFF* pGFF, CResStruct* pStruct);
};

struct CDerived : public CBase {
    char m_pad0[0x1c8];
    int32_t m_n1C8;
    float m_f1CC;
    CExoString m_s1D0;

    int32_t Load(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CDerived::Load(CResGFF* pGFF, CResStruct* pStruct) {
    int32_t bSuccess = 1;
    if (!CBase::Load(pGFF, pStruct)) {
        return 0;
    }
    {
        CExoString sDef("");
        m_s1D0 = pGFF->ReadFieldCExoString(pStruct, "Field1", &bSuccess, sDef);
    }
    m_f1CC = pGFF->ReadFieldFLOAT(pStruct, "Field2", &bSuccess, -1.0f);
    m_n1C8 = pGFF->ReadFieldBYTE(pStruct, "Field3", &bSuccess, 0);
    return 1;
}
