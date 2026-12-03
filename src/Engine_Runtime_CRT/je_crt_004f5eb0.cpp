// Function: je_crt_004f5eb0
// Address:  0x004f5eb0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:11:11.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f5eb0
/*
 * Notes:
 * Activation / sound-trigger method on a game world object (such as a placeable, door, or trigger). It calls base initialization (0x004D8A20), retrieves 2DA table 0x0D from the global rules table list (asserting array count > 0x0D at line 0x72B), and queries the string column for row m_n2EC (+0x2EC) via 0x00658370. It then clears +0x384, verifies the audio subobject returned by vtable+0x88 is non-null (asserting line 0x129), invokes audio playback (0x00676F70) passing +0x30C, +0x38C, -1, -1.0f, and 0, and sets the active state flag at +0x2E8 to 1. Modders editing sound/placeable 2DA rows can trace table index 0x0D and row field +0x2EC here.
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
};

struct C2DA {
    void GetStringEntry(int32_t nRow, const CExoString& sCol, CExoString* psOut);
};

struct C2DAList {
    int32_t m_n00;
    int32_t m_nCount;
    int32_t m_n08;
    C2DA** m_ppData;
};

struct CRules {
    C2DAList* m_pTables;
};

struct CAssertSub {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    int32_t m_n00;
    int32_t m_n04;
    CAssertSub* m_pSub08;
};

extern CRules* g_pRules;
extern CAssertMgr* g_pAssertMgr;

struct CAudioSub {
    void Play(void* pA, void* pB, int32_t nC, float fD, int32_t nE);
};

struct CPlaceable {
    char m_pad0[0x2e4];
    int32_t m_n2E8;
    int32_t m_n2EC;
    char m_pad2F0[0x1c];
    int32_t m_sub30C;
    char m_pad310[0x74];
    int32_t m_n384;
    int32_t m_n388;
    int32_t m_sub38C;

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual CAudioSub* GetAudioSub();

    void BaseInit();
    void OnActivate();
};

void CPlaceable::OnActivate() {
    BaseInit();
    CExoString sVal;
    C2DAList* pList = g_pRules->m_pTables;
    if (pList->m_nCount <= 0xd) {
        g_pAssertMgr->m_pSub08->AssertFail(0x72b, "array.h", 0);
    }
    C2DA* p2DA = pList->m_ppData[0xd];
    {
        CExoString sCol("col");
        p2DA->GetStringEntry(m_n2EC, sCol, &sVal);
    }
    m_n384 = 0;
    if (GetAudioSub() == 0) {
        g_pAssertMgr->m_pSub08->AssertFail(0x129, "file.cpp", "msg");
    }
    GetAudioSub()->Play(&m_sub30C, &m_sub38C, -1, -1.0f, 0);
    m_n2E8 = 1;
}
