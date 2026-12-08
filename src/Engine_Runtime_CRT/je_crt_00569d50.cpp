// Function: je_crt_00569d50
// Address:  0x00569d50 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:33:58.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569d50
/*
 * Notes:
 * CPanel::OnUpdate (thiscall, 1 stack arg, ret 0x4) handles movie resource loading. When m_nFlag1268 != 0 and m_pSub28->V00()->FindItem(0x67) == 0, it constructs a CExoString 'movie' via InitString, checks g_pResMgr->GetStatus(sName) != 3, then loads with Load(sName,0,1,1) and drives g_pEngine->m_pSubB4: FindItem(2)->V3C(0), SetState(1), SetMode(5,0). Finally clears m_nFlag1268. Structs: CPanel derives CBasePanel, holds CSub28* at +0x28 and int32 flag at +0x1268; CSub28 vtable slot 0 returns CSubB4*; CSubB4 methods FindItem/SetState/SetMode; CEngine holds CSubB4* at +0xb4; globals g_pResMgr/g_pEngine are extern pointers. Evaluation order matters: V00() must be evaluated before pushing 0x67 to FindItem, otherwise push 0x67 hoists above the vtable call; storing V00() result in a temporary pSub fixes the single instruction diff. SEH frame with fs:0x0 and 0xc locals; stack_delta 0, 68/68 insns.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

void __cdecl InitString(CExoString* pStr, const char* szVal);

struct CItem {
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
    virtual void V3C(int32_t nArg);
};

struct CSubB4 {
    CItem* FindItem(int32_t nId);
    void SetState(int32_t nState);
    void SetMode(int32_t nMode, int32_t nFlag);
};

struct CSub28 {
    virtual CSubB4* V00();
};

struct CResMgr {
    int32_t GetStatus(const CExoString& sName);
    void Load(const CExoString& sName, int32_t a, int32_t b, int32_t c);
};

struct CEngine {
    char m_pad0[0xb4];
    CSubB4* m_pSubB4;
};

extern CResMgr* g_pResMgr;
extern CEngine* g_pEngine;

struct CBasePanel {
    void Update(int32_t nArg);
};

struct CPanel : public CBasePanel {
    char m_pad0[0x28];
    CSub28* m_pSub28;
    char m_pad2C[0x1268 - 0x2c];
    int32_t m_nFlag1268;

    void OnUpdate(int32_t nArg);
};

void CPanel::OnUpdate(int32_t nArg) {
    CBasePanel::Update(nArg);
    if (m_nFlag1268 != 0) {
        CSubB4* pSub = m_pSub28->V00();
        if (pSub->FindItem(0x67) == 0) {
            CExoString sName;
            InitString(&sName, "movie");
            if (g_pResMgr->GetStatus(sName) != 3) {
                g_pResMgr->Load(sName, 0, 1, 1);
                g_pEngine->m_pSubB4->FindItem(2)->V3C(0);
                g_pEngine->m_pSubB4->SetState(1);
                g_pEngine->m_pSubB4->SetMode(5, 0);
            }
            m_nFlag1268 = 0;
        }
    }
}
