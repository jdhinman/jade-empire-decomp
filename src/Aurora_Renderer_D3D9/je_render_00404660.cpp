// Function: je_render_00404660
// Address:  0x00404660 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:28.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404660
/*
 * Notes:
 * Destructor for a small renderer object with a 4-byte header at +0 and a destructible member at +4. The body loads a global manager pointer into ECX and calls Unregister with the address of the +4 member. After that the compiler destroys the member. The SEH frame exists because the member has a non-trivial destructor; EH state 0 covers the Unregister call, then state -1 covers member destruction. There is no vtable rewrite, so the destructor is non-virtual. ABI is thiscall, this in ECX, no stack arguments, plain ret. The this pointer is saved at [esp+4] for unwind funclets. Modders must keep the +4 member offset; Unregister receives that subobject address, not the outer this. If the global manager pointer is null this would crash, so the original code assumes the manager is live during renderer teardown.
 */

struct Member {
    ~Member();
};
struct Mgr {
    void Unregister(Member* m);
};
extern Mgr* g_mgr;
struct Obj {
    int header;
    Member m;
    ~Obj();
};
Obj::~Obj() {
    g_mgr->Unregister(&m);
}
