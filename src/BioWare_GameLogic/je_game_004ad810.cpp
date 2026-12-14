// Function: je_game_004ad810
// Address:  0x004ad810 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:02:23.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad810
/*
 * Notes:
 * CArea::GetFirstObject (0x004AD810, BioWare_GameLogic.cpp) is a __thiscall convenience wrapper on CArea that extracts the area's packed index from its object ID and delegates object iteration to CGameWorld::GetFirstObjectInArea (0x00461200).
 * 
 * Layout & Parameters:
 * - ECX: CArea* this. Offset +0x08 holds m_nObjectId (uint32_t), whose area-pool bitfield is decoded via globals g_nObjectAreaMask (0x006E8340 = 0x07F80000) and g_nObjectAreaShift (0x006E8344 = 19).
 * - [esp+0x4]: int nObjectType (object category 2..15 switched on inside 0x00461200).
 * - [esp+0x8]: uint32_t* pOutIter (output iteration state initialized by the callee).
 * - Globals: g_pAppManager (0x0076C924), whose m_pGameWorld pointer resides at offset +0xA0.
 * - Return: void* in EAX (pointer to the first matching game object in the area, or NULL).
 * 
 * Behavior & Side Effects:
 * - Evaluates (m_nObjectId & g_nObjectAreaMask) >> g_nObjectAreaShift and forwards (nAreaIndex, nObjectType, pOutIter) to g_pAppManager->m_pGameWorld->GetFirstObjectInArea, returning its result.
 * - Callee-cleaned stack (ret 0x8); no local validation of g_pAppManager or m_pGameWorld.
 * 
 * Codegen Notes:
 * - Caching g_pAppManager->m_pGameWorld in a local pointer before evaluating the call arguments causes MSVC 7.1 /O2 to load m_pGameWorld into EAX early, push pOutIter and nObjectType via EDX, shift the masked m_nObjectId using CL, then move EAX into ECX before calling 0x00461200.
 */

extern uint32_t g_nObjectAreaMask;
extern uint32_t g_nObjectAreaShift;

class CGameWorld {
public:
    void* GetFirstObjectInArea(uint32_t nAreaIndex, int nObjectType, uint32_t* pOutIter);
};

class CAppManager {
public:
    uint8_t m_pad000[0xA0];
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;

class CArea {
public:
    uint8_t m_pad000[0x08];
    uint32_t m_nObjectId;

    void* GetFirstObject(int nObjectType, uint32_t* pOutIter);
};

void* CArea::GetFirstObject(int nObjectType, uint32_t* pOutIter) {
    CGameWorld* pWorld = g_pAppManager->m_pGameWorld;
    return pWorld->GetFirstObjectInArea(
        (m_nObjectId & g_nObjectAreaMask) >> g_nObjectAreaShift,
        nObjectType,
        pOutIter
    );
}
