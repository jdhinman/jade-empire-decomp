// Function: je_anim_004e6030
// Address:  0x004e6030 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:49.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e6030
/*
 * Notes:
 * Animation/skeleton helper that tests whether the localized string at this+0x4E8 is non-empty or otherwise unequal to the compared literal. GetString(0) materializes a 12-byte CExoString temporary, Compare runs against the literal, the temporary is destroyed, and the method returns 1 when the compare result is nonzero. The thiscall method takes no stack arguments and returns the boolean in AL via setne. SEH state 0 covers Compare so a throw still destroys the temporary string. Modders changing the locstring at +0x4E8 change this predicate. A strref of -1 makes GetString copy the embedded text; any other strref pulls talk-table text first. Callers use the result as a yes/no gate before later skeleton work.
 */

#include "je_common.h"
class CExoString60 {
public:
    char* m_s;
    unsigned int m_n;
    int m_t;
    int Compare(const char* s);
    ~CExoString60();
};
class CExoLocString60 {
public:
    CExoString60 GetString(int bFlag);
};
class C4e6030 {
public:
    unsigned char m_pad[0x4e8];
    CExoLocString60 m_loc;
    int HasName();
};
int C4e6030::HasName() {
    int n = m_loc.GetString(0).Compare("x");
    return n != 0;
}
