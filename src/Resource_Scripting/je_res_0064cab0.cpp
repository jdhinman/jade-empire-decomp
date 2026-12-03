// Function: je_res_0064cab0
// Address:  0x0064cab0 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:38:09.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064cab0
/*
 * Notes:
 * CResObj64CAB0::CResObj64CAB0 (0x0064cab0, 216 bytes) constructs a polymorphic resource/model data container (size >= 0xb4 bytes) holding nine consecutive CExoArrayList<T> members from +0x0c through +0x74, a 32-bit scalar at +0x78, a 12-byte non-owning vector/triple at +0x7c..+0x84, and two complex sub-objects at +0x88 (28 bytes, with destructor) and +0xa4. The seventh array list at +0x54 is constructed with an explicit initial-size parameter of 0 that zeroes its header and calls Allocate(0) under EH state 5, while the preceding six and following two array lists use the default inline constructor. After constructing the sub-objects at +0x88 and +0xa4 (advancing EH state to 8 and 9), the body zeroes m_nField78 (+0x78), sets the scale/weight float at +0x04 to 1.0f (0x3f800000), and sets the active flag byte at +0x08 to 1. Modders inspecting this resource class should account for all nine array list destructors when overriding cleanup.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CExoArrayList {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    CExoArrayList(int32_t nInitialSize) {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(nInitialSize);
    }

    ~CExoArrayList();
    void Allocate(int32_t nSize);
};

struct CPlainTriple {
    int32_t m_nA;
    int32_t m_nB;
    int32_t m_nC;

    CPlainTriple() : m_nA(0), m_nB(0), m_nC(0) {}
};

struct CMember88 {
    int32_t m_nData[7];
    CMember88();
    ~CMember88();
};

struct CMemberA4 {
    int32_t m_nData[4];
    CMemberA4();
};

struct CResObj64CAB0 {
    virtual ~CResObj64CAB0();

    float m_fField04;
    uint8_t m_bField08;
    uint8_t m_nPad09[3];
    CExoArrayList m_arr0C;
    CExoArrayList m_arr18;
    CExoArrayList m_arr24;
    CExoArrayList m_arr30;
    CExoArrayList m_arr3C;
    CExoArrayList m_arr48;
    CExoArrayList m_arr54;
    CExoArrayList m_arr60;
    CExoArrayList m_arr6C;
    int32_t m_nField78;
    CPlainTriple m_triple7C;
    CMember88 m_member88;
    CMemberA4 m_memberA4;

    CResObj64CAB0();
};

CResObj64CAB0::CResObj64CAB0()
    : m_arr54(0) {
    m_nField78 = 0;
    m_fField04 = 1.0f;
    m_bField08 = 1;
}
