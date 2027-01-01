// Function: je_crt_004d8da0
// Address:  0x004d8da0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:26.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8da0
/*
 * Notes:
 * Virtual destructor for a polymorphic object with a 12-byte-style member at +0x20. On entry MSVC installs the fs:0 SEH frame, saves this, and writes the derived vtable pointer at [esi]. The destructor body then calls a Cleanup method on this at EH state 0. After that the compiler destroys the +0x20 member and restores the EH chain. The member offset implies a 0x1c-byte gap after the vtable and any scalar fields before +0x20. Because the destructor is virtual, derived vtable rewrite happens automatically; the Cleanup call is the only user-authored statement. ABI is thiscall, this in ECX, no stack arguments, plain ret. Modders adding more members with destructors must keep +0x20 stable or the lea displacement changes. If Cleanup throws, unwind still destroys the +0x20 member.
 */

struct Member {
    ~Member();
};
struct Obj {
    virtual ~Obj();
    void Cleanup();
    char pad[0x20-4];
    Member m;
};
Obj::~Obj() {
    Cleanup();
}
