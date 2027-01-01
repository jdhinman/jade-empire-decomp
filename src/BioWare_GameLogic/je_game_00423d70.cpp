// Function: je_game_00423d70
// Address:  0x00423d70 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:34:42.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423d70
/*
 * Notes:
 * Constructor of a game object that owns a resource name and two strings. CResRef at offset 0 is 16 bytes, CExoString at +0x10 is 12 bytes, and CExoLocString at +0x1C is 0x14 bytes. The locstring constructor calls the CExoString base constructor then sets strref to -1 and extra to 1, which means use the embedded string rather than a talk-table id. The trailing word at +0x30 and ints at +0x34/+0x38 are cleared. Both string members have destructors, so SEH state becomes 0 after the plain string is built. The constructor returns this. Caller 0042db10 constructs this object during AI setup. Modders must keep the -1 strref default; a zero strref would make GetString look up talk-table entry 0.
 */

#include "je_common.h"
class CResRef23 {
public:
    CResRef23();
    unsigned char m_data[16];
};
class CExoString23 {
public:
    CExoString23();
    ~CExoString23();
    char* m_s;
    unsigned int m_n;
    int m_t;
};
class CExoLocString23 : public CExoString23 {
public:
    int m_nStrRef;
    int m_nExtra;
    CExoLocString23() {
        m_nStrRef = -1;
        m_nExtra = 1;
    }
    ~CExoLocString23();
};
class C423d70 {
public:
    CResRef23 m_res;
    CExoString23 m_str;
    CExoLocString23 m_loc;
    unsigned short m_w30;
    int m_n34;
    int m_n38;
    C423d70();
};
C423d70::C423d70() {
    m_w30 = 0;
    m_n34 = 0;
    m_n38 = 0;
}
