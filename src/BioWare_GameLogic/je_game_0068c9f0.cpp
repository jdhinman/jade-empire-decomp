// Function: je_game_0068c9f0
// Address:  0x0068c9f0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:27.470Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068c9f0
/*
 * Notes:
 * Virtual destructor for a derived game object. MSVC writes the derived vtable, runs the user body which only calls a Cleanup method on this, then invokes the base destructor at EH state -1. The SEH frame is required because the base has a non-trivial destructor and Cleanup may throw. There is no extra member destructor in this listing, so the class either has no additional destructible members or they were already handled by Cleanup. ABI is thiscall, this in ECX, zero stack arguments, plain ret. The vtable store at [esi] distinguishes this from the non-virtual 79-byte panel destructors. Modders overriding this destructor must keep Cleanup side-effect order: Cleanup runs while the derived vtable is still installed, then the base destructor restores or tears down base state.
 */

struct Base {
    virtual ~Base();
};
struct Derived : Base {
    virtual ~Derived();
    void Cleanup();
};
Derived::~Derived() {
    Cleanup();
}
