// Function: je_ui_00534600
// Address:  0x00534600 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:27.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534600
/*
 * Notes:
 * Default constructor for a GUI menu object derived from a 0x514-byte polymorphic base. Construction order is base constructor, derived vtable write, member constructor at +0x514, return this in EAX. EH state 0 covers the member constructor so a throw unwinds the base. The listed caller builds this menu object and then uses virtual methods, so the derived vtable must be installed before return. The member at +0x514 is a distinct subobject with its own constructor, not a POD field. Mods that resize the base must keep +0x514. Virtual destructors on base and derived force the vtable store. Thiscall constructor, this in ECX, plain ret.
 */

class Base {
public:
    Base();
    virtual ~Base();
    unsigned char m_pad[0x510];
};
struct Member {
    Member();
    ~Member();
};
class Derived534600 : public Base {
public:
    Member m;
    Derived534600();
    virtual ~Derived534600();
};
Derived534600::Derived534600() {}
