// Function: je_game_00460af0
// Address:  0x00460af0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:35:31.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460af0
/*
 * Notes:
 * Role / Subsystem:
 * `CGameObjectArray::RegisterObjectByType` dispatches a 4-argument object registration request on the central game-object array (`CGameObjectArray`) to one of its nine typed `CObjectTypePool` subobjects, complementing `GetObjectCountByType` (0x00461670) and `DispatchByObjectType` (0x00461740). Called from `0x004AFA20`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGameObjectArray`.
 * - `nObjectId` (`[esp+0x4]`): object identifier forwarded unchanged to the target pool.
 * - `nObjectType` (`[esp+0x8]`): Aurora object type discriminator (`2..15`) also forwarded as the second pool argument.
 * - `pObject` (`[esp+0xC]`): object pointer forwarded unchanged.
 * - `nBucketHint` (`[esp+0x10]`): pool bucket/capacity hint, forwarded directly for types `4, 9, 11, 12, 13, 15` and overridden with fixed constants for types `2` (`0x0D`), `8` (`0x30`), and `14` (`0x02`).
 * - Nine contiguous 0x18-byte `CObjectTypePool` members at `this + 0x34` (type 2), `+0x4C` (type 4), `+0x64` (type 9), `+0x7C` (type 11), `+0x94` (type 12), `+0xAC` (type 13), `+0xC4` (type 8), `+0xDC` (type 14), and `+0xF4` (type 15).
 * 
 * Algorithm & Compiler Codegen:
 * Computes `edx = nObjectType - 2` via `lea`, guards `edx <= 0xD` with an unsigned `ja` directly to `ret 0x10`, and jumps through a dense 14-entry jump table at `0x00460BA0`. Each active case updates `[esp+0x10]` if overridden, adjusts `ecx` to the pool member, writes `eax` back to `[esp+0x8]`, and tail-jumps (`jmp 0x0045EC30`) into `CObjectTypePool::RegisterObject`, matching all 36 instructions cleanly.
 */

#include "je_common.h"

struct CObjectTypePool {
    uint8_t m_pad00[0x18];
    void RegisterObject(uint32_t nObjectId, uint32_t nObjectType, void* pObject, uint32_t nBucketHint);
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

    void RegisterObjectByType(uint32_t nObjectId, uint32_t nObjectType, void* pObject, uint32_t nBucketHint);
};

void CGameObjectArray::RegisterObjectByType(uint32_t nObjectId, uint32_t nObjectType, void* pObject, uint32_t nBucketHint) {
    switch (nObjectType) {
    case 2:
        m_pool2.RegisterObject(nObjectId, nObjectType, pObject, 0xD);
        break;
    case 4:
        m_pool4.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    case 12:
        m_pool12.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    case 13:
        m_pool13.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    case 9:
        m_pool9.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    case 11:
        m_pool11.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    case 8:
        m_pool8.RegisterObject(nObjectId, nObjectType, pObject, 0x30);
        break;
    case 14:
        m_pool14.RegisterObject(nObjectId, nObjectType, pObject, 0x2);
        break;
    case 15:
        m_pool15.RegisterObject(nObjectId, nObjectType, pObject, nBucketHint);
        break;
    }
}
