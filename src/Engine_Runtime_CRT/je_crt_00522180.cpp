// Function: je_crt_00522180
// Address:  0x00522180 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:23:50.355Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522180
/*
 * Notes:
 * CGuiDerived::CGuiDerived constructs a 0x2a8-byte GUI widget derived from the 0xb4-byte CGuiBase class. After invoking CGuiBase::CGuiBase(), it installs an EH guard at state 0, sets its derived vtable pointer, and constructs three embedded sub-widgets in declaration order while advancing the EH state byte from 1 to 2: a 0xc4-byte widget at +0xb4 and two 0x98-byte widgets at +0x178 and +0x210. In the constructor body, it clears bit 0 of the flag word at +0xb0 (m_flagsB0 &= ~1) and bit 4 of the flag word at +0x38 (m_flags38 &= ~0x10), then zeroes four consecutive 32-bit fields at +0x98, +0x9c, +0xa0, and +0xa4 before returning this. Modders inspecting this GUI widget's initial state can use these exact offsets for the embedded sub-widgets and cleared base-class flag bits.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiBase {
public:
    CGuiBase();
    virtual ~CGuiBase();
    uint8_t m_pad04[0x34];
    uint32_t m_flags38;
    uint8_t m_pad3C[0x5c];
    uint32_t m_f98;
    uint32_t m_f9C;
    uint32_t m_fA0;
    uint32_t m_fA4;
    uint8_t m_padA8[0x08];
    uint32_t m_flagsB0;
};

class CGuiSubC4 {
public:
    uint8_t m_pad00[0xc4];
    CGuiSubC4();
    ~CGuiSubC4();
};

class CGuiSub98 {
public:
    uint8_t m_pad00[0x98];
    CGuiSub98();
    ~CGuiSub98();
};

class CGuiDerived : public CGuiBase {
public:
    CGuiSubC4 m_subB4;
    CGuiSub98 m_sub178;
    CGuiSub98 m_sub210;

    CGuiDerived();
};

CGuiDerived::CGuiDerived() {
    m_flagsB0 &= ~1u;
    m_flags38 &= ~0x10u;
    m_f98 = 0;
    m_f9C = 0;
    m_fA0 = 0;
    m_fA4 = 0;
}
