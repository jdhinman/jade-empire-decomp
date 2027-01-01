// Function: je_crt_00556e70
// Address:  0x00556e70 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:49.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556e70
/*
 * Notes:
 * Default constructor for a large GUI panel derived from a 0x4cc-byte polymorphic base. Construction order is base constructor, derived vtable write at +0x00, then CExoString default constructor at +0x4cc. EH state 0 is live after the base is built so a throw in the string constructor unwinds the base. The function returns this in EAX. Callers construct these panels during UI setup. The string at +0x4cc is the panel's owned text buffer; it starts empty. Mods that shrink the base must keep the string at +0x4cc. Virtual destructors on base and derived are required for the vtable store. Thiscall constructor, this in ECX, plain ret.
 */

class Base {
public:
    Base();
    virtual ~Base();
    unsigned char m_pad[0x4c8];
};
class CExoString {
public:
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    CExoString();
    ~CExoString();
};
class Derived : public Base {
public:
    CExoString m_name;
    Derived();
    virtual ~Derived();
};
Derived::Derived() {}
