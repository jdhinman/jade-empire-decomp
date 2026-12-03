// Function: je_crt_0055b070
// Address:  0x0055b070 (309 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:46:01.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055b070
/*
 * Notes:
 * Destructor at 0x0055b070 (Engine_Runtime_CRT.cpp) for a derived UI panel class inheriting from the 0xd4-byte base panel destroyed at 0x0051e490. It installs its vtable, runs panel teardown via 0x0055a970, deletes the owned heap object at this+0x10dc (invoking 0x00680150 and operator delete) and zeroes the pointer, then destroys its 11 member sub-objects in reverse declaration order under EH states 0xa down to 0x0: a 12-byte engine string at +0x10bc, two dynamically allocated array buffers at +0x10b4 and +0x10a8, seven identical 0x1f0-byte widget controls at +0xea0 down to +0x300 (destroyed via 0x00513df0), and a 0x22c-byte control container at +0xd4 (destroyed via 0x00522120), before calling the base panel destructor. Modders extending or inspecting this menu screen layout can map its seven uniform widget slots directly from +0x300 through +0xea0.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    ~CString0C();
};

struct CSubD4 {
    int32_t m_pad[139];
    ~CSubD4();
};

struct CWidget {
    int32_t m_pad[124];
    ~CWidget();
};

struct CSimpleBuf {
    int32_t* m_pData;
    int32_t m_nCount;
    ~CSimpleBuf() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

struct CSimpleBufC {
    int32_t* m_pData;
    int32_t m_nCount;
    int32_t m_nCap;
    ~CSimpleBufC() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

struct CSub10DC {
    ~CSub10DC();
};

struct CBasePanel {
    int32_t m_pad[52];
    virtual ~CBasePanel();
};

struct CDerivedPanel : CBasePanel {
    CSubD4 m_subD4;
    CWidget m_w0;
    CWidget m_w1;
    CWidget m_w2;
    CWidget m_w3;
    CWidget m_w4;
    CWidget m_w5;
    CWidget m_w6;
    int32_t m_pad1090[6];
    CSimpleBufC m_buf10A8;
    CSimpleBuf m_buf10B4;
    CString0C m_s10BC;
    int32_t m_pad10C8[5];
    CSub10DC* m_p10DC;
    void Cleanup();
    virtual ~CDerivedPanel();
};

CDerivedPanel::~CDerivedPanel() {
    Cleanup();
    delete m_p10DC;
    m_p10DC = 0;
}
