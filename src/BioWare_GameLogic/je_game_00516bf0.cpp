// Function: je_game_00516bf0
// Address:  0x00516bf0 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:27:52.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00516bf0
/*
 * Notes:
 * CGuiControlDesc::operator= performs member-wise copy assignment for a polymorphic Jade Empire GUI control descriptor class (ret 0x4, returning *this in eax while leaving the vtable pointer at +0x0 untouched).
 * 
 * Starting at offset +0x4, it copies the 16-byte SGuiBounds rectangle (4 contiguous 32-bit integers) followed by two 32-bit scalar fields at +0x14 and +0x18. It then invokes CExoString::operator= on the 12-byte string member at +0x1c, copies the 32-bit scalar at +0x28, and invokes the sub-array assignment operator on the 12-byte member at +0x2c.
 * 
 * At offset +0x38, it copies six sequential 1-bit unsigned bitfields (masks 0x1, 0x2, 0x4, 0x8, 0x10, and 0x20), preserving all higher bits of the word. Next, it copies three 32-bit integers (+0x3c, +0x40, +0x44), two 8-bit flags (+0x48, +0x49), and two 32-bit integers (+0x4c, +0x50), before delegating the trailing sub-object at +0x54 to its own operator=. Under MSVC 7.1 (/O2), the compiler advances the source pointer edi by +0x54 immediately after the first bitfield mask so the remaining bitfield and scalar reads use negative displacements ([edi-0x1c] through [edi-0x4]) and edi can be pushed directly for the final member assignment call.
 */

struct SGuiBounds {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

struct CExoStringObj {
    unsigned char m_data[0xc];
    CExoStringObj& operator=(const CExoStringObj& rhs);
};

struct CSubArrayObj {
    unsigned char m_data[0xc];
    CSubArrayObj& operator=(const CSubArrayObj& rhs);
};

struct CSubTailObj {
    unsigned char m_data[0x10];
    CSubTailObj& operator=(const CSubTailObj& rhs);
};

class CGuiElementBase {
public:
    virtual ~CGuiElementBase();
};

class CGuiControlDesc : public CGuiElementBase {
public:
    SGuiBounds m_Bounds;
    int m_nField14;
    int m_nField18;
    CExoStringObj m_sText;
    int m_nField28;
    CSubArrayObj m_aItems;
    unsigned int m_bFlag0 : 1;
    unsigned int m_bFlag1 : 1;
    unsigned int m_bFlag2 : 1;
    unsigned int m_bFlag3 : 1;
    unsigned int m_bFlag4 : 1;
    unsigned int m_bFlag5 : 1;
    int m_nField3C;
    int m_nField40;
    int m_nField44;
    unsigned char m_bByte48;
    unsigned char m_bByte49;
    int m_nField4C;
    int m_nField50;
    CSubTailObj m_Tail;

    CGuiControlDesc& operator=(const CGuiControlDesc& rhs);
};

CGuiControlDesc& CGuiControlDesc::operator=(const CGuiControlDesc& rhs) {
    m_Bounds = rhs.m_Bounds;
    m_nField14 = rhs.m_nField14;
    m_nField18 = rhs.m_nField18;
    m_sText = rhs.m_sText;
    m_nField28 = rhs.m_nField28;
    m_aItems = rhs.m_aItems;
    m_bFlag0 = rhs.m_bFlag0;
    m_bFlag1 = rhs.m_bFlag1;
    m_bFlag2 = rhs.m_bFlag2;
    m_bFlag3 = rhs.m_bFlag3;
    m_bFlag4 = rhs.m_bFlag4;
    m_bFlag5 = rhs.m_bFlag5;
    m_nField3C = rhs.m_nField3C;
    m_nField40 = rhs.m_nField40;
    m_nField44 = rhs.m_nField44;
    m_bByte48 = rhs.m_bByte48;
    m_bByte49 = rhs.m_bByte49;
    m_nField4C = rhs.m_nField4C;
    m_nField50 = rhs.m_nField50;
    m_Tail = rhs.m_Tail;
    return *this;
}
