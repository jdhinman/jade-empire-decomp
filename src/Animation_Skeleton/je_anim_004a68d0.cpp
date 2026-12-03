// Function: je_anim_004a68d0
// Address:  0x004a68d0 (1297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T21:43:21.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a68d0
/*
 * Notes:
 * CResGFF::LoadSkeletonData loads a skeleton and animation resource configuration from the GFF structure owned by this object. After checking that the backing GFF data pointer at offset 0x94 is non-null and fetching the top-level struct, it reads the primary name string into offset 0x108. It then opens the first child struct to read a flag byte (offset 0xd0), two integer parameters (offsets 0xe8 and 0xec, clamping 0xe8 to a minimum of 0), and a 3D vector at offset 0xf0 that is normalized from [-1, 1] into [0, 1] via componentwise addition and scaling. Next, it opens the second child struct to read a localized string (offset 0xa0), a resource reference (offset 0xc0), four DWORD counters defaulting to 10 (offsets 0xd8 through 0xe4), two integers (offsets 0x114 and 0xfc), and a boolean flag byte stored as a DWORD at offset 0x324. Finally, it opens the third child struct and loads eleven animation track categories (types 0x0, 0xf, 0x18, 0x4, 0xd, 0x14, 0x5, 0x16, 0x3, 0x7, and 0x1a) into the embedded CAnimLoader at offset 0x11c, returning 1 on success or 0 if any required GFF struct is missing.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CExoLocString {
    CExoString m_str;
    int32_t m_nStrRef;
    int32_t m_nFlag;
    CExoLocString() : m_nStrRef(-1), m_nFlag(1) {}
    ~CExoLocString() {}
    CExoLocString& operator=(const CExoLocString& other);
};

struct CResRef {
    uint32_t m_data[4];
    CResRef(const char* szStr);
    CResRef operator=(const CResRef& other);
};

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __forceinline CVector operator+(float f) const { return CVector(x + f, y + f, z + f); }
    __forceinline CVector operator*(float f) const { return CVector(x * f, y * f, z * f); }
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

struct CResGFF;

struct CAnimLoader {
    int32_t Load(int32_t nType, CResGFF* pGFF, CResStruct* pStruct, const char* szField);
};

struct CResGFF {
    uint8_t m_pad0[0x94];
    void* m_pData;
    uint8_t m_pad1[0xa0 - 0x98];
    CExoLocString m_sLocA0;
    uint8_t m_pad2[0xc0 - 0xb4];
    CResRef m_resRefC0;
    uint8_t m_bD0;
    uint8_t m_pad3[0xd8 - 0xd1];
    int32_t m_nD8;
    int32_t m_nDC;
    int32_t m_nE0;
    int32_t m_nE4;
    int32_t m_nE8;
    int32_t m_nEC;
    CVector m_vPosF0;
    int32_t m_nFC;
    uint8_t m_pad4[0x108 - 0x100];
    CExoString m_sName108;
    int32_t m_n114;
    uint8_t m_pad5[0x11c - 0x118];
    CAnimLoader m_anim11c;
    uint8_t m_pad6[0x324 - 0x11d];
    int32_t m_n324;

    __forceinline void* GetData() { return m_pData; }
    int32_t GetTopLevelStruct(CResStruct* pStruct);
    int32_t GetStruct(CResStruct* pOut, CResStruct* pParent, const char* szField);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& def);
    CExoLocString ReadFieldCExoLocString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoLocString& def);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CResRef& def);
    CVector ReadFieldVECTOR(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CVector& def);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDef);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    int32_t ReadFieldDWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);

    int32_t LoadSkeletonData(int32_t nUnused);
};

int32_t CResGFF::LoadSkeletonData(int32_t nUnused) {
    CResStruct topStruct;
    CResStruct sub1;
    CResStruct sub2;
    CResStruct sub3;
    int32_t bSuccess;

    if (GetData() == 0) {
        return 0;
    }
    if (!GetTopLevelStruct(&topStruct)) {
        return 0;
    }

    {
        CExoString sDef("");
        m_sName108 = ReadFieldCExoString(&topStruct, "Name", bSuccess, sDef);
    }

    if (!GetStruct(&sub1, &topStruct, "Sub1")) {
        return 0;
    }

    m_bD0 = ReadFieldBYTE(&sub1, "b0", bSuccess, 0);
    m_nE8 = ReadFieldINT(&sub1, "i0", bSuccess, 0);
    m_nEC = ReadFieldINT(&sub1, "i1", bSuccess, -1);
    m_vPosF0 = ReadFieldVECTOR(&sub1, "v0", bSuccess, CVector(0.0f, 0.0f, 0.0f));
    m_vPosF0 = m_vPosF0 + 1.0f;
    m_vPosF0 = m_vPosF0 * 0.5f;
    if (m_nE8 < 0) {
        m_nE8 = 0;
    }

    if (!GetStruct(&sub2, &topStruct, "Sub2")) {
        return 0;
    }

    {
        CExoLocString sLocDef;
        m_sLocA0 = ReadFieldCExoLocString(&sub2, "Loc", bSuccess, sLocDef);
    }
    {
        CResRef rDef("");
        m_resRefC0 = ReadFieldCResRef(&sub2, "Res", bSuccess, rDef);
    }

    m_nD8 = ReadFieldDWORD(&sub2, "d0", bSuccess, 0xa);
    m_nDC = ReadFieldDWORD(&sub2, "d1", bSuccess, 0xa);
    m_nE0 = ReadFieldDWORD(&sub2, "d2", bSuccess, 0xa);
    m_nE4 = ReadFieldDWORD(&sub2, "d3", bSuccess, 0xa);
    m_n114 = ReadFieldINT(&sub2, "i2", bSuccess, 0);
    m_nFC = ReadFieldINT(&sub2, "i3", bSuccess, 0);
    m_n324 = ReadFieldBYTE(&sub2, "b1", bSuccess, 0);

    if (!GetStruct(&sub3, &topStruct, "Sub3")) {
        return 0;
    }

    bSuccess = m_anim11c.Load(0x0, this, &sub3, "a0");
    bSuccess = m_anim11c.Load(0xf, this, &sub3, "a1");
    bSuccess = m_anim11c.Load(0x18, this, &sub3, "a2");
    bSuccess = m_anim11c.Load(0x4, this, &sub3, "a3");
    bSuccess = m_anim11c.Load(0xd, this, &sub3, "a4");
    bSuccess = m_anim11c.Load(0x14, this, &sub3, "a5");
    bSuccess = m_anim11c.Load(0x5, this, &sub3, "a6");
    bSuccess = m_anim11c.Load(0x16, this, &sub3, "a7");
    bSuccess = m_anim11c.Load(0x3, this, &sub3, "a8");
    bSuccess = m_anim11c.Load(0x7, this, &sub3, "a9");
    m_anim11c.Load(0x1a, this, &sub3, "a10");

    return 1;
}
