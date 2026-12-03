// Function: je_game_004b3f20
// Address:  0x004b3f20 (1707 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T21:07:42.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b3f20
/*
 * Notes:
 * CNWSArea::LoadAreaInfo loads an area definition from a GFF resource struct into the active CNWSArea instance. It resets the global loading bar progress to zero, delegates base header deserialization to LoadBase, copies the area resource name into m_sName, and registers nine area event scripts (indices 0xd, 0x2, 0x4, 0x9, 0xb, 0xc, 0x8, 0xe, 0xf), asserting through the engine logger if any of the first eight script loads fail. It then reads the localized display name into m_sDisplayName and the fog enable flag into m_bHasFog. When fog is enabled and a valid scene pointer exists (falling back to g_pDefaultScene), it populates fog near/far distances, fog flags, wind/ambient vectors, float pairs, and five 16-byte RGBA color tables into the scene via virtual setters. Finally, it loads area objects, invokes the environment manager loader, optionally updates the loading bar value when the override field is present, reads the trailing area word at offset 0x254, runs PostLoad, updates the loading bar area name, and clears the temporary area name string.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    const char* CStr() const;
    void Clear();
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

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CColor4 {
    float r, g, b, a;
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CLoadingBar {
    void SetProgress(int32_t nVal);
    void SetValue(int32_t nVal);
    void SetAreaName(CExoString* pName);
};

extern CLoadingBar* g_pLoadingBar;

struct CResStruct {};

struct CResGFF {
    CExoLocString ReadFieldCExoLocString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoLocString& sDef);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDef);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDef);
    uint16_t ReadFieldWORD(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint16_t nDef);
    CVector ReadFieldVECTOR(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CVector& vDef);
    void ReadFieldVOID(CResStruct* pStruct, void* pBuf, uint32_t nSize, const char* szField, int32_t& bSuccess, int32_t nDef);
};

struct CEnvMgr {
    int32_t LoadEnv(CResGFF* pGFF, CResStruct* pStruct);
};

struct CEnvHolder {
    uint32_t m_pad[0xa8 / 4];
    CEnvMgr* m_pEnvMgr;
};

extern CEnvHolder* g_pEnvHolder;

struct CScene {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void SlotA0(); virtual void SlotA4(); virtual void SlotA8();
    virtual void SetPair(float* p1, float* p2);
    virtual void SlotB0(); virtual void SlotB4(); virtual void SlotB8(); virtual void SlotBC();
    virtual void SetColorC0(float r, float g, float b, float a);
    virtual void SetColorC4(float r, float g, float b, float a);
    virtual void SetColorC8(float r, float g, float b, float a);
    virtual void SetColorCC(float r, float g, float b, float a);
    virtual void SetColorD0(float r, float g, float b, float a);
    virtual void SlotD4();
    virtual void SetFogNear(float f);
    virtual void SetFogFar(float f);
    virtual void SlotE0();
    virtual void SetFloatE4(float f);
    virtual void SetVectors(CVector* p1, CVector* p2);

    uint8_t m_pad0[0x370 - 4];
    float m_f370;
    float m_f374;
    uint8_t m_pad1[0x390 - 0x378];
    float m_f390;
    uint8_t m_pad2[0x3ac - 0x394];
    uint8_t m_bFlag3ac;
};

extern CScene* g_pDefaultScene;

struct CNWSArea {
    uint8_t m_pad0[0x20];
    CExoString m_sName;
    uint8_t m_pad1[0x1b0 - 0x2c];
    CExoLocString m_sDisplayName;
    uint8_t m_pad2[0x1c8 - 0x1c4];
    CScene* m_pScene;
    uint8_t m_pad3[0x218 - 0x1cc];
    int32_t m_bHasFog;
    uint8_t m_pad4[0x250 - 0x21c];
    int32_t m_bFlag250;
    uint16_t m_w254;

    int32_t LoadBase(CResGFF* pGFF, CResStruct* pStruct);
    int32_t LoadScript(CResGFF* pGFF, CResStruct* pStruct, const char* szField, int32_t nEvent);
    void LoadObjects(CResStruct* pStruct, CResGFF* pGFF);
    void PostLoad();

    int32_t LoadAreaInfo(CResGFF* pGFF, CResStruct* pStruct, CExoString* pAreaName);
};

int32_t CNWSArea::LoadAreaInfo(CResGFF* pGFF, CResStruct* pStruct, CExoString* pAreaName) {
    int32_t bSuccess;
    g_pLoadingBar->SetProgress(0);
    if (!LoadBase(pGFF, pStruct)) {
        return 0;
    }

    pAreaName->CStr();
    m_sName = *pAreaName;

    if (!LoadScript(pGFF, pStruct, "s0", 0xd)) g_pLogHolder->m_pLog->Assert(0x5ff, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s1", 0x2)) g_pLogHolder->m_pLog->Assert(0x603, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s2", 0x4)) g_pLogHolder->m_pLog->Assert(0x607, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s3", 0x9)) g_pLogHolder->m_pLog->Assert(0x60b, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s4", 0xb)) g_pLogHolder->m_pLog->Assert(0x60f, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s5", 0xc)) g_pLogHolder->m_pLog->Assert(0x613, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s6", 0x8)) g_pLogHolder->m_pLog->Assert(0x617, "Area.cpp", "err");
    if (!LoadScript(pGFF, pStruct, "s7", 0xe)) g_pLogHolder->m_pLog->Assert(0x620, "Area.cpp", "err");
    LoadScript(pGFF, pStruct, "s8", 0xf);

    m_sDisplayName = pGFF->ReadFieldCExoLocString(pStruct, "Name", bSuccess, CExoLocString());

    int32_t bHasFog = pGFF->ReadFieldINT(pStruct, "HasFog", bSuccess, 0);
    m_bHasFog = bHasFog;

    CScene* pScene = m_pScene;
    if (pScene == 0) {
        pScene = g_pDefaultScene;
    }
    if (pScene != 0 && bHasFog != 0) {
        CVector v1;
        CVector v2;
        CColor4 col;
        pScene->SetFogNear(pGFF->ReadFieldFLOAT(pStruct, "f0", bSuccess, 0.0f));
        pScene->SetFogFar(pGFF->ReadFieldFLOAT(pStruct, "f1", bSuccess, 0.0f));
        pScene->m_bFlag3ac = (pGFF->ReadFieldINT(pStruct, "f2", bSuccess, 0) != 0);

        col.r = pGFF->ReadFieldFLOAT(pStruct, "f3", bSuccess, 0.0f);
        col.g = pGFF->ReadFieldFLOAT(pStruct, "f4", bSuccess, 0.0f);
        pScene->m_f374 = col.g;
        pScene->m_f370 = col.r;

        v1 = pGFF->ReadFieldVECTOR(pStruct, "v1", bSuccess, CVector(0.0f, 0.0f, 0.0f));
        v2 = pGFF->ReadFieldVECTOR(pStruct, "v2", bSuccess, CVector(0.0f, 0.0f, 0.0f));
        pScene->SetVectors(&v1, &v2);

        col.r = pGFF->ReadFieldFLOAT(pStruct, "f5", bSuccess, 0.0f);
        col.g = pGFF->ReadFieldFLOAT(pStruct, "f6", bSuccess, 0.0f);
        pScene->SetPair(&col.r, &col.r);

        pScene->SetFloatE4(pGFF->ReadFieldFLOAT(pStruct, "f7", bSuccess, 0.0f));
        pScene->m_f390 = pGFF->ReadFieldFLOAT(pStruct, "f8", bSuccess, 0.0f);

        pGFF->ReadFieldVOID(pStruct, &col, 0x10, "c0", bSuccess, 0);
        pScene->SetColorCC(col.r, col.g, col.b, col.a);
        pGFF->ReadFieldVOID(pStruct, &col, 0x10, "c1", bSuccess, 0);
        pScene->SetColorD0(col.r, col.g, col.b, col.a);
        pGFF->ReadFieldVOID(pStruct, &col, 0x10, "c2", bSuccess, 0);
        pScene->SetColorC8(col.r, col.g, col.b, col.a);
        pGFF->ReadFieldVOID(pStruct, &col, 0x10, "c3", bSuccess, 0);
        pScene->SetColorC0(col.r, col.g, col.b, col.a);
        pGFF->ReadFieldVOID(pStruct, &col, 0x10, "c4", bSuccess, 0);
        pScene->SetColorC4(col.r, col.g, col.b, col.a);
    }

    LoadObjects(pStruct, pGFF);
    bSuccess = g_pEnvHolder->m_pEnvMgr->LoadEnv(pGFF, pStruct);
    int32_t nVal = pGFF->ReadFieldINT(pStruct, "Val", bSuccess, 0);
    if (bSuccess != 0) {
        m_bFlag250 = 1;
        g_pLoadingBar->SetValue(nVal);
    }
    m_w254 = pGFF->ReadFieldWORD(pStruct, "Word", bSuccess, 0xffff);
    PostLoad();
    g_pLoadingBar->SetAreaName(&m_sName);
    pAreaName->Clear();
    return 1;
}
