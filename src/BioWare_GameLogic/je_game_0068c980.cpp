// Function: je_game_0068c980
// Address:  0x0068c980 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:21:31.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c980
/*
 * Notes:
 * Constructor for a derived game object whose polymorphic base occupies 0x170 bytes. MSVC calls the base constructor first, writes the derived vtable at [esi], zeros the two dwords at +0x170 and +0x174, then calls an Init method on this. The SEH frame is present because the base has a non-trivial destructor; EH state 0 is stored after the base constructor returns and before Init, so a throw from Init unwinds the base. The constructor returns this in EAX. ABI is thiscall, this in ECX, no stack arguments, plain ret. Modders extending this class must keep the 0x170 base size so the two zeroed fields stay at +0x170/+0x174. Init runs with the derived vtable already installed, so virtual calls from Init dispatch to the derived class. The two zeroed fields are likely pointers or handles that start empty.
 */

struct Base {
    virtual ~Base();
    char pad[0x170-4];
    Base();
};
struct Derived : Base {
    int a;
    int b;
    Derived();
    void Init();
};
Derived::Derived() {
    a = 0;
    b = 0;
    Init();
}
