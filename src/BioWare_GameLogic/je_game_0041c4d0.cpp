// Function: je_game_0041c4d0
// Address:  0x0041c4d0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:54:13.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041c4d0
/*
 * Notes:
 * MSVC-generated scalar deleting destructor thunk (CClientPlaceable::ScalarDeletingDestructor) for a polymorphic BioWare game-logic class invoked through vtable slot 0 during virtual destruction.
 * 
 * Parameters and ABI:
 * - this (ECX, preserved in ESI and returned in EAX): pointer to the object being destroyed.
 * - nFlags ([esp+0x8] after push esi): MSVC deleting destructor bitmask; bit 0 (0x1) indicates the object's heap storage should be freed via global operator delete after destruction.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this into ESI, and directly calls CClientPlaceable::~CClientPlaceable().
 * - Tests bit 0 of nFlags (test BYTE PTR [esp+0x8], 0x1; je); when set, pushes ESI and invokes global operator delete with add esp, 0x4 cleanup.
 * - Moves ESI to EAX, pops ESI, and returns via ret 0x4 (__thiscall). When nFlags == 0, executes only the destructor without freeing memory.
 */

class CClientPlaceable {
public:
    virtual ~CClientPlaceable();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CClientPlaceable::ScalarDeletingDestructor(unsigned int nFlags)
{
    CClientPlaceable::~CClientPlaceable();
    if (nFlags & 1)
    {
        ::operator delete(this);
    }
    return this;
}
