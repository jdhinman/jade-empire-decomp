// Function: je_game_00480170
// Address:  0x00480170 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:03:42.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480170
/*
 * Notes:
 * ### Overview
 * `sub_00480170` (`CNWVirtualMachineCommands::ExecuteCommandEffect`) is a companion NWScript VM effect-constructor command adjacent to `sub_00480050`, taking 1 integer parameter and constructing a `0x100`-byte `CGameEffect` with its own global 16-bit effect type constant.
 * 
 * ### Execution Flow
 * 1. Validates `nNumParams == 1` and pops `int32_t nAmount` via `g_pApp->m_p9C->StackPopInteger` (`sub_006948f0`), returning `-100` (`0xFFFFFF9C`) on error.
 * 2. Allocates `new CGameEffect(1)` (`sub_0050f480`), sets `m_nType` (`+0x08`) from the command's global effect type ID, ORs subtype flags `0x18` into `+0x0A`, and writes `nAmount` to integer slot `0` via `SetInteger(0, nAmount)` (`sub_0050f8a0`).
 * 3. Resolves `this->m_oObjectId` (`+0x08`) through `g_pApp->m_pA0->GetGameObject` (`sub_00461950`); if valid, calls `pEffect->SetCreator(m_oObjectId)` (`sub_0050fe80`).
 * 4. Pushes `pEffect` onto the VM stack as engine structure `0` (`sub_00694c40`), returning `-99` (`0xFFFFFF9D`) on stack overflow, and deletes the temporary `CGameEffect` (`sub_0050f7d0` + `operator delete`).
 * 
 * ### Modding Notes
 * - Like `sub_00480050`, this command tags the effect with subtype mask `0x18` (supernatural/extraordinary/duration flags) and deep-copies the effect into the VM stack before freeing the local instance.
 */

#include "je_common.h"

extern uint16_t g_wEffectType;

struct CObjectId {
    uint32_t m_id;
};

struct CGameEffect {
    uint8_t m_pad00[0x08];
    uint16_t m_nType;
    uint8_t m_nSubType;
    uint8_t m_pad0B[0xf5];

    CGameEffect(int32_t nFlag);
    ~CGameEffect();
    void SetInteger(int32_t nIdx, int32_t nVal);
    void SetCreator(const CObjectId& rId);
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
};

struct CObjectManager {
    void* GetGameObject(const CObjectId& rId);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_p9C;
    CObjectManager* m_pA0;
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t m_n00;
    int32_t m_n04;
    CObjectId m_oObjectId;

    int32_t ExecuteCommandEffect(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandEffect(int32_t nCmdId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pApp->m_p9C;
    if (nNumParams != 1) {
        return -100;
    }
    int32_t nAmount;
    if (!pVM->StackPopInteger(&nAmount)) {
        return -100;
    }
    CGameEffect* pEffect = new CGameEffect(1);
    pEffect->m_nType = g_wEffectType;
    pEffect->m_nSubType |= 0x18;
    pEffect->SetInteger(0, nAmount);
    CObjectId oid = m_oObjectId;
    CObjectManager* pObjMgr = g_pApp->m_pA0;
    if (pObjMgr->GetGameObject(oid)) {
        CObjectId oid2 = m_oObjectId;
        pEffect->SetCreator(oid2);
    }
    int32_t nRet = 0;
    if (!pVM->StackPushEngineStructure(0, pEffect)) {
        nRet = -99;
    }
    delete pEffect;
    return nRet;
}
