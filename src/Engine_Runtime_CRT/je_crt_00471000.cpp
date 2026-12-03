// Function: je_crt_00471000
// Address:  0x00471000 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:01:34.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471000
/*
 * Notes:
 * CPanelHelper::ShowPanel7 opens GUI panel ID 7, resets its state, and displays a localized TLK string identified by nStrRef. It opens panel 7 via g_pApp->m_pGuiMgr->OpenPanel(7, 0), retrieves the panel instance via GetPanel(7), and calls SetFlag(1) and Reset(). It then constructs a 20-byte stack CExoLocString (protected by EH state 0), populates m_nStrRef (+0x0c) with the incoming TLK StrRef, assigns an empty override string to m_str (+0x00), and clears m_nFlag (+0x10) to 0. Next, it queries the active player's gender via g_pApp->m_pMgrA0->GetPlayer()->GetGender() (virtual slot +0xc4), resolves the gender-appropriate string via CExoLocString::GetString(nGender) directly into the outgoing stack parameter slot for pPanel->SetTitle(CExoString), and destroys sLoc before returning. Modders customizing panel 7 titles or localization lookups can hook ShowPanel7 or SetTitle.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const char* sz);
};

class CExoLocString {
public:
    CExoString m_str;
    int32_t m_nStrRef;
    int32_t m_nFlag;

    CExoLocString() : m_nFlag(1) {}
    CExoString GetString(int32_t nGender);
};

class CPlayer {
public:
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48();
    virtual int32_t GetGender();
};

class CMgrA0 {
public:
    CPlayer* GetPlayer();
};

class CGuiPanel7 {
public:
    void SetFlag(int32_t flag);
    void Reset();
    void SetTitle(CExoString sTitle);
};

class CGuiMgr {
public:
    void OpenPanel(int32_t nId, int32_t flag);
    CGuiPanel7* GetPanel(int32_t nId);
};

class CApp {
public:
    uint8_t m_pad00[0xa0];
    CMgrA0* m_pMgrA0;
    uint8_t m_padA4[0x10];
    CGuiMgr* m_pGuiMgr;
};

extern CApp* g_pApp;

class CPanelHelper {
public:
    void ShowPanel7(int32_t nStrRef);
};

void CPanelHelper::ShowPanel7(int32_t nStrRef) {
    g_pApp->m_pGuiMgr->OpenPanel(7, 0);
    CGuiPanel7* pPanel = g_pApp->m_pGuiMgr->GetPanel(7);
    pPanel->SetFlag(1);
    pPanel->Reset();
    CExoLocString sLoc;
    sLoc.m_nStrRef = nStrRef;
    sLoc.m_str = "";
    sLoc.m_nFlag = 0;
    int32_t nGender = g_pApp->m_pMgrA0->GetPlayer()->GetGender();
    pPanel->SetTitle(sLoc.GetString(nGender));
}
