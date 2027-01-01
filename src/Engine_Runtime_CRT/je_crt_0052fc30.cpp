// Function: je_crt_0052fc30
// Address:  0x0052fc30 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:36.162Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fc30
/*
 * Notes:
 * SetName at 0x0052FC30 receives a 12-byte engine string by value, which is why the callee pops 12 bytes. It assigns that string into the owner member at +0x1748, then calls ApplyName with the same string, and finally destroys the by-value argument. The UI caller at 0x0053D210 uses this to commit a typed name onto the panel. SEH state 0 covers the live by-value argument until the destructor runs. Modders changing the string type size must keep ret 0xC and the +0x1748 member offset. The method is thiscall with three dword stack slots making up the string.
 */

#include "je_common.h"

class BioString {
public:
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    BioString();
    BioString(const BioString& other);
    BioString& operator=(const BioString& other);
    ~BioString();
};

class Owner2fc30 {
public:
    char pad[0x1748];
    BioString m_sName;
    void ApplyName(const BioString& s);
    void SetName(BioString s);
};

void Owner2fc30::SetName(BioString s) {
    m_sName = s;
    ApplyName(s);
}
