// Function: je_render_00403270
// Address:  0x00403270 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:51:48.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403270
/*
 * Notes:
 * CRenderRes::~CRenderRes is the virtual destructor for a renderer resource/geometry class derived from CRenderResBase. It installs an EH guard at state 0, restores its vtable pointer, and unconditionally frees the buffer at offset +0xbc (m_pBC) via delete[]. It then checks the external-ownership flag at +0x68 (m_bExternal68): if non-zero, it simply zeroes the five buffer pointers at +0xa4, +0xac, +0x70, +0xb4, and +0xb0 without freeing them; otherwise, it frees all six heap buffers (+0xa4, +0xac, +0x70, +0xb0, +0xb4, +0xb8) via delete[] (combining their stack cleanup into add esp, 0x18) and nulls them. Both paths then clear m_pB8 (+0xb8) to null, reset the EH state to -1, and invoke CRenderResBase::~CRenderResBase. Modders injecting borrowed memory into these geometry/resource slots must set m_bExternal68 (+0x68) to non-zero to prevent double-frees.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CRenderResBase {
public:
    virtual ~CRenderResBase();
    uint8_t m_pad04[0x64];
    int32_t m_bExternal68;
    uint32_t m_pad6C;
    uint32_t* m_p70;
    uint8_t m_pad74[0x30];
    uint32_t* m_pA4;
    uint32_t m_padA8;
    uint32_t* m_pAC;
    uint32_t* m_pB0;
    uint32_t* m_pB4;
    uint32_t* m_pB8;
    uint32_t* m_pBC;
};

class CRenderRes : public CRenderResBase {
public:
    virtual ~CRenderRes();
};

CRenderRes::~CRenderRes() {
    delete[] m_pBC;
    if (m_bExternal68 != 0) {
        m_pA4 = 0;
        m_pAC = 0;
        m_p70 = 0;
        m_pB4 = 0;
        m_pB0 = 0;
    } else {
        delete[] m_pA4;
        m_pA4 = 0;
        delete[] m_pAC;
        m_pAC = 0;
        delete[] m_p70;
        m_p70 = 0;
        delete[] m_pB0;
        m_pB0 = 0;
        delete[] m_pB4;
        m_pB4 = 0;
        delete[] m_pB8;
    }
    m_pB8 = 0;
}
