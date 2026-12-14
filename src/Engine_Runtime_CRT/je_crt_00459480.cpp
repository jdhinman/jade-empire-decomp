// Function: je_crt_00459480
// Address:  0x00459480 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:21:47.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459480
/*
 * Notes:
 * MSVC-generated scalar deleting destructor thunk (CExoTimerCallback::ScalarDeletingDestructor) for a polymorphic BioWare Aurora interface/base class with a trivial empty virtual destructor, invoked via vtable slot 0.
 * 
 * Parameters and ABI:
 * - this (ECX, preserved in ESI and returned in EAX): pointer to the polymorphic object being destroyed.
 * - nFlags ([esp+0x4] before push esi): MSVC deleting destructor bitmask; bit 0 (0x1) indicates heap deallocation via global operator delete.
 * 
 * Algorithm and codegen:
 * - Tests bit 0 of nFlags immediately at entry (test BYTE PTR [esp+0x4], 0x1), saves ESI, copies this into ESI, and writes the class vtable pointer to [esi] (inlined trivial ~CExoTimerCallback() body).
 * - Branches on the saved zero flag (je) to skip operator delete when nFlags & 1 == 0; otherwise pushes ESI and calls global operator delete with add esp, 0x4 cleanup.
 * - Returns this in EAX, restores ESI, and returns via ret 0x4 (__thiscall).
 */

class CExoTimerCallback {
public:
    virtual ~CExoTimerCallback() {}
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CExoTimerCallback::ScalarDeletingDestructor(unsigned int nFlags)
{
    CExoTimerCallback::~CExoTimerCallback();
    if (nFlags & 1)
    {
        ::operator delete(this);
    }
    return this;
}
