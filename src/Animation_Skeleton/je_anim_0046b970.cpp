// Function: je_anim_0046b970
// Address:  0x0046b970 (1507 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T21:34:06.504Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b970
/*
 * Notes:
 * CAnimEntry::Load deserializes an animation or skeleton entry definition from a GFF resource struct into a CAnimEntry instance. It reads the base identifier DWORD at offset 0x0, two flag bytes at offsets 0x4 and 0x5 (clamping the byte at 0x5 to a minimum of 1), a DWORD at 0x8, and a 64-bit mask at 0x10. It then loads fifteen floating-point tuning/blend weights into offsets 0x18 through 0x4c and 0x64, all defaulting to 1.0f, followed by integer identifiers at 0x50 and 0x60 (defaulting to -1) and an associated CExoString at 0x54. For the float parameter at offset 0x68, it inspects the GFF field type via GetFieldType and supports both INT (type 5, converted via fild) and FLOAT encodings, clamping the result upward to a positive lower bound. Similarly, the integer flag at offset 0xbc accepts either INT (type 5) or BYTE GFF fields. The function concludes by loading additional floats (0x6c, 0x74, 0x70), integers (0x78, 0x7c, 0x8c, 0x90, 0xa0, 0xc0), three more CExoString fields (0x80, 0x94, 0xa4), and three preserve-default float fields at 0xb0, 0xb4, and 0xb8, returning 1.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef __int64 int64_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CResStruct {};

struct CResGFF {
    int32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDef);
    int64_t ReadFieldDWORD64(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int64_t nDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& sDef);
    int32_t GetFieldType(CResStruct* pStruct, const char* szField, int32_t nFlag);
};

struct CAnimEntry {
    int32_t m_n00;
    uint8_t m_b04;
    uint8_t m_b05;
    uint8_t m_pad06[2];
    int32_t m_n08;
    int32_t m_n0c;
    int64_t m_n10;
    float m_f18;
    float m_f1c;
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    float m_f40;
    float m_f44;
    float m_f48;
    float m_f4c;
    int32_t m_n50;
    CExoString m_s54;
    int32_t m_n60;
    float m_f64;
    float m_f68;
    float m_f6c;
    float m_f70;
    float m_f74;
    int32_t m_n78;
    int32_t m_n7c;
    CExoString m_s80;
    int32_t m_n8c;
    int32_t m_n90;
    CExoString m_s94;
    int32_t m_na0;
    CExoString m_sa4;
    float m_fb0;
    float m_fb4;
    float m_fb8;
    int32_t m_nbc;
    int32_t m_nc0;

    int32_t Load(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CAnimEntry::Load(CResGFF* pGFF, CResStruct* pStruct) {
    int32_t bSuccess;

    m_n00 = pGFF->ReadFieldDWORD(pStruct, "f0", bSuccess, 0);
    m_b04 = pGFF->ReadFieldBYTE(pStruct, "f1", bSuccess, 0);
    m_b05 = pGFF->ReadFieldBYTE(pStruct, "f2", bSuccess, 1);
    if (m_b05 < 1) {
        m_b05 = 1;
    }
    m_n08 = pGFF->ReadFieldDWORD(pStruct, "f3", bSuccess, 0);
    m_n10 = pGFF->ReadFieldDWORD64(pStruct, "f4", bSuccess, 0);

    m_f18 = pGFF->ReadFieldFLOAT(pStruct, "f5", bSuccess, 1.0f);
    m_f1c = pGFF->ReadFieldFLOAT(pStruct, "f6", bSuccess, 1.0f);
    m_f20 = pGFF->ReadFieldFLOAT(pStruct, "f7", bSuccess, 1.0f);
    m_f24 = pGFF->ReadFieldFLOAT(pStruct, "f8", bSuccess, 1.0f);
    m_f28 = pGFF->ReadFieldFLOAT(pStruct, "f9", bSuccess, 1.0f);
    m_f2c = pGFF->ReadFieldFLOAT(pStruct, "f10", bSuccess, 1.0f);
    m_f30 = pGFF->ReadFieldFLOAT(pStruct, "f11", bSuccess, 1.0f);
    m_f34 = pGFF->ReadFieldFLOAT(pStruct, "f12", bSuccess, 1.0f);
    m_f38 = pGFF->ReadFieldFLOAT(pStruct, "f13", bSuccess, 1.0f);
    m_f3c = pGFF->ReadFieldFLOAT(pStruct, "f14", bSuccess, 1.0f);
    m_f40 = pGFF->ReadFieldFLOAT(pStruct, "f15", bSuccess, 1.0f);
    m_f44 = pGFF->ReadFieldFLOAT(pStruct, "f16", bSuccess, 1.0f);
    m_f48 = pGFF->ReadFieldFLOAT(pStruct, "f17", bSuccess, 1.0f);
    m_f4c = pGFF->ReadFieldFLOAT(pStruct, "f18", bSuccess, 1.0f);
    m_f64 = pGFF->ReadFieldFLOAT(pStruct, "f19", bSuccess, 1.0f);

    m_n50 = pGFF->ReadFieldINT(pStruct, "f20", bSuccess, -1);
    {
        CExoString sDef("");
        m_s54 = pGFF->ReadFieldCExoString(pStruct, "f21", bSuccess, sDef);
    }
    m_n60 = pGFF->ReadFieldINT(pStruct, "f22", bSuccess, -1);

    if (pGFF->GetFieldType(pStruct, "f23", 0) == 5) {
        m_f68 = (float)pGFF->ReadFieldINT(pStruct, "f23", bSuccess, 1);
    } else {
        m_f68 = pGFF->ReadFieldFLOAT(pStruct, "f23", bSuccess, 1.0f);
    }
    m_f68 = (0.001f > m_f68) ? 0.001f : m_f68;

    m_f6c = pGFF->ReadFieldFLOAT(pStruct, "f24", bSuccess, 1.0f);
    m_f74 = pGFF->ReadFieldFLOAT(pStruct, "f25", bSuccess, 1.0f);

    m_nbc = (pGFF->GetFieldType(pStruct, "f26", 0) == 5)
        ? pGFF->ReadFieldINT(pStruct, "f26", bSuccess, 0)
        : (int32_t)pGFF->ReadFieldBYTE(pStruct, "f26", bSuccess, 0);

    m_f70 = pGFF->ReadFieldFLOAT(pStruct, "f27", bSuccess, 0.0f);
    m_n78 = pGFF->ReadFieldINT(pStruct, "f28", bSuccess, 0);
    m_n7c = pGFF->ReadFieldINT(pStruct, "f29", bSuccess, 0);
    {
        CExoString sDef("");
        m_s80 = pGFF->ReadFieldCExoString(pStruct, "f30", bSuccess, sDef);
    }
    m_n8c = pGFF->ReadFieldINT(pStruct, "f31", bSuccess, 0);
    m_n90 = pGFF->ReadFieldINT(pStruct, "f32", bSuccess, 0);
    {
        CExoString sDef("");
        m_s94 = pGFF->ReadFieldCExoString(pStruct, "f33", bSuccess, sDef);
    }
    m_na0 = pGFF->ReadFieldINT(pStruct, "f34", bSuccess, 0);
    {
        CExoString sDef("");
        m_sa4 = pGFF->ReadFieldCExoString(pStruct, "f35", bSuccess, sDef);
    }

    m_fb0 = pGFF->ReadFieldFLOAT(pStruct, "f36", bSuccess, m_fb0);
    m_fb4 = pGFF->ReadFieldFLOAT(pStruct, "f37", bSuccess, m_fb4);
    m_fb8 = pGFF->ReadFieldFLOAT(pStruct, "f38", bSuccess, m_fb8);
    m_nc0 = pGFF->ReadFieldINT(pStruct, "f39", bSuccess, 1);

    return 1;
}
