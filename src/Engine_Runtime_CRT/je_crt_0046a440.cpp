// Function: je_crt_0046a440
// Address:  0x0046a440 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:40:04.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a440
/*
 * Notes:
 * Default constructor for a 0x58-byte engine subsystem manager class. It initializes five embedded data members in declaration order: (1) a 0x14-byte CMember04 at +0x04 whose inlined base constructor zeroes +0x0c, +0x08, and +0x10 (SEH state 0) before calling CMember04::Init() (SEH state 1); (2) a 0x14-byte CMember18 at +0x18 (SEH state 2); (3) a 4-byte CMember2C at +0x2c; (4) a 0x1c-byte CMember30 at +0x30 (SEH state 3); and (5) a 12-byte CExoArrayList at +0x4c whose inlined constructor zeroes +0x4c, +0x50, and +0x54 (SEH state 4). The constructor body then heap-allocates a 0x14-byte CSub14 (SEH state 5 -> 4), stores it at +0x00, calls m_pSub00->Init(), calls Setup() on this, and calls m_m18.PostInit() before returning this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CSub14 {
public:
    CSub14();
    void Init();
    uint32_t m_pad00[5];
};

class CInnerList {
public:
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
    uint32_t m_e;

    CInnerList() {
        m_d = 0;
        m_c = 0;
        m_e = 0;
    }
    ~CInnerList();
};

class CMember04 : public CInnerList {
public:
    void Init();
    CMember04() {
        Init();
    }
};

class CMember18 {
public:
    CMember18();
    ~CMember18();
    void PostInit();
    uint32_t m_pad00[5];
};

class CMember2C {
public:
    CMember2C();
    uint32_t m_pad00;
};

class CMember30 {
public:
    CMember30();
    ~CMember30();
    uint32_t m_pad00[7];
};

class CExoArrayList {
public:
    uint32_t m_pData;
    uint32_t m_nNum;
    uint32_t m_nAlloc;

    CExoArrayList() {
        m_pData = 0;
        m_nNum = 0;
        m_nAlloc = 0;
    }
    ~CExoArrayList();
};

class CSystemMgr {
public:
    CSub14* m_pSub00;
    CMember04 m_m04;
    CMember18 m_m18;
    CMember2C m_m2C;
    CMember30 m_m30;
    CExoArrayList m_arr4C;

    void Setup();
    CSystemMgr();
};

CSystemMgr::CSystemMgr() {
    m_pSub00 = new CSub14();
    m_pSub00->Init();
    Setup();
    m_m18.PostInit();
}
