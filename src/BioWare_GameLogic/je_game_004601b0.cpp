// Function: je_game_004601b0
// Address:  0x004601b0 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:56:12.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004601b0
/*
 * Notes:
 * CAreaObjectRegistry::GetObjectByTypeAndIndex (BioWare_GameLogic.cpp, 0x004601B0) retrieves an active or inactive CGameObject pointer from one of eleven type-segregated CGameObjectBucket containers maintained per area/world object registry.
 * 
 * Parameters (__thiscall, ret 0x10):
 * - this (ECX): CAreaObjectRegistry containing eleven 24-byte CGameObjectBucket members at offsets 0x00 (creatures, type 5), 0x18 (triggers, type 7, followed by a 4-byte field at 0x30), 0x34 (type 2), 0x4C (type 4), 0x64 (type 9), 0x7C (type 11), 0x94 (type 12), 0xAC (type 13), 0xC4 (type 8), 0xDC (type 14), and 0xF4 (type 15).
 * - nAreaFilter (esp+0x4): unused legacy/filter parameter passed as 0 by callers such as the player-creature accessor at 0x00424700.
 * - nObjectType (esp+0x8): Aurora object type enum switched over range [2..15].
 * - nIndex (esp+0xC): zero-based index within the selected bucket.
 * - bActiveList (esp+0x10): non-zero selects the primary active partition [0..m_nActiveCount), zero selects the secondary/inactive partition offset by m_nActiveCount.
 * 
 * Behavior and edge cases:
 * Types 3, 6, 10, and any value outside [2..15] fall through to the default branch and return NULL (0). Valid types delegate directly to CGameObjectBucket::GetObjectAt (0x0045F1B0), which bounds-checks nIndex and returns NULL on out-of-range lookups.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2) compiles the 11-case switch over [2..15] into a 14-entry dense direct jump table (`add eax, -2; cmp eax, 0xD; ja default; jmp [eax*4 + table]`), emitting case bodies in exact source order (2, 4, 9, 11, 12, 13, 5, 7, 8, 14, 15) with each case adjusting ECX to the bucket subobject offset before calling GetObjectAt.
 */

class CGameObject;

class CGameObjectBucket {
public:
    CGameObject** m_pObjects;
    uint32_t m_nActiveCount;
    uint32_t m_nInactiveCount;
    uint32_t m_nReserved0;
    uint32_t m_nReserved1;
    uint32_t m_nReserved2;

    CGameObject* GetObjectAt(uint32_t nIndex, int bActiveList);
};

class CAreaObjectRegistry {
public:
    CGameObjectBucket m_creatures;      // 0x00
    CGameObjectBucket m_triggers;       // 0x18
    uint32_t          m_nTriggerExtra;  // 0x30
    CGameObjectBucket m_cameras;        // 0x34
    CGameObjectBucket m_doors;          // 0x4C
    CGameObjectBucket m_placeables;     // 0x64
    CGameObjectBucket m_waypoints;      // 0x7C
    CGameObjectBucket m_sounds;         // 0x94
    CGameObjectBucket m_stores;         // 0xAC
    CGameObjectBucket m_projectiles;    // 0xC4
    CGameObjectBucket m_encounters;     // 0xDC
    CGameObjectBucket m_lights;         // 0xF4

    CGameObject* GetObjectByTypeAndIndex(uint32_t nAreaFilter, int nObjectType, uint32_t nIndex, int bActiveList);
};

CGameObject* CAreaObjectRegistry::GetObjectByTypeAndIndex(
    uint32_t nAreaFilter,
    int nObjectType,
    uint32_t nIndex,
    int bActiveList)
{
    (void)nAreaFilter;
    switch (nObjectType) {
    case 2:
        return m_cameras.GetObjectAt(nIndex, bActiveList);
    case 4:
        return m_doors.GetObjectAt(nIndex, bActiveList);
    case 9:
        return m_placeables.GetObjectAt(nIndex, bActiveList);
    case 11:
        return m_waypoints.GetObjectAt(nIndex, bActiveList);
    case 12:
        return m_sounds.GetObjectAt(nIndex, bActiveList);
    case 13:
        return m_stores.GetObjectAt(nIndex, bActiveList);
    case 5:
        return m_creatures.GetObjectAt(nIndex, bActiveList);
    case 7:
        return m_triggers.GetObjectAt(nIndex, bActiveList);
    case 8:
        return m_projectiles.GetObjectAt(nIndex, bActiveList);
    case 14:
        return m_encounters.GetObjectAt(nIndex, bActiveList);
    case 15:
        return m_lights.GetObjectAt(nIndex, bActiveList);
    default:
        return 0;
    }
}
