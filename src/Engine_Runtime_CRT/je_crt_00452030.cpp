// Function: je_crt_00452030
// Address:  0x00452030 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:53:52.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00452030
/*
 * Notes:
 * Default constructor for a 0x44-byte engine item/descriptor entry inheriting from CItemBase. It first initializes m_nType00 at offset +0x00 from a global default type ID in the inlined base constructor, then default-constructs three consecutive 12-byte CExoString members at offsets +0x18, +0x24, and +0x30 across SEH unwind states 0, 1, and 2. In the constructor body, it updates m_nType00 from a second global type ID, zeroes five header fields (+0x08, +0x0c, +0x04, +0x14, +0x10), assigns default C-string literals to all three CExoString members via operator=(const char*), zeroes +0x3c, sets +0x40 to 1, and returns this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

extern uint32_t g_nDefaultType0;
extern uint32_t g_nDefaultType1;

class CItemBase {
public:
    uint32_t m_nType00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;

    CItemBase() : m_nType00(g_nDefaultType0) {}
};

class CItemEntry : public CItemBase {
public:
    CExoString m_s18;
    CExoString m_s24;
    CExoString m_s30;
    uint32_t m_nField3C;
    uint32_t m_nField40;

    CItemEntry();
};

CItemEntry::CItemEntry() {
    m_nType00 = g_nDefaultType1;
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField04 = 0;
    m_nField14 = 0;
    m_nField10 = 0;
    m_s18 = "";
    m_s24 = "";
    m_s30 = "";
    m_nField3C = 0;
    m_nField40 = 1;
}
