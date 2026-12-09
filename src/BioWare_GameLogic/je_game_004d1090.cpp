// Function: je_game_004d1090
// Address:  0x004d1090 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:51:48.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1090
/*
 * Notes:
 * CGameObject::AddMoveToPointActionToFront (0x004d1090, 206 B) inserts a move-to-point action (action ID 5) at the front of a game object's action queue via CActionQueue::AddActionToFront (0x004da670), serving as the priority-queue twin of CGameObject::AddMoveToPointAction (0x004d0fc0).
 * 
 * Parameters & Layout:
 * - this (CGameObject*): dispatches virtual methods AsCreature() at vtable +0x28 and GetActionQueue() at vtable +0x7C.
 * - 10 stack parameters (callee-cleaned ret 0x28): nGroupId (uint16_t), target world position fX/fY/fZ (float), oidArea (uint32_t), nMoveFlags (int, masked to low 2 bits via uint16_t), fRange (float), fTimeout (float), bRun (int), bPathfind (int).
 * - Global g_pAppManager (0x0076c924): reads m_pObjectManager (+0xA0) -> m_nActiveMoveCount (+0x1EC, uint32_t).
 * 
 * Algorithm & Side Effects:
 * 1. Masks nMoveFlags to bits 0..1 using (uint16_t)(nMoveFlags & 3) and stores the normalized flag word back to the parameter slot.
 * 2. Checks AsCreature(); if the object is a creature, verifies AsCreature() is non-null and m_nActiveMoveCount > 0 (unsigned jbe <= 0), returning 1 early if creature movement is inactive.
 * 3. Calls GetActionQueue(); if valid, invokes CActionQueue::AddActionToFront (0x004da670) with action ID 5, nGroupId, 9 typed parameter pairs (3 floats for XYZ, 1 object ID, 1 int for masked flags, 2 floats for range/timeout, 2 ints for run/pathfind), and 3 zeroed trailing pairs.
 * 4. Calls GetActionQueue() again and invokes SetActionGroupId(-1) (0x004d95c0) if non-null. Always returns 1.
 * 
 * Codegen Notes:
 * - Identical 78-instruction codegen to 0x004d0fc0 except for the callee target (0x004da670 vs 0x004da480). Narrowing via (uint16_t)(nMoveFlags & 3) prevents MSVC 7.1's memory-RMW peephole and matches all 78 instructions byte-for-byte.
 */

#include "je_common.h"

class CObjectManager {
public:
    uint8_t m_pad00[0x1EC];
    uint32_t m_nActiveMoveCount; // +0x1EC
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager; // +0xA0
};

extern CAppManager* g_pAppManager;

class CActionQueue {
public:
    void AddActionToFront(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t nParamType1, void* pParam1,
        uint32_t nParamType2, void* pParam2,
        uint32_t nParamType3, void* pParam3,
        uint32_t nParamType4, void* pParam4,
        uint32_t nParamType5, void* pParam5,
        uint32_t nParamType6, void* pParam6,
        uint32_t nParamType7, void* pParam7,
        uint32_t nParamType8, void* pParam8,
        uint32_t nParamType9, void* pParam9,
        uint32_t nParamType10, void* pParam10,
        uint32_t nParamType11, void* pParam11,
        uint32_t nParamType12, void* pParam12
    );
    void SetActionGroupId(int nGroupId);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CGameObject* AsCreature(); // +0x28
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CActionQueue* GetActionQueue(); // +0x7C

    int AddMoveToPointActionToFront(
        uint16_t nGroupId,
        float fX, float fY, float fZ,
        uint32_t oidArea,
        int nMoveFlags,
        float fRange, float fTimeout,
        int bRun, int bPathfind
    );
};

int CGameObject::AddMoveToPointActionToFront(
    uint16_t nGroupId,
    float fX, float fY, float fZ,
    uint32_t oidArea,
    int nMoveFlags,
    float fRange, float fTimeout,
    int bRun, int bPathfind
) {
    nMoveFlags = (uint16_t)(nMoveFlags & 3);

    if (AsCreature() != 0) {
        if (AsCreature() == 0 || g_pAppManager->m_pObjectManager->m_nActiveMoveCount <= 0) {
            return 1;
        }
    }

    if (GetActionQueue() != 0) {
        GetActionQueue()->AddActionToFront(
            5, nGroupId,
            2, &fX,
            2, &fY,
            2, &fZ,
            3, &oidArea,
            1, &nMoveFlags,
            2, &fRange,
            2, &fTimeout,
            1, &bRun,
            1, &bPathfind,
            0, 0,
            0, 0,
            0, 0
        );
    }

    if (GetActionQueue() != 0) {
        GetActionQueue()->SetActionGroupId(-1);
    }

    return 1;
}
