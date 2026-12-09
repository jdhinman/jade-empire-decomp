// Function: je_game_00461740
// Address:  0x00461740 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:03:05.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461740
/*
 * Notes:
 * Dispatches an object-ID operation on the game object registry (`CGameObjectArray::DispatchByObjectType`) to one of nine per-type sub-pools based on the upper 5-bit object type tag, returning status code `8` for unsupported object types.
 * 
 * Subsystem & Key Offsets:
 * - Part of the BioWare Aurora game object registry (`BioWare_GameLogic.cpp`), `__thiscall uint8_t CGameObjectArray::DispatchByObjectType(const CObjectId& objId)` (`ret 0x4`).
 * - Extracts the object type tag via `(objId.m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift` using globals `g_nObjectTypeMask` (`0x006e8338`, value `0xf8000000`) and `g_nObjectTypeShift` (`0x006e833c`, value `27` / `0x1b`).
 * - Contains nine contiguous `0x18`-byte `CObjectTypePool` members starting at offset `+0x34`:
 *   - Case `2`: `+0x34`, Case `4`: `+0x4c`, Case `9`: `+0x64`, Case `11`: `+0x7c`, Case `12`: `+0x94`, Case `13`: `+0xac`, Case `8`: `+0xc4`, Case `14`: `+0xdc`, Case `15`: `+0xf4`.
 * - Each valid case tail-calls `CObjectTypePool::LookupOrRemove` (`0x00461040`); cases `3, 5, 6, 7, 10` and out-of-range tags (`< 2` or `> 15`) return `8` (`OBJECT_ARRAY_BAD_TYPE`).
 * 
 * Compiler Codegen Notes:
 * - Ordering the nine switch cases as `2, 4, 12, 13, 9, 11, 8, 14, 15` emits the exact 14-entry dense jump table (`ecx = nType - 2; cmp ecx, 0xd; ja`) and sibling tail-call `jmp` stubs in identical order (41/41 exact).
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

struct CObjectId {
    uint32_t m_nId;
};

struct CObjectTypePool {
    uint8_t m_pad00[0x18];
    uint8_t LookupOrRemove(const CObjectId& objId);
};

struct CGameObjectArray {
    uint8_t m_pad00[0x34];
    CObjectTypePool m_pool2;
    CObjectTypePool m_pool4;
    CObjectTypePool m_pool9;
    CObjectTypePool m_pool11;
    CObjectTypePool m_pool12;
    CObjectTypePool m_pool13;
    CObjectTypePool m_pool8;
    CObjectTypePool m_pool14;
    CObjectTypePool m_pool15;

    uint8_t DispatchByObjectType(const CObjectId& objId);
};

uint8_t CGameObjectArray::DispatchByObjectType(const CObjectId& objId) {
    uint32_t nType = (objId.m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift;
    switch (nType) {
    case 2:
        return m_pool2.LookupOrRemove(objId);
    case 4:
        return m_pool4.LookupOrRemove(objId);
    case 12:
        return m_pool12.LookupOrRemove(objId);
    case 13:
        return m_pool13.LookupOrRemove(objId);
    case 9:
        return m_pool9.LookupOrRemove(objId);
    case 11:
        return m_pool11.LookupOrRemove(objId);
    case 8:
        return m_pool8.LookupOrRemove(objId);
    case 14:
        return m_pool14.LookupOrRemove(objId);
    case 15:
        return m_pool15.LookupOrRemove(objId);
    default:
        return 8;
    }
}
