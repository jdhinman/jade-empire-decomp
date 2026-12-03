// Function: je_anim_004a78f0
// Address:  0x004a78f0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:24:27.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a78f0
/*
 * Notes:
 * CAnimDerived::CAnimDerived constructs a derived animation object inheriting from the 0xc8-byte CAnimBase class. After invoking CAnimBase::CAnimBase(), it installs an EH guard at state 0, sets its derived vtable pointer, and constructs four embedded member subobjects in declaration order while stepping the EH state byte from 1 to 3: two 12-byte CExoString instances at +0xc8 and +0xd4, a 0x14-byte CStrSlot at +0xe0 (embedding a CExoString followed by m_nId initialized to -1 at +0xec and m_nFlag initialized to 1 at +0xf0), and an animation subobject CAnimSub at +0xf4. Modders inspecting or extending this animation class can rely on these exact member offsets and default sentinel values (-1, 1) for the +0xe0 string slot.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

class CStrSlot {
public:
    CExoString m_str;
    int32_t m_nId;
    int32_t m_nFlag;

    CStrSlot() : m_nId(-1), m_nFlag(1) {}
};

class CAnimSub {
public:
    CAnimSub();
    ~CAnimSub();
};

class CAnimBase {
public:
    CAnimBase();
    virtual ~CAnimBase();
    uint8_t m_pad04[0xc4];
};

class CAnimDerived : public CAnimBase {
public:
    CExoString m_sC8;
    CExoString m_sD4;
    CStrSlot m_slotE0;
    CAnimSub m_subF4;

    CAnimDerived();
};

CAnimDerived::CAnimDerived() {
}
