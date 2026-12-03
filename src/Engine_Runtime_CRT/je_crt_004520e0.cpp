// Function: je_crt_004520e0
// Address:  0x004520e0 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:47:11.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004520e0
/*
 * Notes:
 * CItemEntry::~CItemEntry is the non-virtual destructor for CItemEntry (paired with CItemEntry::CItemEntry at 0x00452030). It installs an EH guard at state 2 and, when the suppression flag m_bFlag3C (+0x3c) is zero, releases two associated resource/object interfaces at +0x08 and +0x0c via virtual slot +0x2c passing m_s30.CStr() and clears both pointers to null. Still under m_bFlag3C == 0, it queries g_pApp->m_pMgrA0->FindOwner(this) and, if an owner is found and m_bFlag40 (+0x40) is zero, calls virtual slot +0xb0 (Detach(0)) on the owner. Unconditionally, if m_pObj04 (+0x04) is non-null, it invokes virtual slot +0x04 (Close(1)). Finally, it unwinds the three embedded 12-byte CExoString members at +0x30, +0x24, and +0x18 across EH states 1, 0, and -1. Modders modifying item ownership or suppression flags can inspect +0x3c and +0x40 to control whether teardown detaches from the owner.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
    const char* CStr();
};

class CObj04 {
public:
    virtual void V0();
    virtual void Close(int32_t flag);
};

class CObj08 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void ReleaseByName(const char* szName);
};

class COwnerObj {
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
    virtual void Detach(int32_t flag);
};

class CItemEntry;

class CMgrA0 {
public:
    COwnerObj* FindOwner(CItemEntry* pEntry);
};

class CApp {
public:
    uint8_t m_pad00[0xa0];
    CMgrA0* m_pMgrA0;
};

extern CApp* g_pApp;

class CItemEntry {
public:
    uint32_t m_f00;
    CObj04* m_pObj04;
    CObj08* m_pObj08;
    CObj08* m_pObj0C;
    uint32_t m_f10;
    uint32_t m_f14;
    CExoString m_s18;
    CExoString m_s24;
    CExoString m_s30;
    int32_t m_bFlag3C;
    int32_t m_bFlag40;

    ~CItemEntry();
};

CItemEntry::~CItemEntry() {
    if (m_bFlag3C == 0 && m_pObj08 != 0) {
        m_pObj08->ReleaseByName(m_s30.CStr());
        m_pObj08 = 0;
    }
    if (m_bFlag3C == 0 && m_pObj0C != 0) {
        m_pObj0C->ReleaseByName(m_s30.CStr());
        m_pObj0C = 0;
    }
    if (m_bFlag3C == 0) {
        CMgrA0* pMgr = g_pApp->m_pMgrA0;
        COwnerObj* pOwner = pMgr->FindOwner(this);
        if (pOwner != 0 && m_bFlag40 == 0) {
            pOwner->Detach(0);
        }
    }
    if (m_pObj04 != 0) {
        m_pObj04->Close(1);
    }
}
