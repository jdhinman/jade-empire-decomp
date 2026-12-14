// Function: je_game_00461950
// Address:  0x00461950 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:17.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461950
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine object-table lookup wrapper CGameWorld::GetGameObject in BioWare_GameLogic.cpp. Resolves an object ID reference via LookupObject (0x004610B0), returning the resulting CGameObject* on status 0 (success) or NULL on any non-zero error code.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameWorld* containing the active object array.
 * - oidObject ([esp+0x04]): const uint32_t& object identifier to resolve.
 * 
 * Algorithm & Side Effects:
 * 1. Calls LookupObject(oidObject, &pObject) where MSVC reuses the dead parameter stack slot [esp+0x04] for local pObject.
 * 2. Branchlessly masks pObject with 0 if LookupObject returned non-zero (neg al; sbb eax, eax; not eax; and eax, [esp+0x04]) and returns EAX (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 reuses the dead parameter stack slot for address-taken local pObject and emits branchless neg/sbb/not/and masking across all 10 instructions.
 */

class CGameObject;

class CGameWorld {
public:
    uint8_t LookupObject(const uint32_t& oidObject, CGameObject** ppOutObject);
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

CGameObject* CGameWorld::GetGameObject(const uint32_t& oidObject) {
    CGameObject* pObject;
    if (LookupObject(oidObject, &pObject) == 0) {
        return pObject;
    }
    return 0;
}
