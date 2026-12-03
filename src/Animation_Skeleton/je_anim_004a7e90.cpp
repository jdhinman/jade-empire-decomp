// Function: je_anim_004a7e90
// Address:  0x004a7e90 (1400 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:44:16.211Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7e90
/*
 * Notes:
 * CNWSPlaceable::LoadFromGFF first invokes CNWSObjectBase::LoadFromGFF(pGFF, pStruct) and immediately returns 0 if base deserialization fails. On success, it reads 22 fields from the GFF struct via CResGFF::ReadField* methods: three CResRef fields (+0x3fc, +0x40c, +0x3d0), two CExoLocString fields (+0x440, +0x4e8, defaulting to StrRef -1 and flag 1), one CExoString (+0x480), eleven INT fields (+0x41c, +0x420, +0x424, +0x428, +0x3c4 with global defaults; +0x430, +0x434, +0x438, +0x28c defaulting to 0; +0x43c defaulting to 1; and +0x510 defaulting to the loaded +0x28c value), and five BYTE fields zero-extended to 32-bit integers (+0x470, +0x42c, +0x46c defaulting to 0; +0x500, +0x508 defaulting to 1). It also invokes the embedded sub-object loader at +0x458. Required fields combine their success flags into the return value bSuccess, with field +0x438 only required when the +0x46c flag is non-zero. Finally, it checks the object tag at +0x20 against two special tag names via _stricmp and stores the boolean result at +0x598. Modders editing placeable GFF templates must preserve required ResRef, LocString, and conditional +0x438 fields to avoid load failure, and can leave +0x510 omitted to inherit +0x28c.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" int32_t __cdecl _stricmp(const char* a, const char* b);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    const char* CStr() const;
};

struct CResRef {
    uint32_t m_resRef[4];
    CResRef(const char* sz);
    CResRef operator=(const CResRef& other);
};

struct CExoLocString {
    CExoString m_str;
    int32_t m_nStrRef;
    int32_t m_nFlag;
    CExoLocString() : m_nStrRef(-1), m_nFlag(1) {}
    __forceinline CExoLocString& operator=(const CExoLocString& other) {
        m_nStrRef = other.m_nStrRef;
        m_str = other.m_str;
        m_nFlag = other.m_nFlag;
        return *this;
    }
};

struct CResStruct {};

struct CResGFF {
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CResRef& defVal);
    CExoLocString ReadFieldCExoLocString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoLocString& defVal);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& defVal);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDefVal);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDefVal);
};

struct CSubGffObj {
    void LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

struct CNWSObjectBase {
    uint8_t m_pad0[0x20];
    CExoString m_sTag;
    uint8_t m_pad1[0x28c - 0x2c];
    int32_t m_28c;
    uint8_t m_pad2[0x3c4 - 0x290];

    int32_t LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

extern int32_t g_def1;
extern int32_t g_def2;
extern int32_t g_def3;
extern int32_t g_def4;
extern int32_t g_def5;

struct CNWSPlaceable : public CNWSObjectBase {
    int32_t m_3c4;
    uint8_t m_pad3[0x3d0 - 0x3c8];
    CResRef m_3d0;
    uint8_t m_pad4[0x3fc - 0x3e0];
    CResRef m_3fc;
    CResRef m_40c;
    int32_t m_41c;
    int32_t m_420;
    int32_t m_424;
    int32_t m_428;
    int32_t m_42c;
    int32_t m_430;
    int32_t m_434;
    int32_t m_438;
    int32_t m_43c;
    CExoLocString m_440;
    uint8_t m_pad5[0x458 - 0x454];
    CSubGffObj m_458;
    uint8_t m_pad6[0x46c - 0x459];
    int32_t m_46c;
    int32_t m_470;
    uint8_t m_pad7[0x480 - 0x474];
    CExoString m_480;
    uint8_t m_pad8[0x4e8 - 0x48c];
    CExoLocString m_4e8;
    uint8_t m_pad9[0x500 - 0x4fc];
    int32_t m_500;
    uint8_t m_pad10[0x508 - 0x504];
    int32_t m_508;
    uint8_t m_pad11[0x510 - 0x50c];
    int32_t m_510;
    uint8_t m_pad12[0x598 - 0x514];
    int32_t m_598;

    int32_t LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct);
};

int32_t CNWSPlaceable::LoadFromGFF(CResGFF* pGFF, CResStruct* pStruct) {
    int32_t bSuccess = CNWSObjectBase::LoadFromGFF(pGFF, pStruct);
    if (bSuccess) {
        int32_t bFieldSuccess;
        m_3fc = pGFF->ReadFieldCResRef(pStruct, "f1", bFieldSuccess, "");
        bSuccess = (bFieldSuccess != 0);

        m_40c = pGFF->ReadFieldCResRef(pStruct, "f2", bFieldSuccess, "");
        bSuccess = (bSuccess && bFieldSuccess);

        m_440 = pGFF->ReadFieldCExoLocString(pStruct, "f3", bFieldSuccess, CExoLocString());
        bSuccess = (bSuccess && bFieldSuccess);

        m_41c = pGFF->ReadFieldINT(pStruct, "f4", bFieldSuccess, g_def1);
        m_420 = pGFF->ReadFieldINT(pStruct, "f5", bFieldSuccess, g_def2);
        m_424 = pGFF->ReadFieldINT(pStruct, "f6", bFieldSuccess, g_def3);
        m_428 = pGFF->ReadFieldINT(pStruct, "f7", bFieldSuccess, g_def4);
        m_470 = pGFF->ReadFieldBYTE(pStruct, "f8", bFieldSuccess, 0);
        m_42c = pGFF->ReadFieldBYTE(pStruct, "f9", bFieldSuccess, 0);
        m_3c4 = pGFF->ReadFieldINT(pStruct, "f10", bFieldSuccess, g_def5);
        m_430 = pGFF->ReadFieldINT(pStruct, "f11", bFieldSuccess, 0);
        m_434 = pGFF->ReadFieldINT(pStruct, "f12", bFieldSuccess, 0);
        bSuccess = (bSuccess && bFieldSuccess);

        m_3d0 = pGFF->ReadFieldCResRef(pStruct, "f13", bFieldSuccess, "");
        bSuccess = (bSuccess && bFieldSuccess);

        m_46c = pGFF->ReadFieldBYTE(pStruct, "f14", bFieldSuccess, 0);
        m_438 = pGFF->ReadFieldINT(pStruct, "f15", bFieldSuccess, 0);
        if (m_46c != 0) {
            bSuccess = (bSuccess && bFieldSuccess);
        }

        m_43c = pGFF->ReadFieldINT(pStruct, "f16", bFieldSuccess, 1);
        m_500 = pGFF->ReadFieldBYTE(pStruct, "f17", bFieldSuccess, 1);
        m_458.LoadFromGFF(pGFF, pStruct);

        m_28c = pGFF->ReadFieldINT(pStruct, "f18", bFieldSuccess, 0);
        m_510 = pGFF->ReadFieldINT(pStruct, "f19", bFieldSuccess, m_28c);

        m_480 = pGFF->ReadFieldCExoString(pStruct, "f20", bFieldSuccess, "");
        m_4e8 = pGFF->ReadFieldCExoLocString(pStruct, "f21", bFieldSuccess, CExoLocString());
        m_508 = pGFF->ReadFieldBYTE(pStruct, "f22", bFieldSuccess, 1);

        m_598 = (_stricmp(m_sTag.CStr(), "tag1") == 0 || _stricmp(m_sTag.CStr(), "tag2") == 0);
    }
    return bSuccess;
}
