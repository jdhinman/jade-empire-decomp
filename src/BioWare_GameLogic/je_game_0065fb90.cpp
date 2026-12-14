// Function: je_game_0065fb90
// Address:  0x0065fb90 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:18:46.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fb90
/*
 * Notes:
 * MSVC-generated scalar deleting destructor thunk (CExoFileArchive::ScalarDeletingDestructor) for a polymorphic BioWare Aurora engine class invoked through vtable slot 0 during virtual destruction.
 * 
 * Parameters and ABI:
 * - this (ECX, preserved in ESI and returned in EAX): pointer to the object being destroyed.
 * - nFlags ([esp+0x8] after push esi): MSVC deleting destructor bitmask; bit 0 (0x1) indicates the object's heap allocation should be freed via global operator delete after destruction.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this into ESI, and invokes CExoFileArchive::~CExoFileArchive() via direct non-virtual call.
 * - Tests bit 0 of nFlags (test BYTE PTR [esp+0x8], 0x1; je); when set, pushes ESI and invokes global operator delete with caller stack cleanup (add esp, 0x4).
 * - Returns this in EAX, restores ESI, and returns via ret 0x4 (__thiscall). When nFlags == 0, skips deallocation while executing the full destructor.
 */

class CExoFileArchive {
public:
    virtual ~CExoFileArchive();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CExoFileArchive::ScalarDeletingDestructor(unsigned int nFlags)
{
    CExoFileArchive::~CExoFileArchive();
    if (nFlags & 1)
    {
        ::operator delete(this);
    }
    return this;
}
