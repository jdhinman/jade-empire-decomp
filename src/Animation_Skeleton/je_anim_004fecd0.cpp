// Function: je_anim_004fecd0
// Address:  0x004fecd0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:57.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fecd0
/*
 * Notes:
 * Derived::~Derived is an empty destructor whose work is entirely compiler-generated. The object is a 0x40-byte base plus a 12-byte CExoString at +0x40. Destruction runs the string destructor first, then the base destructor, which is the required reverse construction order. EH state 0 covers the string teardown; state -1 covers the base. The scalar deleting destructor caller at the listed caller site will invoke this complete destructor before optionally freeing the block. Mods that add members after the string must keep the string at +0x40 or the lea will destroy the wrong subobject. The base destructor is a distinct thiscall, not the string free helper, so replacing only the string type is not enough if the base layout changes. Thiscall, this in ECX, plain ret.
 */

struct CExoString {
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    ~CExoString();
};
struct Base {
    char m_pad[0x40];
    ~Base();
};
struct Derived : Base {
    CExoString m_name;
    ~Derived();
};
Derived::~Derived() {}
