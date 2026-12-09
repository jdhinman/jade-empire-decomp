// Function: je_game_004ad3a0
// Address:  0x004ad3a0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:08:50.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad3a0
/*
 * Notes:
 * CAreaObject::BroadcastToAreaObjects (0x004ad3a0, 171 bytes, __thiscall, 2 stack args, ret 0x8) extracts this area's encoded area index from its object ID and broadcasts a virtual notification (vtable +0xB0) with a caller-provided parameter to every active and inactive object of a requested object type residing in the area.
 * 
 * Parameters & object layout:
 * - nObjectType (int, [esp+4]): object-type category passed to the server's area object table.
 * - nParam (int, [esp+8]): parameter forwarded to each object's virtual OnAreaNotify(int).
 * - CAreaObject: uint32_t m_oidArea (+0x08).
 * - Globals: uint32_t g_nAreaIDMask (0x006e8340 = 0x07F80000), uint32_t g_nAreaIDShift (0x006e8344 = 0x13).
 * - CGameServer (g_pGameApp->GetServer() at +0xA0): GetAreaObjectCount (0x00460630), GetAreaObjectByIndex (0x004601b0).
 * - CGameObject: vtable slot 44 (+0xB0) virtual void OnAreaNotify(int).
 * 
 * Algorithm & side effects:
 * 1. Computes nAreaIndex = (m_oidArea & g_nAreaIDMask) >> g_nAreaIDShift.
 * 2. Queries nCount = pServer->GetAreaObjectCount(nAreaIndex, nObjectType, 1) and loops i from 0 to nCount - 1, calling GetAreaObjectByIndex(nAreaIndex, nObjectType, i, 1)->OnAreaNotify(nParam).
 * 3. Repeats the identical pass for inactive objects (bActive = 0).
 * 
 * Compiler codegen:
 * - Because nObjectType is cached in EBP at prologue, MSVC 7.1 reuses its dead stack slot ([esp+0x14]) to store the unsigned loop bound nCount across both passes, achieving a zero-byte local frame with unsigned `jbe`/`jb` loop bounds.
 */

#include "je_common.h"

extern uint32_t g_nAreaIDMask;
extern uint32_t g_nAreaIDShift;

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void OnAreaNotify(int nParam); // +0xB0 (slot 44)
};

struct CGameServer {
    uint32_t GetAreaObjectCount(uint32_t nAreaIndex, int nObjectType, int bActive);
    CGameObject* GetAreaObjectByIndex(uint32_t nAreaIndex, int nObjectType, uint32_t nIndex, int bActive);
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer; // +0xA0

    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CAreaObject {
    uint8_t m_pad00[0x08];
    uint32_t m_oidArea; // +0x08

    void BroadcastToAreaObjects(int nObjectType, int nParam);
};

void CAreaObject::BroadcastToAreaObjects(int nObjectType, int nParam) {
    CGameServer* pServer = g_pGameApp->GetServer();
    uint32_t nAreaIndex = (m_oidArea & g_nAreaIDMask) >> g_nAreaIDShift;

    uint32_t nCount = pServer->GetAreaObjectCount(nAreaIndex, nObjectType, 1);
    for (uint32_t i = 0; i < nCount; ++i) {
        CGameObject* pObj = pServer->GetAreaObjectByIndex(nAreaIndex, nObjectType, i, 1);
        pObj->OnAreaNotify(nParam);
    }

    nCount = pServer->GetAreaObjectCount(nAreaIndex, nObjectType, 0);
    for (uint32_t i = 0; i < nCount; ++i) {
        CGameObject* pObj = pServer->GetAreaObjectByIndex(nAreaIndex, nObjectType, i, 0);
        pObj->OnAreaNotify(nParam);
    }
}
