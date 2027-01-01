// Function: je_game_00479fc0
// Address:  0x00479fc0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:53.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479fc0
/*
 * Notes:
 * Constructor of a 0x44-byte game subobject embedded in larger handles. It default-constructs the CExoString at offset 0 and the CExoLocString at +0x1C, then sets +0x30 and +0x40 to 1, +0x34 and +0x38 to -2, and clears the locstring extra at +0x2C plus +0x3C. Both string members have destructors, so the SEH state advances after the first string. The constructor returns this. Callers include the handle constructor at 004fbf10, which embeds this object at +0x58. Modders must keep the 12-byte string, 16-byte pad, and 0x14-byte locstring layout; the -2 sentinels are compared later as unset ids. Changing the 1 flags alters default enabled state for whatever UI or journal field this object feeds.
 */

#include "je_common.h"
class CExoString79 {
public:
    CExoString79();
    ~CExoString79();
    char* m_s;
    unsigned int m_n;
    int m_t;
};
class CExoLocString79 {
public:
    CExoLocString79();
    ~CExoLocString79();
    char* m_s;
    unsigned int m_n;
    int m_t;
    int m_nStrRef;
    int m_nExtra;
};
class C479fc0 {
public:
    CExoString79 m_str0;
    unsigned char m_pad[0x1c - 12];
    CExoLocString79 m_loc;
    int m_n30;
    int m_n34;
    int m_n38;
    int m_n3c;
    int m_n40;
    C479fc0();
};
C479fc0::C479fc0() {
    m_n30 = 1;
    m_n40 = 1;
    m_n34 = -2;
    m_n38 = -2;
    m_loc.m_nExtra = 0;
    m_n3c = 0;
}
