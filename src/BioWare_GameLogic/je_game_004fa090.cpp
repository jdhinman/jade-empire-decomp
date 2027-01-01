// Function: je_game_004fa090
// Address:  0x004fa090 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:51.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004fa090
/*
 * Notes:
 * Default constructor for another CRes-derived game object. It constructs the 0xa0-byte resource base, writes the derived vtable at +0x00, constructs the member at +0xa0, and returns this. EH state 0 covers the member constructor. The listed caller allocates this resource and then uses virtual methods, so the derived vtable must be in place before return. This twin of 004a9530 differs only in which member constructor is invoked at +0xa0. Mods should not share a single constructor between the two types unless the member types truly match. Thiscall constructor, this in ECX, plain ret, returns this in EAX.
 */

class CResBase {
public:
    CResBase();
    virtual ~CResBase();
    unsigned char m_baseData[0x9c];
};
struct Member {
    Member();
    ~Member();
};
class Derived : public CResBase {
public:
    Member m;
    Derived();
    virtual ~Derived();
};
Derived::Derived() {}
