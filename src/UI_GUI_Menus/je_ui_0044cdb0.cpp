// Function: je_ui_0044cdb0
// Address:  0x0044cdb0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:35:13.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044cdb0
/*
 * Notes:
 * Default constructor for a 0x84-byte GUI entry data record. It first runs the inlined constructor of an embedded 0x14-byte CTaggedString at offset +0x08, constructing its 12-byte CExoString and setting its trailing fields (+0x14 = -1, +0x18 = 1) while entering SEH state 0. It then default-constructs seven consecutive 12-byte CExoString members at offsets +0x24, +0x30, +0x3c, +0x48, +0x54, +0x60, and +0x6c, stepping through SEH unwind states 1..6. Finally, the constructor body zeroes integer fields at +0x1c, +0x20, +0x7c, and +0x80, sets the active flag byte at +0x78 to 1, sets header IDs +0x00 to -1 and +0x04 to -2 (0xfffffffe), and returns this. Modders reversing UI list/entry structures can use this layout to map all eight string fields and default sentinel values.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CTaggedString {
public:
    CExoString m_sText;
    int32_t m_nId;
    int32_t m_nFlag;

    CTaggedString() {
        m_nId = -1;
        m_nFlag = 1;
    }
};

class CGuiEntryData {
public:
    int32_t m_nField00;
    int32_t m_nField04;
    CTaggedString m_tag08;
    int32_t m_nField1C;
    int32_t m_nField20;
    CExoString m_s24;
    CExoString m_s30;
    CExoString m_s3C;
    CExoString m_s48;
    CExoString m_s54;
    CExoString m_s60;
    CExoString m_s6C;
    uint8_t m_bFlag78;
    uint8_t m_pad79[3];
    int32_t m_nField7C;
    int32_t m_nField80;

    CGuiEntryData();
};

CGuiEntryData::CGuiEntryData() {
    m_nField1C = 0;
    m_nField20 = 0;
    m_nField7C = 0;
    m_nField80 = 0;
    m_bFlag78 = 1;
    m_nField00 = -1;
    m_nField04 = -2;
}
