// Function: je_crt_0056eea0
// Address:  0x0056eea0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:34.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056eea0
/*
 * Notes:
 * Non-virtual destructor for a composite object with a 0xd8-byte base and two 0x22c-byte container members. The first container sits at +0x0d8 and the second at +0x304. Both are torn down by 0x00522120, and the base is finished by 0x0051e490. Reverse order is +0x304, then +0x0d8, then the base. The empty body still produces an SEH frame because the members have non-trivial destructors; EH states run 1, 0, -1. Caller 0x0056ee80 is the deleting wrapper. The 0x22c size is the known GUI control-container stride used elsewhere in the CRT/UI cluster, so this type is likely a small dialog that embeds two of those containers on a 0xd8 base. Do not shrink the containers: the second destructor lea depends on the 0x22c size of the first.
 */

class Base_0056eea0 {
public:
    ~Base_0056eea0();
    unsigned char pad[0xd8];
};
class Mid_0056eea0 {
public:
    ~Mid_0056eea0();
    unsigned char pad[0x22c];
};
class Cls_0056eea0 : public Base_0056eea0 {
public:
    Mid_0056eea0 m_a;
    Mid_0056eea0 m_b;
    ~Cls_0056eea0();
};
Cls_0056eea0::~Cls_0056eea0() {}
