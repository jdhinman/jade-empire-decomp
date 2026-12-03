// Function: je_crt_004fa800
// Address:  0x004fa800 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:04:47.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa800
/*
 * Notes:
 * CDestObj::CopyFrom synchronizes state from a polymorphic source object (CSource*) into this object. It copies scalar fields at +0x58 and +0x5c, updates the embedded subobject m_sub60 (+0x60) via SetData(&pSrc->m_f64, GetParam()) and SetExtra(&pSrc->m_f70), and invokes virtual slot +0x78 (GetTarget()) on pSrc to copy data into m_f88 (+0x88) with flag 0. Finally, it copies two dynamic list containers by value: invoking pSrc->GetListA() into a 12-byte stack temporary (EH state 0), assigning it to m_arr40 (+0x40), and destroying the temporary's +0x08 buffer via delete[], then repeating the same sequence for pSrc->GetListB() into m_arr4C (+0x4c) under EH state 1. Modders cloning or inspecting state transfers between game entities can hook CopyFrom to monitor all copied fields.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CListVal {
public:
    uint32_t m_nNum;
    uint32_t m_nAlloc;
    void* m_pData;

    ~CListVal() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
    CListVal& operator=(const CListVal& rhs);
};

class CSub60 {
public:
    uint8_t m_pad[0x28];
    void SetData(uint32_t* pVal, uint32_t param);
    void SetExtra(uint32_t* pVal);
};

class CTarget {
public:
    void CopyTo(uint32_t* pDst, int32_t flag);
};

class CSource {
public:
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29();
    virtual CTarget* GetTarget();

    uint8_t m_pad04[0x54];
    uint32_t m_f58;
    uint32_t m_f5C;
    uint32_t m_f60;
    uint32_t m_f64;
    uint8_t m_pad68[0x08];
    uint32_t m_f70;

    CListVal GetListA();
    CListVal GetListB();
};

class CDestObj {
public:
    uint8_t m_pad00[0x40];
    CListVal m_arr40;
    CListVal m_arr4C;
    uint32_t m_f58;
    uint32_t m_f5C;
    CSub60 m_sub60;
    uint32_t m_f88;

    uint32_t GetParam();
    void CopyFrom(CSource* pSrc);
};

void CDestObj::CopyFrom(CSource* pSrc) {
    m_f58 = pSrc->m_f58;
    m_f5C = pSrc->m_f5C;
    m_sub60.SetData(&pSrc->m_f64, GetParam());
    m_sub60.SetExtra(&pSrc->m_f70);
    pSrc->GetTarget()->CopyTo(&m_f88, 0);
    m_arr40 = pSrc->GetListA();
    m_arr4C = pSrc->GetListB();
}
