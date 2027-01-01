// Function: je_anim_00538010
// Address:  0x00538010 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:28.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00538010
/*
 * Notes:
 * Animation object constructor. Layout is three dwords at +0x00/+0x04/+0x08 followed by two 12-byte CExoString members at +0x0c and +0x18. Only +0x08 is cleared to zero; +0x00 and +0x04 are left uninitialized for the caller or a later setter. The two strings are default-constructed empty. EH state 0 is written after the first string is built so a throw in the second constructor destroys the first string. The function returns this in EAX. Mods that assume the whole header is zeroed will mis-read +0x00/+0x04. Keep the strings packed at +0x0c and +0x18. Thiscall constructor, this in ECX, plain ret.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString();
    ~CExoString();
};
struct Obj538010 {
    int m_n00;
    int m_n04;
    int m_n08;
    CExoString m_s0c;
    CExoString m_s18;
    Obj538010();
};
Obj538010::Obj538010() : m_n08(0) {
}
