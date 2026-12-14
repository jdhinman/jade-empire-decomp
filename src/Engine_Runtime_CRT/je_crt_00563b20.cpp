// Function: je_crt_00563b20
// Address:  0x00563b20 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:08:49.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563b20
/*
 * Notes:
 * CGuiArenaChallengePanel::ScalarDeletingDestructor is the compiler-generated MSVC 7.1 virtual deleting destructor thunk (vtable slot 0) for the Aurora Engine Imperial Arena challenge selection panel class (CGuiArenaChallengePanel) in the Jade Empire UI subsystem. Using the __thiscall calling convention with the object instance pointer passed in ECX and a single 32-bit flag word uFlags passed on the stack ([esp+0x8] after saving ESI), it preserves ESI, copies this into ESI, invokes the non-virtual class destructor CGuiArenaChallengePanel::~CGuiArenaChallengePanel to release owned child widgets, texture handles, and UI event bindings, and then tests bit 0 of uFlags (uFlags & 1). When bit 0 is set (standard scalar delete expressions), it calls global operator delete(this) to return the heap allocation to the CRT allocator and cleans the 4-byte cdecl argument from the stack. When bit 0 is clear (in-place or base-subobject destruction), heap deallocation is skipped. Finally, it returns the original object pointer in EAX, restores ESI, and exits with ret 0x4. Modders extending or hooking CGuiArenaChallengePanel lifecycle teardown should hook the underlying destructor rather than this thunk if they also need to intercept stack-allocated or embedded instances.
 */

class CGuiArenaChallengePanel {
public:
    ~CGuiArenaChallengePanel();
    void* ScalarDeletingDestructor(unsigned int uFlags);
};

void* CGuiArenaChallengePanel::ScalarDeletingDestructor(unsigned int uFlags) {
    this->~CGuiArenaChallengePanel();
    if (uFlags & 1) {
        operator delete(this);
    }
    return this;
}
