// Function: je_game_0044d200
// Address:  0x0044d200 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:16:20.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d200
/*
 * Notes:
 * CStringEntry::~CStringEntry is a non-virtual destructor for a 0x78-byte game data record containing eight embedded 12-byte CExoString fields. It installs an EH frame starting at state 6 and destroys the strings in reverse declaration order while stepping the EH state byte from 5 down to 0: seven contiguous CExoString members at offsets +0x6c, +0x60, +0x54, +0x48, +0x3c, +0x30, and +0x24, followed by resetting the EH state to -1 and destroying the leading CExoString at +0x08 (leaving 8 bytes of scalar header fields at +0x00..+0x07 and 16 bytes of scalar fields at +0x14..+0x23). Modders reading or cloning this game data record in memory must deep-copy or properly destroy all eight CExoString slots to avoid heap corruption or memory leaks.
 */

typedef unsigned int uint32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

class CStringEntry {
public:
    uint32_t m_pad00[2];
    CExoString m_s08;
    uint32_t m_pad14[4];
    CExoString m_s24;
    CExoString m_s30;
    CExoString m_s3C;
    CExoString m_s48;
    CExoString m_s54;
    CExoString m_s60;
    CExoString m_s6C;

    ~CStringEntry();
};

CStringEntry::~CStringEntry() {
}
