// Function: je_game_0047cbc0
// Address:  0x0047cbc0 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:00:55.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047cbc0
/*
 * Notes:
 * ### Overview
 * `sub_0047cbc0` (`CNWVirtualMachineCommands::ExecuteCommandAction`) is an NWScript VM command handler that pops a single string argument from the script stack and queues a 26-parameter action (`type = 0xC`, `0xFFFF`, `4`) onto the currently running script's owner object.
 * 
 * ### Execution Flow
 * 1. Constructs a 12-byte `CString0C` (`sub_00653480`) and pops a string from `g_pApp->m_p9C` (`sub_00694af0`). If popping fails, destroys the string and returns `-100` (`0xFFFFFF9C`, `VM_ERROR_STACK_UNDERFLOW`).
 * 2. If `this->m_n04` (`m_bValidObjectRunScript`) is non-zero, copies `this->m_oObjectId` (`+0x08`) and resolves the `CGameObject*` via `g_pApp->m_pA0->GetGameObject` (`sub_00461950`).
 * 3. If the object is non-null, passes virtual slot `+0x70` (`IsValidActionTarget`), and passes `CanAcceptAction()` (`sub_00479bc0`), calls `AddAction` (`sub_00479be0`) with `(0xC, 0xFFFF, 4, &sStr, 1, &m_oObjectId, 0, ..., 0)` (20 trailing zero arguments).
 * 4. Destroys `sStr` (`sub_005a1a50`) and returns `0`.
 * 
 * ### Modding Notes
 * - If a script runs with an invalid owner (`m_n04 == 0`) or on an object failing vtable `+0x70` / `sub_00479bc0`, this command silently succeeds (returns `0`) without queueing an action.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
};

struct CObjectId {
    uint32_t m_id;
};

#define V8(p) virtual void V_##p##_0(); virtual void V_##p##_1(); virtual void V_##p##_2(); virtual void V_##p##_3(); virtual void V_##p##_4(); virtual void V_##p##_5(); virtual void V_##p##_6(); virtual void V_##p##_7();

class CGameObject {
public:
    V8(0) V8(1) V8(2)
    virtual void V_24();
    virtual void V_25();
    virtual void V_26();
    virtual void V_27();
    virtual int32_t IsValidActionTarget();

    int32_t CanAcceptAction();
    void AddAction(int32_t a1, int32_t a2, int32_t a3, CString0C* a4, int32_t a5, CObjectId* a6,
                   int32_t z01, int32_t z02, int32_t z03, int32_t z04, int32_t z05,
                   int32_t z06, int32_t z07, int32_t z08, int32_t z09, int32_t z10,
                   int32_t z11, int32_t z12, int32_t z13, int32_t z14, int32_t z15,
                   int32_t z16, int32_t z17, int32_t z18, int32_t z19, int32_t z20);
};

struct CVirtualMachine {
    int32_t StackPopString(CString0C* pOut);
};

struct CObjectManager {
    CGameObject* GetGameObject(const CObjectId& rId);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_p9C;
    CObjectManager* m_pA0;
    CVirtualMachine* GetVM() { return m_p9C; }
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t m_n00;
    int32_t m_n04;
    CObjectId m_oObjectId;

    int32_t ExecuteCommandAction(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandAction(int32_t nCmdId, int32_t nNumParams) {
    CString0C sStr;
    if (!g_pApp->GetVM()->StackPopString(&sStr)) {
        return -100;
    }
    if (m_n04 != 0) {
        CObjectId oid = m_oObjectId;
        CObjectManager* pMgr = g_pApp->m_pA0;
        CGameObject* pObj = pMgr->GetGameObject(oid);
        if (!pObj) {
            return 0;
        }
        if (pObj->IsValidActionTarget() && pObj->CanAcceptAction()) {
            pObj->AddAction(0xc, 0xffff, 4, &sStr, 1, &m_oObjectId,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    return 0;
}
