// Function: je_game_00513fd0
// Address:  0x00513fd0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:52.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513fd0
/*
 * Notes:
 * Default constructor for a game/UI object derived from a 0x1f0-byte polymorphic base. It runs the base constructor, writes the derived vtable, constructs the member at +0x1f0, and returns this in EAX. EH state 0 is set after the base succeeds. Several UI and CRT callers construct this type, so the vtable and the +0x1f0 member must be valid on return. The member constructor is a distinct thiscall from the base constructor. Mods that change the base size must keep the member offset. Virtual destructors are required for the vtable store. Thiscall constructor, this in ECX, plain ret.
 */

class Base {
public:
    Base();
    virtual ~Base();
    unsigned char m_pad[0x1ec];
};
struct Member {
    Member();
    ~Member();
};
class Derived513fd0 : public Base {
public:
    Member m;
    Derived513fd0();
    virtual ~Derived513fd0();
};
Derived513fd0::Derived513fd0() {}
