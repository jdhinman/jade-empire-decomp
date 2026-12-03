// Function: je_crt_0051d150
// Address:  0x0051d150 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:12:26.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d150
/*
 * Notes:
 * Constructor for a UI widget/control class (0xd4 bytes) taking a parent pointer stored at offset +0x28. It inlines its 0x28-byte polymorphic base constructor, zeroing a 4-dword block (+0x10 down to +0x4) plus +0x14/+0x18 and default-constructing a CExoString at +0x1c (je_crt_00653480). After installing its derived vtable, it initializes three 12-byte dynamic arrays at +0x30, +0x54, and +0x68, sets +0x40 and +0x44 to -1, constructs the embedded 0x44-byte subobject at +0x80 (je_ui_00529fa0), zeroes +0x74, and heap-allocates a 0xc4-byte helper at +0x60 via operator new (je_crt_006b27aa) and je_ui_00528630. Finally, it configures the flags bitfield at +0x48 (clearing bits 0,3,4,6..9 and setting bits 1 and 5 via (flags & 0xfffffc26) | 0x22), zeroes +0x2c, +0x3c, +0x4c, +0x7c, and +0xc4..+0xd0, sets float +0x50 to 1.0f (0x3f800000), byte +0x64 to 0xff (alpha/opacity), and +0x78 to 1. Modders creating or overriding UI widgets can reference these exact default flags, alpha, and scale values.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CBase04 {
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
    int32_t m_n10;

    CBase04() {
        m_n10 = 0;
        m_n0C = 0;
        m_n08 = 0;
        m_n04 = 0;
    }
};

struct CBase {
    CBase04 m_sub04;
    int32_t m_n14;
    int32_t m_n18;
    CExoString m_s1C;

    CBase() : m_n14(0), m_n18(0) {}
    virtual ~CBase();
};

struct CList {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CList() : m_pData(0), m_nCount(0), m_nAlloc(0) {}
    ~CList();
};

struct CListNoDtor {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CListNoDtor() : m_pData(0), m_nCount(0), m_nAlloc(0) {}
};

struct CSub80 {
    char m_pad[0x44];
    CSub80();
    ~CSub80();
};

struct CSubC4 {
    char m_pad[0xc4];
    CSubC4();
};

struct CDerived : public CBase {
    void* m_p28;
    int32_t m_n2C;
    CList m_list30;
    int32_t m_n3C;
    int32_t m_n40;
    int32_t m_n44;
    uint32_t m_b0 : 1;
    uint32_t m_b1 : 1;
    uint32_t m_b2 : 1;
    uint32_t m_b3 : 1;
    uint32_t m_b4 : 1;
    uint32_t m_b5 : 1;
    uint32_t m_b6 : 1;
    uint32_t m_b7 : 1;
    uint32_t m_b8 : 1;
    uint32_t m_b9 : 1;
    uint8_t m_b4C;
    float m_f50;
    CListNoDtor m_list54;
    CSubC4* m_p60;
    uint8_t m_b64;
    CList m_list68;
    int32_t m_n74;
    int32_t m_n78;
    int32_t m_n7C;
    CSub80 m_sub80;
    int32_t m_nC4;
    int32_t m_nC8;
    int32_t m_nCC;
    int32_t m_nD0;

    CDerived(void* pParent);
};

CDerived::CDerived(void* pParent)
    : m_n40(-1), m_n44(-1)
{
    m_n74 = 0;
    m_p60 = new CSubC4();
    m_p28 = pParent;
    m_n2C = 0;
    m_n3C = 0;
    m_b4C = 0;
    m_nC8 = 0;
    m_nD0 = 0;
    m_nC4 = 0;
    m_nCC = 0;
    m_n7C = 0;
    m_b0 = 0;
    m_b1 = 1;
    m_b3 = 0;
    m_b4 = 0;
    m_b5 = 1;
    m_b6 = 0;
    m_b7 = 0;
    m_b8 = 0;
    m_b9 = 0;
    m_f50 = 1.0f;
    m_b64 = 0xff;
    m_n78 = 1;
}
