// Function: je_crt_00518750
// Address:  0x00518750 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:07:04.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518750
/*
 * Notes:
 * This constructor builds a typed runtime object. It zeros eight integer fields from +0x00 through +0x1c, constructs a 12-byte string at +0x20 from a global name, zeros the flag at +0x2c, constructs a tail subobject at +0x30, then writes type 2 into the first dword. The string and tail both have destructors, so the function uses an SEH frame; EH state becomes 0 around tail construction. Layout is base fields through +0x2c, then the tail. Callers at 0x004ab540 and 0x004c5580 treat the result as a thiscall object returning this in EAX. The +0x2c field is a base-class integer, not a derived POD sitting between two derived members, which is why its store is not scheduled after the tail constructor setup. The function takes this in ECX, uses a plain ret, and returns the object pointer.
 */

class BioStr187 {
public:
    char* m_s;
    unsigned m_n;
    unsigned m_tag;
    BioStr187(const char* s);
    ~BioStr187();
};
class Tail187 {
public:
    Tail187();
    ~Tail187();
    int m_x;
};
class Base18750 {
public:
    int m_nType;
    int m_n04;
    int m_n08;
    int m_n0c;
    int m_n10;
    int m_n14;
    int m_n18;
    int m_n1c;
    BioStr187 m_sName;
    int m_nField2c;
    Base18750();
};
class Obj18750 : public Base18750 {
public:
    Tail187 m_tail;
    Obj18750();
};
extern const char g_szName187[];
Base18750::Base18750()
    : m_nType(0),
      m_n04(0),
      m_n08(0),
      m_n0c(0),
      m_n10(0),
      m_n14(0),
      m_n18(0),
      m_n1c(0),
      m_sName(g_szName187),
      m_nField2c(0) {}
Obj18750::Obj18750() {
    m_nType = 2;
}
