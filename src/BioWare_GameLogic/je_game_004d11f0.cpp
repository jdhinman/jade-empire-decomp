// Function: je_game_004d11f0
// Address:  0x004d11f0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:20:51.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d11f0
/*
 * Notes:
 * CNWSCreature::AIActionHandler processes a queued AI action node (CActionNode*) on a creature. It constructs a local CExoString (EH state 0) and returns g_nActionComplete immediately if creature state flag 9 or 8 is set. Otherwise, it extracts parameter 1 (target OID at +0x38) and parameter 0 (action argument at +0x34). When the target OID is not 0xffffffff (invalid OID), it notifies the sub-controller returned by virtual slot +0x7c (GetSub7C()->SetTarget) if present, then resolves the target via g_pApp->m_pMgrA0->FindObject, returning g_nActionFailed if the target no longer exists. Finally, it invokes ExecuteAction(nArg0, CWrap4(nTargetOid), -1, -1, 1.0f), unwinds the local CExoString, and returns g_nActionComplete. Modders debugging AI action cancellation can hook HasFlag(9)/HasFlag(8) or FindObject here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

struct CActionNode {
    uint8_t m_pad00[0x34];
    uint32_t m_param0;
    uint32_t m_param1;
};

struct CWrap4 {
    uint32_t m_val;
    CWrap4(uint32_t v) : m_val(v) {}
    CWrap4(const CWrap4& rhs) : m_val(rhs.m_val) {}
};

class CSub7C {
public:
    void SetTarget(uint32_t oid);
};

class CGameObj;

class CMgrA0 {
public:
    CGameObj* FindObject(const CWrap4& oid);
};

class CApp {
public:
    uint8_t m_pad00[0xa0];
    CMgrA0* m_pMgrA0;
};

extern CApp* g_pApp;
extern uint32_t g_nActionFailed;
extern uint32_t g_nActionComplete;

class CNWSCreature {
public:
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CSub7C* GetSub7C();

    int32_t HasFlag(int32_t flag);
    void ExecuteAction(uint32_t nArg0, CWrap4 targetOid, int32_t a, int32_t b, float fScale);
    uint32_t AIActionHandler(CActionNode* pNode);
};

uint32_t CNWSCreature::AIActionHandler(CActionNode* pNode) {
    CExoString sUnused;
    if (HasFlag(9) || HasFlag(8)) {
        return g_nActionComplete;
    }
    uint32_t nTargetOid = pNode->m_param1;
    uint32_t nArg0 = pNode->m_param0;
    if (nTargetOid != 0xffffffff) {
        if (GetSub7C() != 0) {
            GetSub7C()->SetTarget(nTargetOid);
        }
        CWrap4 tmpOid(nTargetOid);
        CMgrA0* pMgr = g_pApp->m_pMgrA0;
        if (pMgr->FindObject(tmpOid) == 0) {
            return g_nActionFailed;
        }
    }
    ExecuteAction(nArg0, nTargetOid, -1, -1, 1.0f);
    return g_nActionComplete;
}
