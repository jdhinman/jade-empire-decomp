// Function: je_crt_004a9530
// Address:  0x004a9530 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:45.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a9530
/*
 * Notes:
 * Default constructor for a CRes-derived object. The 0xa0-byte polymorphic base is constructed first by the shared CResBase constructor, then the derived vtable pointer is written at +0x00, then the member at +0xa0 is constructed. EH state 0 is set after the base constructor succeeds so a throw in the member constructor unwinds the base. The function returns this in EAX. The listed caller allocates this resource type and expects the vtable to already point at the derived table before any virtual call. Mods that change the base size must keep the member at +0xa0 or the lea will construct into the wrong offset. Both base and derived need virtual destructors so the vtable store is emitted; a non-polymorphic rewrite would drop that store and break dispatch. Thiscall constructor, this in ECX, plain ret.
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
