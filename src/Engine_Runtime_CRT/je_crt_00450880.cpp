// Function: je_crt_00450880
// Address:  0x00450880 (438 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:41:46.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00450880
/*
 * Notes:
 * Shadow appearance loader CAppearanceShadow::LoadFromAppearanceRow(int32_t nRow) that reads ShadowScale and ShadowModel from the 2DA table at index 3, updates the renderable's shadow model, and enables shadow rendering.
 * 
 * Parameters & Key Offsets:
 * - __thiscall(int32_t nRow), ret 0x4. Returns 1 on success, 0 if renderable or 2DA table is missing.
 * - CAppearanceShadow: +0x00 CShadowOwner* m_pOwner, +0x10 float m_fShadowScale, +0x14 CResRef16 m_resShadowModel (16 bytes), +0x24 int32_t m_bShadowEnabled.
 * - CShadowOwner: vtable +0xc GetRenderable(0xff). CShadowRenderable: vtable +0x12c EnableShadow(), +0x134 SetShadowModel(const char*).
 * - Global 2DA table array at 0x76c928: bounds-checked operator[] at index 3 (exobase.h:0x72b).
 * 
 * Algorithm & Side Effects:
 * - Fetches pRenderable = m_pOwner->GetRenderable(0xff), returning 0 if null.
 * - Looks up 2DA table 3 (returning 0 if null), reads "ShadowScale" via GetFloatEntry (0x658480, defaulting m_fShadowScale to 1.0f on failure), and reads "ShadowModel" via GetStringEntry (0x658370).
 * - Assigns m_resShadowModel = sShadowModel (0x6550e0); if IsValid() (0x654ed0), calls pRenderable->SetShadowModel(sShadowModel.CStr()).
 * - If m_bShadowEnabled != 1, sets m_bShadowEnabled = 1, re-fetches renderable 0xff, and calls EnableShadow() (or returns 0 if null).
 * 
 * Codegen:
 * - By-value CResRef16::operator= shares the 16-byte temp slot with CExoStringFull temporaries under SEH (frame 0x20). A local bResult variable matches the esi return value across ~CExoStringFull.
 */

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringId;

    CExoStringFull();
    CExoStringFull(const char* szText);
    ~CExoStringFull();
    const char* CStr();
};

struct CResRef16 {
    uint32_t m_nData[4];

    CResRef16 operator=(const CExoStringFull& sName);
    int32_t IsValid();
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DATable {
    int32_t GetFloatEntry(int32_t nRow, const CExoStringFull& sCol, float* pOut);
    int32_t GetStringEntry(int32_t nRow, const CExoStringFull& sCol, CExoStringFull* pOut);
};

struct C2DATableArray {
    uint32_t m_nField00;
    int32_t m_nCount;
    uint32_t m_nCapacity;
    C2DATable** m_pElements;

    C2DATable* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGlobalTables {
    C2DATableArray* m_pTables;
};

extern CGlobalTables* g_pGlobalTables;

struct CShadowRenderable {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void EnableShadow();                // +0x12c
    virtual void VFunc76();
    virtual void SetShadowModel(const char* szModel); // +0x134
};

struct CShadowOwner {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CShadowRenderable* GetRenderable(int32_t nPart); // +0xc
};

class CAppearanceShadow {
public:
    CShadowOwner* m_pOwner;       // +0x00
    uint8_t m_pad04[0x0c];
    float m_fShadowScale;         // +0x10
    CResRef16 m_resShadowModel;   // +0x14
    int32_t m_bShadowEnabled;     // +0x24

    int32_t LoadFromAppearanceRow(int32_t nRow);
};

int32_t CAppearanceShadow::LoadFromAppearanceRow(int32_t nRow) {
    CShadowRenderable* pRenderable = m_pOwner->GetRenderable(0xff);
    if (pRenderable == 0) {
        return 0;
    }

    CExoStringFull sShadowModel;
    C2DATable* pTable = (*g_pGlobalTables->m_pTables)[3];
    if (pTable == 0) {
        return 0;
    }

    if (!pTable->GetFloatEntry(nRow, "ShadowScale", &m_fShadowScale)) {
        m_fShadowScale = 1.0f;
    }

    pTable->GetStringEntry(nRow, "ShadowModel", &sShadowModel);
    m_resShadowModel = sShadowModel;
    if (m_resShadowModel.IsValid()) {
        pRenderable->SetShadowModel(sShadowModel.CStr());
    }

    int32_t bResult;
    if (m_bShadowEnabled != 1) {
        m_bShadowEnabled = 1;
        CShadowRenderable* pRend = m_pOwner->GetRenderable(0xff);
        if (pRend == 0) {
            bResult = 0;
        } else {
            pRend->EnableShadow();
            bResult = 1;
        }
    } else {
        bResult = 1;
    }

    return bResult;
}
