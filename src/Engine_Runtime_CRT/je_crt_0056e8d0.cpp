// Function: je_crt_0056e8d0
// Address:  0x0056e8d0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:08:57.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e8d0
/*
 * Notes:
 * CGuiCutsceneLetterboxOverlay::ScalarDeletingDestructor is the compiler-generated MSVC 7.1 virtual deleting destructor thunk (vtable slot 0) for the Aurora Engine cinematic letterbox framing overlay class (CGuiCutsceneLetterboxOverlay) in the Jade Empire UI subsystem. Using the __thiscall calling convention with the object instance pointer passed in ECX and a single 32-bit flag word uFlags passed on the stack ([esp+0x8] after saving ESI), it preserves ESI, copies this into ESI, invokes the non-virtual class destructor CGuiCutsceneLetterboxOverlay::~CGuiCutsceneLetterboxOverlay to release owned child widgets, texture handles, and UI event bindings, and then tests bit 0 of uFlags (uFlags & 1). When bit 0 is set (standard scalar delete expressions), it calls global operator delete(this) to return the heap allocation to the CRT allocator and cleans the 4-byte cdecl argument from the stack. When bit 0 is clear (in-place or base-subobject destruction), heap deallocation is skipped. Finally, it returns the original object pointer in EAX, restores ESI, and exits with ret 0x4. Modders extending or hooking CGuiCutsceneLetterboxOverlay lifecycle teardown should hook the underlying destructor rather than this thunk if they also need to intercept stack-allocated or embedded instances.
 */

class CGuiCutsceneLetterboxOverlay {
public:
    ~CGuiCutsceneLetterboxOverlay();
    void* ScalarDeletingDestructor(unsigned int uFlags);
};

void* CGuiCutsceneLetterboxOverlay::ScalarDeletingDestructor(unsigned int uFlags) {
    this->~CGuiCutsceneLetterboxOverlay();
    if (uFlags & 1) {
        operator delete(this);
    }
    return this;
}
