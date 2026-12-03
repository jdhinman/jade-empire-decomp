// Function: je_crt_0058b430
// Address:  0x0058b430 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:25:25.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b430
/*
 * Notes:
 * CGuiPanel898::~CGuiPanel898 is the non-virtual destructor for a 0x898-byte GUI panel derived from the 0xd4-byte base panel CGuiBase. It installs an EH frame starting at state 4 and unwinds five embedded member subobjects in reverse construction order while stepping the EH state byte from 3 down to 0: a 4-byte helper member at +0x894 followed by four consecutive 0x1f0-byte GUI sub-widgets at +0x6a4, +0x4b4, +0x2c4, and +0xd4. Finally, it resets the EH state to -1 and calls the base destructor CGuiBase::~CGuiBase. Modders examining this four-widget GUI panel in memory can address each 0x1f0-byte sub-widget directly at these stride-aligned offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiBase {
public:
    ~CGuiBase();
    uint8_t m_pad00[0xd4];
};

class CGuiSub1F0 {
public:
    uint8_t m_pad00[0x1f0];
    ~CGuiSub1F0();
};

class CSub4 {
public:
    uint32_t m_val;
    ~CSub4();
};

class CGuiPanel898 : public CGuiBase {
public:
    CGuiSub1F0 m_subD4;
    CGuiSub1F0 m_sub2C4;
    CGuiSub1F0 m_sub4B4;
    CGuiSub1F0 m_sub6A4;
    CSub4 m_sub894;

    ~CGuiPanel898();
};

CGuiPanel898::~CGuiPanel898() {
}
