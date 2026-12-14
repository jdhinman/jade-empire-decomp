// Function: je_ui_0054acd0
// Address:  0x0054acd0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:05:18.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054acd0
/*
 * Notes:
 * CGuiConversationReplyPanel::ScalarDeletingDestructor is the compiler-generated MSVC 7.1 virtual deleting destructor thunk (vtable slot 0) for the Aurora Engine branching conversation reply panel class (CGuiConversationReplyPanel) in the Jade Empire client subsystem. Using the __thiscall calling convention with the object instance pointer passed in ECX and a single 32-bit flag word uFlags passed on the stack ([esp+0x8] after saving ESI), it preserves ESI, copies this into ESI, invokes the non-virtual class destructor CGuiConversationReplyPanel::~CGuiConversationReplyPanel to release owned child widgets, texture handles, and UI event bindings, and then tests bit 0 of uFlags (uFlags & 1). When bit 0 is set (standard scalar delete expressions), it calls global operator delete(this) to return the heap allocation to the CRT allocator and cleans the 4-byte cdecl argument from the stack. When bit 0 is clear (in-place or base-subobject destruction), heap deallocation is skipped. Finally, it returns the original object pointer in EAX, restores ESI, and exits with ret 0x4. Modders extending or hooking CGuiConversationReplyPanel lifecycle teardown should hook the underlying destructor rather than this thunk if they also need to intercept stack-allocated or embedded instances.
 */

class CGuiConversationReplyPanel {
public:
    ~CGuiConversationReplyPanel();
    void* ScalarDeletingDestructor(unsigned int uFlags);
};

void* CGuiConversationReplyPanel::ScalarDeletingDestructor(unsigned int uFlags) {
    this->~CGuiConversationReplyPanel();
    if (uFlags & 1) {
        operator delete(this);
    }
    return this;
}
