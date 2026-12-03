// Function: je_crt_00533920
// Address:  0x00533920 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:08:18.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533920
/*
 * Notes:
 * CGuiPanel878::~CGuiPanel878 is the virtual destructor for a 0x878-byte GUI panel class derived from a 0xd4-byte base panel (CGuiBase). Upon entry, it installs an EH frame at state 5 and restores the class vtable pointer before null-checking and deleting the owned polymorphic child object pointer stored at offset +0x84c via its virtual scalar deleting destructor (vtable slot 0 with flag 1). It then unwinds five embedded member subobjects in reverse construction order while stepping the EH state from 4 down to 0: two 12-byte CExoString instances at +0x86c and +0x860, two 0x2c4-byte composite GUI sub-widgets at +0x588 and +0x2c4, and a 0x1f0-byte sub-widget at +0xd4. Finally, it resets the EH state to -1 and invokes the base destructor CGuiBase::~CGuiBase. Modders extending or hooking this panel layout must preserve ownership semantics of the +0x84c child pointer to avoid double-free or leaks on panel teardown.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CChildObj {
public:
    virtual ~CChildObj();
};

class CGuiBase {
public:
    virtual ~CGuiBase();
    uint8_t m_pad04[0xd0];
};

class CGuiSub1F0 {
public:
    ~CGuiSub1F0();
    uint8_t m_pad00[0x1f0];
};

class CGuiSub2C4 {
public:
    ~CGuiSub2C4();
    uint8_t m_pad00[0x2c4];
};

class CExoString {
public:
    ~CExoString();
    uint32_t m_a, m_b, m_c;
};

class CGuiPanel878 : public CGuiBase {
public:
    CGuiSub1F0 m_subD4;
    CGuiSub2C4 m_sub2C4;
    CGuiSub2C4 m_sub588;
    CChildObj* m_pChild84C;
    uint8_t m_pad850[0x10];
    CExoString m_s860;
    CExoString m_s86C;

    virtual ~CGuiPanel878();
};

CGuiPanel878::~CGuiPanel878() {
    delete m_pChild84C;
}
