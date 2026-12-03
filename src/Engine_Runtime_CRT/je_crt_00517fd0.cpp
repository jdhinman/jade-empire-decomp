// Function: je_crt_00517fd0
// Address:  0x00517fd0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:15:08.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517fd0
/*
 * Notes:
 * CGuiCompositePanel::~CGuiCompositePanel is the virtual destructor for a large composite GUI panel derived from the 0xd4-byte base CGuiBase. It installs an EH frame starting at state 5, restores its vtable pointer, and unwinds six embedded member subobjects in reverse construction order while stepping the EH state byte from 4 down to 0: a trailing resource/handle subobject at +0xcf4, two 0x1f0-byte GUI sub-widgets at +0xad8 and +0x8e8, a 4-byte helper member at +0x8e4, an embedded 0x54c-byte CGuiDialogPanel at +0x398, and a 0x2c4-byte GUI sub-widget at +0xd4. Finally, it resets the EH state to -1 and invokes the base destructor CGuiBase::~CGuiBase. Modders inspecting or extending this panel's memory layout can rely on these exact subobject offsets when locating child dialog or widget controls in memory.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CGuiBase {
public:
    virtual ~CGuiBase();
    uint8_t m_pad04[0xd0];
};

class CGuiSub2C4 {
public:
    ~CGuiSub2C4();
    uint8_t m_pad00[0x2c4];
};

class CGuiDialogPanel {
public:
    ~CGuiDialogPanel();
    uint8_t m_pad00[0x54c];
};

class CSub4 {
public:
    ~CSub4();
    uint32_t m_val;
};

class CGuiSub1F0 {
public:
    ~CGuiSub1F0();
    uint8_t m_pad00[0x1f0];
};

class CSubCF4 {
public:
    ~CSubCF4();
    uint32_t m_val;
};

class CGuiCompositePanel : public CGuiBase {
public:
    CGuiSub2C4 m_subD4;
    CGuiDialogPanel m_sub398;
    CSub4 m_sub8E4;
    CGuiSub1F0 m_sub8E8;
    CGuiSub1F0 m_subAD8;
    uint8_t m_padCC8[0x2c];
    CSubCF4 m_subCF4;

    virtual ~CGuiCompositePanel();
};

CGuiCompositePanel::~CGuiCompositePanel() {
}
