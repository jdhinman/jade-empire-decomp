// Function: je_game_004d0fc0
// Address:  0x004d0fc0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:51:03.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d0fc0
/*
 * Notes:
 * CGameObject::AddMoveToPointAction (0x004d0fc0, 206 B) queues a move-to-point action (action ID 5) onto a game object's action queue via CActionQueue::AddAction (0x004da480), pairing with its sibling CGameObject::AddMoveToPointActionToFront (0x004d1090).
 * 
 * Parameters & Layout:
 * - this (CGameObject*): uses virtual methods AsCreature() at vtable +0x28 and GetActionQueue() at vtable +0x7C.
 * - 10 stack parameters (callee-cleaned ret 0x28): nGroupId (uint16_t), target coordinates fX/fY/fZ (float), oidArea (uint32_t), nMoveFlags (int, masked to low 2 bits via uint16_t), fRange (float), fTimeout (float), bRun (int), bPathfind (int).
 * - Global g_pAppManager (0x0076c924): accesses m_pObjectManager (+0xA0) -> m_nActiveMoveCount (+0x1EC, uint32_t).
 * 
 * Algorithm & Side Effects:
 * 1. Masks nMoveFlags to the low 2 bits via (uint16_t)(nMoveFlags & 3) and writes the clamped value back to its parameter slot.
 * 2. Calls AsCreature(). If the object is a creature, re-checks AsCreature() and verifies g_pAppManager->m_pObjectManager->m_nActiveMoveCount > 0 (unsigned jbe <= 0); if zero, returns 1 early without enqueueing.
 * 3. Queries GetActionQueue(); if non-null, calls CActionQueue::AddAction (0x004da480) with action ID 5, nGroupId, and 9 typed parameter pairs (3 floats for XYZ, 1 object ID, 1 int for masked flags, 2 floats for range/timeout, 2 ints for run/pathfind) followed by 3 zeroed trailing pairs.
 * 4. Queries GetActionQueue() again; if non-null, calls SetActionGroupId(-1) (0x004d95c0). Always returns 1.
 * 
 * Codegen Notes:
 * - Casting (uint16_t)(nMoveFlags & 3) prevents MSVC 7.1's memory-RMW 'and DWORD PTR [esp+0x18], 3' peephole while keeping a 32-bit load (mov eax, [esp+0x18]; and eax, 3; mov [esp+0x1c], eax), aligning the entire function's scratch-register phase for an exact 78/78 byte match.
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
    void AddAction(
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

    int AddMoveToPointAction(
        uint16_t nGroupId,
        float fX, float fY, float fZ,
        uint32_t oidArea,
        int nMoveFlags,
        float fRange, float fTimeout,
        int bRun, int bPathfind
    );
};

int CGameObject::AddMoveToPointAction(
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
        GetActionQueue()->AddAction(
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
