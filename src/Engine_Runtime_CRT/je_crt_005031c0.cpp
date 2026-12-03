// Function: je_crt_005031c0
// Address:  0x005031c0 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:50:27.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005031c0
/*
 * Notes:
 * CSoundObj::CSoundObj constructs a 0xc8-byte sound/audio object. It inline-initializes a 12-byte list header at +0x00 (advancing EH state to 0), copies a global initializer value into +0x18 (m_f18), and constructs two 12-byte CExoString members at +0x44 and +0x58 plus a 0x5c-byte audio subobject at +0x64 across EH states 1..3. In the constructor body (likely an inlined Reset helper), it conditionally frees m_list00.m_pData (+0x08) and clears m_nAlloc (+0x04), zeroes m_nNum (+0x00), sets sentinel values -1 at +0x0c and +0x20, sets default modes 1 at +0x28, 3 at +0x34, and 2 at +0x54, assigns an empty string to m_s44, zeroes remaining scalar fields (+0x10..+0x40, +0x50, +0xc0, +0xc4), and increments the global instance counter g_nCount.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sz);
};

class CList00 {
public:
    uint32_t m_nNum;
    uint32_t m_nAlloc;
    void* m_pData;

    CList00() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CList00();
};

class CAudioSub5C {
public:
    uint8_t m_pad[0x5c];
    CAudioSub5C();
    ~CAudioSub5C();
};

extern uint32_t g_nInitVal;
extern uint32_t g_nCount;

class CSoundObj {
public:
    CList00 m_list00;
    int32_t m_f0C;
    uint32_t m_f10;
    uint32_t m_f14;
    uint32_t m_f18;
    uint32_t m_f1C;
    int32_t m_f20;
    uint32_t m_f24;
    uint32_t m_f28;
    uint32_t m_f2C;
    uint32_t m_f30;
    uint32_t m_f34;
    uint32_t m_f38;
    uint32_t m_f3C;
    uint32_t m_f40;
    CExoString m_s44;
    uint32_t m_f50;
    uint32_t m_f54;
    CExoString m_s58;
    CAudioSub5C m_sub64;
    uint32_t m_fC0;
    uint32_t m_fC4;

    CSoundObj();
};

CSoundObj::CSoundObj()
    : m_f18(g_nInitVal)
{
    if (m_list00.m_pData) {
        delete[] m_list00.m_pData;
        m_list00.m_pData = 0;
        m_list00.m_nAlloc = 0;
    }
    m_list00.m_nNum = 0;
    m_f0C = -1;
    m_f10 = 0;
    m_f14 = 0;
    m_f20 = -1;
    m_f1C = 0;
    m_f38 = 0;
    m_f3C = 0;
    m_f40 = 0;
    m_f24 = 0;
    m_f2C = 0;
    m_f30 = 0;
    m_f28 = 1;
    m_f34 = 3;
    m_s44 = "";
    m_f50 = 0;
    m_fC0 = 0;
    m_fC4 = 0;
    m_f54 = 2;
    g_nCount++;
}
