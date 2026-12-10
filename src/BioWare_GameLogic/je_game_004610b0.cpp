// Function: je_game_004610b0
// Address:  0x004610b0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:33:15.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004610b0
/*
 * Notes:
 * CGameObjectArray::DeleteGameObject (core engine / game object registry subsystem) extracts the 5-bit object type tag from an object ID and dispatches object removal via tail call to the corresponding typed CObjectBucket inside CGameObjectArray.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CGameObjectArray holding eleven 0x18-byte CObjectBucket tables:
 *   - +0x00: type 5 (Area); +0x18: type 7 (Module); +0x34: type 2 (Creature); +0x4C: type 4 (Item); +0x64: type 9 (Trigger); +0x7C: type 11 (Projectile); +0x94: type 12 (Placeable); +0xAC: type 13 (Door); +0xC4: type 8 (Waypoint); +0xDC: type 14 (Store); +0xF4: type 15 (Sound).
 * - oid ([esp+0x4]): const CObjectId& whose top 5 bits are masked by g_nObjectTypeMask (0xF8000000 at 0x6E8338) and shifted right by g_nObjectTypeShift (0x1B = 27 at 0x6E833C).
 * - pOutObj ([esp+0x8]): forwarded unchanged to CObjectBucket::RemoveObject (0x460CB0).
 * 
 * Algorithm & Side Effects:
 * Computes nType = (oid.m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift and switches across cases 2..15 via a 14-entry jump table (nType - 2 <= 13). Valid types tail-call RemoveObject on their respective bucket; invalid/unhandled types (3, 6, 10, <2, >15) return status code 5 (invalid object type).
 * 
 * Compiler Codegen Notes:
 * Ordering the switch cases in the exact source order (2, 4, 9, 11, 12, 13, 5, 7, 8, 14, 15) reproduces the exact emitted basic-block layout and tail-jump targets to 0x460CB0.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

struct CObjectId {
    uint32_t m_nId;
};

class CObjectBucket {
public:
    uint8_t m_pad00[0x18];

    uint8_t RemoveObject(const CObjectId& oid, void* pOutObj);
};

class CGameObjectArray {
public:
    CObjectBucket m_bucketArea;
    CObjectBucket m_bucketModule;
    uint32_t m_pad30;
    CObjectBucket m_bucketCreature;
    CObjectBucket m_bucketItem;
    CObjectBucket m_bucketTrigger;
    CObjectBucket m_bucketProjectile;
    CObjectBucket m_bucketPlaceable;
    CObjectBucket m_bucketDoor;
    CObjectBucket m_bucketWaypoint;
    CObjectBucket m_bucketStore;
    CObjectBucket m_bucketSound;

    uint8_t DeleteGameObject(const CObjectId& oid, void* pOutObj);
};

uint8_t CGameObjectArray::DeleteGameObject(const CObjectId& oid, void* pOutObj) {
    uint32_t nType = (oid.m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift;
    switch (nType) {
    case 2:
        return m_bucketCreature.RemoveObject(oid, pOutObj);
    case 4:
        return m_bucketItem.RemoveObject(oid, pOutObj);
    case 9:
        return m_bucketTrigger.RemoveObject(oid, pOutObj);
    case 11:
        return m_bucketProjectile.RemoveObject(oid, pOutObj);
    case 12:
        return m_bucketPlaceable.RemoveObject(oid, pOutObj);
    case 13:
        return m_bucketDoor.RemoveObject(oid, pOutObj);
    case 5:
        return m_bucketArea.RemoveObject(oid, pOutObj);
    case 7:
        return m_bucketModule.RemoveObject(oid, pOutObj);
    case 8:
        return m_bucketWaypoint.RemoveObject(oid, pOutObj);
    case 14:
        return m_bucketStore.RemoveObject(oid, pOutObj);
    case 15:
        return m_bucketSound.RemoveObject(oid, pOutObj);
    default:
        return 5;
    }
}
