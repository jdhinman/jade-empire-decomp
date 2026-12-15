// Function: je_game_004ad720
// Address:  0x004ad720 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:09:50.299Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad720
/*
 * Notes:
 * CGameObject::GetObjectResource (0x004ad720, 67 bytes, BioWare_GameLogic.cpp) extracts the object-type/category bits from a game object's packed identifier and forwards a lookup request to the global application manager's resource table, returning the resulting value-type struct via hidden sret pointer.
 * 
 * Signature & ABI:
 * - __thiscall member function (this in ECX) returning a value-type struct (`CResRef` / >8-byte struct via hidden `sret` pointer at `[esp+0x4]`) with 4 additional 32-bit stack arguments (`nArg1..nArg4`), callee-cleaned (`ret 0x14`), returning the `sret` pointer in EAX.
 * 
 * Key struct offsets & globals:
 * - CGameObject+0x08 (m_nObjectId): 32-bit packed object handle/bitfield.
 * - g_nObjectTypeMask (0x006e8340 = 0x07F80000): bitmask selecting bits 19..26 of `m_nObjectId`.
 * - g_nObjectTypeShift (0x006e8344 = 0x13 = 19): right-shift count applied after masking.
 * - g_pAppManager (0x0076c924)+0xA0 (m_pResourceTable): subsystem pointer whose __thiscall method at 0x004614b0 performs the lookup.
 * 
 * Algorithm & codegen notes:
 * 1. Computes `nType = (m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift`.
 * 2. Forwards `(sret, nType, nArg1, nArg2, nArg3, nArg4)` directly to `g_pAppManager->m_pResourceTable->ResolveEntry(...)` without creating a temporary copy (NRVO/direct sret forwarding).
 * 3. MSVC 7.1 (/O2 /Oy) preserves `sret` in `ESI` across the call and returns `ESI` in `EAX`.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

class CResourceTable {
public:
    CResRef ResolveEntry(uint32_t nType, uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CResourceTable* m_pResourceTable;
};

extern CAppManager* g_pAppManager;

class CGameObject {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_nObjectId;

    CResRef GetObjectResource(uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4);
};

CResRef CGameObject::GetObjectResource(uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4) {
    return g_pAppManager->m_pResourceTable->ResolveEntry(
        (m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift,
        nArg1,
        nArg2,
        nArg3,
        nArg4);
}
