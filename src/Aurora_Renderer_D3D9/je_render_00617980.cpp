// Function: je_render_00617980
// Address:  0x00617980 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:40:58.833Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617980
/*
 * Notes:
 * Constructor for a derived renderer/scene-graph node inheriting from a 0x54-byte base node (CBase). It initializes two 3-float CVector members at +0x54 and +0x60 to zero, constructs five dynamic CExoArrayList containers at +0x6c, +0x78, +0x84, +0x90, and +0xc8 via inline Allocate(0) with full C++ EH unwind states 0..4, and sets default rendering parameters in the constructor body: four 1.0f floats at +0xac, +0xb0, +0xb4, and +0xc0, a 0.5f float at +0xb8, and four cleared boolean flags at +0xa0, +0xa8, +0xbc, and +0xc4. Useful for modders inspecting renderer node layouts, default blend/scale/fade factors, and dynamic vertex/attribute array offsets.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CExoArrayList {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);

    CExoArrayList(int32_t nSize = 0) {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(nSize);
    }

    ~CExoArrayList();
};

struct CBase {
    char m_pad4[0x54 - 4];

    CBase(void* pArg);
    virtual ~CBase();
};

struct CDerived : public CBase {
    CVector m_v54;
    CVector m_v60;
    CExoArrayList m_arr6C;
    CExoArrayList m_arr78;
    CExoArrayList m_arr84;
    CExoArrayList m_arr90;
    int32_t m_n9C;
    uint8_t m_bA0;
    char m_padA1[7];
    uint8_t m_bA8;
    char m_padA9[3];
    float m_fAC;
    float m_fB0;
    float m_fB4;
    float m_fB8;
    uint8_t m_bBC;
    char m_padBD[3];
    float m_fC0;
    uint8_t m_bC4;
    char m_padC5[3];
    CExoArrayList m_arrC8;

    CDerived(void* pArg);
};

CDerived::CDerived(void* pArg)
    : CBase(pArg) {
    m_fAC = 1.0f;
    m_fB0 = 1.0f;
    m_fB4 = 1.0f;
    m_fC0 = 1.0f;
    m_bA0 = 0;
    m_bA8 = 0;
    m_bBC = 0;
    m_bC4 = 0;
    m_fB8 = 0.5f;
}
