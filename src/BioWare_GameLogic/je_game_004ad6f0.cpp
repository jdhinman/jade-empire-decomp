// Function: je_game_004ad6f0
// Address:  0x004ad6f0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:52.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad6f0
/*
 * Notes:
 * Role & Subsystem:
 * Handle-resolution accessor (`CGameObjectRef::ResolveObject`) in `BioWare_GameLogic.cpp` that extracts an 8-bit table/category index from a packed 32-bit object handle at `this + 0x08` and looks up the corresponding entry in the global game engine's object table at `g_pGameEngine + 0xA0`.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to `CGameObjectRef`.
 * - `this + 0x08`: `m_nPackedHandle` (`uint32_t`) — packed handle containing an 8-bit field in bits 19..26.
 * - `g_nHandleIndexMask` (`0x006E8340`, `uint32_t`): bitmask `0x07F80000` selecting bits 19..26.
 * - `g_nHandleIndexShift` (`0x006E8344`, `uint32_t`): right-shift count `0x13` (19).
 * - `g_pGameEngine` (`0x0076C924`, `CGameEngine*`): global engine singleton whose `m_pObjectTable` pointer resides at offset `0xA0`.
 * - Return (`EAX`, `void*`): pointer to the resolved table entry returned by `CGameObjectTable::GetEntry` (`0x004608C0`).
 * 
 * Algorithm & Side Effects:
 * Reads `m_nPackedHandle` from `[ecx + 0x08]`, masks it with `g_nHandleIndexMask` (`0x07F80000`), and logically right-shifts by `g_nHandleIndexShift` (19) to produce `nIndex` in `[0, 255]`. Loads `pTable = g_pGameEngine->m_pObjectTable` (`[g_pGameEngine + 0xA0]`) and returns `pTable->GetEntry(nIndex)` (`0x004608C0`). Read-only lookup with no side effects.
 * 
 * Edge Cases & Invariants:
 * Assumes `g_pGameEngine` (`0x0076C924`) and `g_pGameEngine->m_pObjectTable` (`+0xA0`) are initialized and non-null. Because the mask is `0x07F80000` and shift is `19`, the extracted `uint32_t` index is always in `0..255`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), assigning `pTable = g_pGameEngine->m_pObjectTable` into a local variable after computing `nIndex` keeps `nIndex` live in `EAX` while `g_pGameEngine` and `m_pObjectTable` are dereferenced through `ECX` (`mov ecx, ds:<addr>; mov ecx, [ecx+0xa0]`), followed by `push eax; call <rel>; ret` with zero stack frame.
 */

#include "je_common.h"

extern uint32_t g_nHandleIndexMask;
extern uint32_t g_nHandleIndexShift;

class CGameObjectTable {
public:
    void* GetEntry(uint32_t nIndex);
};

class CGameEngine {
public:
    unsigned char m_aHeader[0xA0];
    CGameObjectTable* m_pObjectTable;
};

extern CGameEngine* g_pGameEngine;

class CGameObjectRef {
public:
    unsigned char m_aHeader[0x8];
    uint32_t m_nPackedHandle;

    void* ResolveObject();
};

void* CGameObjectRef::ResolveObject() {
    uint32_t nIndex = (m_nPackedHandle & g_nHandleIndexMask) >> g_nHandleIndexShift;
    CGameObjectTable* pTable = g_pGameEngine->m_pObjectTable;
    return pTable->GetEntry(nIndex);
}
