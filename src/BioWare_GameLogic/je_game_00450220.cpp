// Function: je_game_00450220
// Address:  0x00450220 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:46:37.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450220
/*
 * Notes:
 * Role & Subsystem:
 * MSVC-generated scalar deleting destructor (`scalar deleting destructor') for a polymorphic BioWare Aurora game entity class (CGameEntity::~CGameEntity) in BioWare_GameLogic.cpp. Occupies vtable slot 0 at 0x6e58a8, restores the class vtable, invokes the cleanup helper ReleaseResources (0x44fa00), and conditionally frees this via operator delete (0x6b2306) when bit 0 of the deletion flags is set.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the CGameEntity instance being destroyed.
 *   - Offset +0x00: Virtual table pointer (restored to 0x6e58a8 prior to calling ReleaseResources).
 * - __flags ([esp+0x4]): Compiler-supplied deletion bitmask; bit 0 (0x1) indicates a heap delete expression requiring operator delete(this).
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, resets [this] to CGameEntity's vtable (0x6e58a8) so any virtual calls inside ReleaseResources resolve to CGameEntity, calls ReleaseResources() (0x44fa00), checks (__flags & 1) and calls operator delete(this) (0x6b2306) if set, then returns this in EAX.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) inlines ~CGameEntity() into its scalar deleting destructor thunk, preserving the vtable write before call 0x44fa00 (because ReleaseResources is an external non-inline member call), testing BYTE PTR [esp+0x8], 1 for conditional deallocation, and returning via ret 0x4.
 */

class CGameEntity {
public:
    void ReleaseResources() throw();
    virtual ~CGameEntity() throw();
};

CGameEntity::~CGameEntity() throw() {
    ReleaseResources();
}
