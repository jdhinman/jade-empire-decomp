// Function: je_ui_005240f0
// Address:  0x005240f0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:01:34.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005240f0
/*
 * Notes:
 * MSVC-generated scalar deleting destructor thunk (CGuiListBox::ScalarDeletingDestructor) for a polymorphic BioWare GUI control class invoked through vtable slot 0 during virtual destruction.
 * 
 * Parameters and ABI:
 * - this (ECX, preserved in ESI and returned in EAX): pointer to the GUI control instance being destroyed.
 * - nFlags ([esp+0x8] after push esi): MSVC deleting destructor bitmask; bit 0 (0x1) indicates the object's heap allocation should be freed via global operator delete after destruction.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this into ESI, and invokes CGuiListBox::~CGuiListBox() via direct non-virtual call.
 * - Tests bit 0 of nFlags (test BYTE PTR [esp+0x8], 0x1; je); when set, pushes ESI and invokes global operator delete with caller stack cleanup (add esp, 0x4).
 * - Returns this in EAX, restores ESI, and returns via ret 0x4 (__thiscall). When nFlags == 0, skips deallocation while executing the full destructor.
 */

class CGuiListBox {
public:
    virtual ~CGuiListBox();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CGuiListBox::ScalarDeletingDestructor(unsigned int nFlags)
{
    CGuiListBox::~CGuiListBox();
    if (nFlags & 1)
    {
        ::operator delete(this);
    }
    return this;
}
