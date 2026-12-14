// Function: je_game_004090b0
// Address:  0x004090b0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:52:00.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004090b0
/*
 * Notes:
 * MSVC-generated scalar deleting destructor thunk (CClientModule::ScalarDeletingDestructor) for a polymorphic BioWare game-logic class invoked through vtable slot 0 during virtual destruction.
 * 
 * Parameters and ABI:
 * - this (ECX, preserved in ESI and returned in EAX): pointer to the object being destroyed.
 * - nFlags ([esp+0x8] after push esi): MSVC deleting destructor bitmask; bit 0 (0x1) indicates the object's heap storage should be freed via global operator delete after destruction.
 * 
 * Algorithm and codegen:
 * - Preserves ESI, copies this into ESI, and invokes the class destructor directly (non-virtual call to CClientModule::~CClientModule).
 * - Tests bit 0 of nFlags (test BYTE PTR [esp+0x8], 0x1; je); when set, pushes ESI and calls global operator delete with caller-cleaned stack (add esp, 0x4).
 * - Moves ESI into EAX, restores ESI, and returns via ret 0x4 (__thiscall). When called with nFlags == 0 (e.g., stack or embedded destruction), skips operator delete while still running the full destructor body.
 */

class CClientModule {
public:
    virtual ~CClientModule();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CClientModule::ScalarDeletingDestructor(unsigned int nFlags)
{
    CClientModule::~CClientModule();
    if (nFlags & 1)
    {
        ::operator delete(this);
    }
    return this;
}
