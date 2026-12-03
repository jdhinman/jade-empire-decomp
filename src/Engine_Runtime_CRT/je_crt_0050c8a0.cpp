// Function: je_crt_0050c8a0
// Address:  0x0050c8a0 (258 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:04:58.101Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c8a0
/*
 * Notes:
 * Combat/effect handler that adjusts a creature's timing or rate multipliers from 2DA table 0x3d. After verifying the target object, its creature interface (virtual slot +0x18), and the action/style parameter descriptor (pParam) are non-null, it reads row index pParam->m_nD8 from 2DA table 0x3d into float fVal, passes the reciprocal (constant / fVal) to SetRate, and if pParam->Check(0) returns 0 also passes (constant / fVal) to SetRate2. Finally it triggers ApplyEffect(0x49, 0, -1, 2.0f) on the creature and returns the global status code. Modders tuning style/effect speeds can modify the corresponding float column in 2DA table 0x3d.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
};

struct C2DA {
    void GetFloat(int32_t nRow, const CExoString& sCol, float* pfOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nTable);
};

struct CRules {
    C2DAMgr* m_p2DA;
    C2DAMgr* Get2DAMgr() { return m_p2DA; }
};

extern CRules* g_pRules;
extern int32_t g_nRet;

struct CCreature {
    void SetRate(float fVal);
    void SetRate2(float fVal);
    void ApplyEffect(int32_t nType, int32_t nA, int32_t nB, float fVal);
};

struct CObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CCreature* V18();
};

struct CParam {
    char m_pad0[0xd8];
    int32_t m_nD8;

    int32_t Check(int32_t nFlag);
};

struct CHandler {
    int32_t Process(CObject* pObj, CParam* pParam);
};

int32_t CHandler::Process(CObject* pObj, CParam* pParam) {
    if (pObj != 0 && pObj->V18() != 0 && pParam != 0) {
        CCreature* pCreature = pObj->V18();
        int32_t nRow = pParam->m_nD8;
        float fVal = 0.0f;
        {
            CExoString sCol("col");
            C2DAMgr* p2DA = g_pRules->Get2DAMgr();
            p2DA->Get2DA(0x3d)->GetFloat(nRow, sCol, &fVal);
        }
        pCreature->SetRate(1.0f / fVal);
        if (pParam->Check(0) == 0) {
            pCreature->SetRate2(1.0f / fVal);
        }
        pCreature->ApplyEffect(0x49, 0, -1, 2.0f);
    }
    return g_nRet;
}
