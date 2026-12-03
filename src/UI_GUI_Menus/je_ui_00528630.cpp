// Function: je_ui_00528630
// Address:  0x00528630 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:34:26.887Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528630
/*
 * Notes:
 * CUIWidget528630::CUIWidget528630 (0x00528630, 241 bytes) constructs a derived UI widget (size >= 0xc4 bytes) inheriting from CUIWidgetBase (0x58 bytes: vtable at +0x00, 16-byte CRect at +0x04 zeroed in reverse field order, and a 0x44-byte sub-object at +0x14 constructed by 0x00529fa0 under EH state 0). After installing the derived vtable, it constructs an embedded 0x58-byte sub-object m_sub58 at +0x58 (0x00526970) passing three default-constructed 16-byte CResRef temporaries, mode 2, flag 0, alpha 1.0f, white color CVector3(1, 1, 1), and 0. In the body it zeroes m_bFieldC0 (+0xc0) and m_nFieldB0..m_nFieldBC (+0xb0..+0xbc), stores this into m_sub58.m_pOwner (+0x50 relative to m_sub58), and initializes three 16-byte sub-blocks at +0x20, +0x30, and +0x40 via InitA (0x00526a30), InitB (0x00526ad0), and InitC (0x00526b70). Modders customizing this widget default color or initial resource refs can adjust the constructor arguments to 0x00526970.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CResRef {
    int32_t m_nData[4];
    CResRef();
};

struct CVector3 {
    float x, y, z;
    CVector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct CSubObj14 {
    int32_t m_data[0x44 / 4];
    CSubObj14();
};

struct CRect {
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    int32_t m_nField10;

    CRect() {
        m_nField10 = 0;
        m_nField0C = 0;
        m_nField08 = 0;
        m_nField04 = 0;
    }
};

struct CUIWidgetBase {
    virtual ~CUIWidgetBase();

    CRect m_rect;
    CSubObj14 m_sub14;

    CUIWidgetBase() {}
};

struct CUIWidget528630;

struct CSubObj58 {
    int32_t m_pad00[8];
    int32_t m_arr20[4];
    int32_t m_arr30[4];
    int32_t m_arr40[4];
    CUIWidget528630* m_pOwner;
    int32_t m_pad54;

    CSubObj58(const CResRef& r1, const CResRef& r2, const CResRef& r3,
              int32_t nMode, int32_t nFlag, float fVal, const CVector3& vCol, int32_t nZero);
    void InitA(void* pMem, int32_t nFlag);
    void InitB(void* pMem, int32_t nFlag);
    void InitC(void* pMem, int32_t nFlag);

    void BindOwner(CUIWidget528630* pOwner) {
        m_pOwner = pOwner;
        InitA(m_arr20, 1);
        InitB(m_arr30, 1);
        InitC(m_arr40, 1);
    }
};

struct CUIWidget528630 : public CUIWidgetBase {
    CSubObj58 m_sub58;
    int32_t m_nFieldB0;
    int32_t m_nFieldB4;
    int32_t m_nFieldB8;
    int32_t m_nFieldBC;
    uint8_t m_bFieldC0;

    CUIWidget528630();
};

CUIWidget528630::CUIWidget528630()
    : m_sub58(CResRef(), CResRef(), CResRef(), 2, 0, 1.0f, CVector3(1.0f, 1.0f, 1.0f), 0) {
    m_bFieldC0 = 0;
    m_nFieldB4 = 0;
    m_nFieldB8 = 0;
    m_nFieldBC = 0;
    m_nFieldB0 = 0;
    m_sub58.BindOwner(this);
}
