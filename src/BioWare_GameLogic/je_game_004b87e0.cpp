// Function: je_game_004b87e0
// Address:  0x004b87e0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:09:48.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b87e0
/*
 * Notes:
 * Synchronizes a cached 32-bit state field on a game-logic creature/entity object from its linked owner state sub-object.
 * 
 * Role and subsystem: Part of the BioWare Aurora/Odyssey gameplay logic layer (BioWare_GameLogic.cpp). Called from the entity update path (VA 0x004ebfd0) to refresh a local cached value from an associated descriptor or owner state block before subsequent combat or state checks.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking only the implicit this pointer in ECX and returning void. Reads the sub-object pointer m_pOwnerState at offset 0x1c of this, dereferences the 32-bit field m_nStateValue at offset 0xe8 of that sub-object, and stores the loaded value into m_nCachedStateValue at offset 0x4cc of this.
 * 
 * Algorithm and invariants: Performs an unconditional single-word copy (m_nCachedStateValue = m_pOwnerState->m_nStateValue) with no null-pointer guard; callers must ensure m_pOwnerState at this+0x1c is initialized and valid prior to invocation.
 * 
 * Compiler codegen: Under MSVC 7.1 /O2 /Oy, compiles to a 16-byte leaf routine (4 instructions: mov eax,[ecx+0x1c]; mov edx,[eax+0xe8]; mov [ecx+0x4cc],edx; ret) with zero stack frame overhead and no callee-saved register spills.
 */

struct COwnerStateData {
    unsigned char m_pad00[0xe8];
    uint32_t m_nStateValue;
};

class CServerCreatureState {
public:
    unsigned char m_pad00[0x1c];
    COwnerStateData* m_pOwnerState;
    unsigned char m_pad20[0x4ac];
    uint32_t m_nCachedStateValue;

    void SyncCachedStateValue();
};

void CServerCreatureState::SyncCachedStateValue() {
    m_nCachedStateValue = m_pOwnerState->m_nStateValue;
}
