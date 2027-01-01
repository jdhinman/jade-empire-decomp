// Function: je_crt_00530670
// Address:  0x00530670 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:37.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530670
/*
 * Notes:
 * OnEvent at 0x00530670 is a thiscall handler with two stack arguments and ret 8. It ignores the first argument and, when the second argument is at least 1, constructs a temporary 12-byte engine string by calling MakeName, forwards that string to ApplyName, and destroys the temporary. The 0xC local frame is exactly the string object. SEH protects the temporary if ApplyName throws. This is the same ApplyName entry used by SetName at 0x0052FC30. Modders changing the event threshold must keep the signed compare against 1 and the second-argument slot.
 */

#include "je_common.h"

class BioString {
public:
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    BioString();
    BioString(const BioString& other);
    ~BioString();
};

class Owner30670 {
public:
    BioString MakeName();
    void ApplyName(const BioString& s);
    void OnEvent(int nUnused, int nEvent);
};

void Owner30670::OnEvent(int nUnused, int nEvent) {
    if (nEvent >= 1) {
        ApplyName(MakeName());
    }
}
