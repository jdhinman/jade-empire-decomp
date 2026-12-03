// Function: je_game_00686240
// Address:  0x00686240 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:37:19.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686240
/*
 * Notes:
 * CGameObj686240::CGameObj686240 (0x00686240, 217 bytes) constructs a polymorphic game subsystem object (size >= 0xd4 bytes). It installs the class vtable at +0x00, invokes the sub-object constructor at +0x14, zero-initializes a 12-byte inline sub-object at +0x40, and initializes two 12-byte CBuffer sub-objects at +0x54 and +0x60 whose destructors establish EH unwind states 0 and 1 prior to invoking the sub-object constructor at +0x70. In the constructor body it emits two inline rep stosd/rep stosb memset calls over m_buf54 (m_pData at +0x54, m_nSize at +0x5c) and m_buf60 (m_pData at +0x60, m_nSize at +0x68), clears all scalar fields across +0x04..+0x10, +0x25, +0x28..+0x3c, +0x4c..+0x50, +0x6c, and +0xd0, sets the sentinel field at +0xcc to -1, and sets the active flag byte at +0x24 to 1. Note that because both buffers are zeroed with m_nSize = 0 right after construction, the memsets are no-ops unless a derived or customized CBuffer constructor pre-allocates storage.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void* memset(void* dst, int val, uint32_t count);

struct CMember14 {
    int32_t m_nData[4];
    CMember14();
};

struct CMember40 {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;

    CMember40() : m_nField00(0), m_nField04(0), m_nField08(0) {}
};

struct CBuffer {
    void* m_pData;
    int32_t m_nField04;
    uint32_t m_nSize;

    CBuffer() {
        m_nField04 = 0;
        m_nSize = 0;
        m_pData = 0;
    }
    ~CBuffer();
};

struct CMember70 {
    int32_t m_nData[23];
    CMember70();
};

struct CGameObj686240 {
    virtual ~CGameObj686240();

    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    int32_t m_nField10;
    CMember14 m_member14;
    uint8_t m_bField24;
    uint8_t m_bField25;
    uint8_t m_nPad26[2];
    int32_t m_nField28;
    int32_t m_nField2C;
    int32_t m_nField30;
    int32_t m_nField34;
    int32_t m_nField38;
    int32_t m_nField3C;
    CMember40 m_member40;
    int32_t m_nField4C;
    int32_t m_nField50;
    CBuffer m_buf54;
    CBuffer m_buf60;
    int32_t m_nField6C;
    CMember70 m_member70;
    int32_t m_nFieldCC;
    int32_t m_nFieldD0;

    CGameObj686240();
};

CGameObj686240::CGameObj686240() {
    memset(m_buf54.m_pData, 0, m_buf54.m_nSize);
    memset(m_buf60.m_pData, 0, m_buf60.m_nSize);
    m_nField04 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField10 = 0;
    m_bField25 = 0;
    m_nField2C = 0;
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField3C = 0;
    m_nField4C = 0;
    m_nField50 = 0;
    m_nField6C = 0;
    m_nFieldD0 = 0;
    m_nField28 = 0;
    m_nFieldCC = -1;
    m_bField24 = 1;
}
