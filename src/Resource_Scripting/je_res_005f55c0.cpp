// Function: je_res_005f55c0
// Address:  0x005f55c0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:38.802Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f55c0
/*
 * Notes:
 * This constructor builds a resource holder. The base subobject writes the base vtable, constructs the 16-byte CResRef at +0x0c, clears +0x08, assigns the empty resource name through operator= which returns a 16-byte temporary, then clears +0x04. After the base is complete, EH state becomes 0, the derived vtable is stored, +0x1c is cleared, and Load is called with the caller pointer and flag 0. Layout: vptr at +0, ints at +4 and +8, CResRef at +0x0c, derived field at +0x1c. The function is thiscall with one stack argument and ret 4, returning this in EAX. Declared virtual destructors keep the SEH frame. Callers treat the object as a loadable resource wrapper whose name starts empty until Load fills it. The empty-name assignment is a base-constructor responsibility, which is why the derived vtable store is delayed until Load is about to run.
 */

class CResRef5f55c0 {
public:
    unsigned int m_a;
    unsigned int m_b;
    unsigned int m_c;
    unsigned int m_d;
    CResRef5f55c0();
    CResRef5f55c0 operator=(const char* sz);
};
extern const char g_szEmpty5f55c0[];
class CResBase5f55c0 {
public:
    virtual ~CResBase5f55c0();
    int m_n04;
    int m_n08;
    CResRef5f55c0 m_ref;
    CResBase5f55c0();
};
class CResHolder5f55c0 : public CResBase5f55c0 {
public:
    int m_n1c;
    void Load(void* p, int n);
    virtual ~CResHolder5f55c0();
    CResHolder5f55c0(void* p);
};
CResHolder5f55c0::~CResHolder5f55c0() {}
CResBase5f55c0::CResBase5f55c0() {
    m_n08 = 0;
    m_ref = g_szEmpty5f55c0;
    m_n04 = 0;
}
CResHolder5f55c0::CResHolder5f55c0(void* p) {
    m_n1c = 0;
    Load(p, 0);
}
