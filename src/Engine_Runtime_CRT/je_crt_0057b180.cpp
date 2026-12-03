// Function: je_crt_0057b180
// Address:  0x0057b180 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:45:03.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b180
/*
 * Notes:
 * CGuiPanel2404::~CGuiPanel2404 is the non-virtual destructor for a 0x2404-byte composite GUI panel derived from the 0xd4-byte base panel CGuiBase. It installs an EH frame starting at state 9 and destroys ten embedded member subobjects in reverse declaration order while stepping the EH state byte from 8 down to 0: a null-checked dynamic array at +0x23f8 (freed via delete[]), a 0x2c4-byte sub-widget at +0x2124, five consecutive 0x54c-byte CGuiDialogPanel sub-panels at +0x1bd8, +0x168c, +0x1140, +0xbf4, and +0x6a8, and three consecutive 0x1f0-byte sub-widgets at +0x4b8, +0x2c8, and +0xd8. Finally, it resets the EH state to -1 and invokes CGuiBase::~CGuiBase. Modders examining this multi-tab/multi-dialog panel in memory can address each embedded dialog panel directly using these exact 0x54c-byte stride offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CGuiBase {
public:
    uint8_t m_pad00[0xd4];
    ~CGuiBase();
};

class CGuiSub1F0 {
public:
    uint8_t m_pad00[0x1f0];
    ~CGuiSub1F0();
};

class CGuiDialogPanel {
public:
    uint8_t m_pad00[0x54c];
    ~CGuiDialogPanel();
};

class CGuiSub2C4 {
public:
    uint8_t m_pad00[0x2c4];
    ~CGuiSub2C4();
};

class CCheckedArray {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CCheckedArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CGuiPanel2404 : public CGuiBase {
public:
    uint32_t m_padD4;
    CGuiSub1F0 m_subD8;
    CGuiSub1F0 m_sub2C8;
    CGuiSub1F0 m_sub4B8;
    CGuiDialogPanel m_sub6A8;
    CGuiDialogPanel m_subBF4;
    CGuiDialogPanel m_sub1140;
    CGuiDialogPanel m_sub168C;
    CGuiDialogPanel m_sub1BD8;
    CGuiSub2C4 m_sub2124;
    uint32_t m_pad23E8[4];
    CCheckedArray m_arr23F8;

    ~CGuiPanel2404();
};

CGuiPanel2404::~CGuiPanel2404() {
}
