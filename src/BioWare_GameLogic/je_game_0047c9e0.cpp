// Function: je_game_0047c9e0
// Address:  0x0047c9e0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:42:14.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c9e0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionIdle implements an NWScript virtual machine command that resolves the current script runner object and queues action ID 2 (idle/wait) with 24 zeroed parameters onto its action queue if enabled.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, unused `nCmdId`/`nNumParams`): `CNWVirtualMachineCommands*` containing `int m_bValidObject` at `+0x4` and `unsigned int m_oidObject` at `+0x8`.
 * - `g_pGameApp->m_pObjMgr` (`+0xA0`): `CGameObjectManager*` exposing `LookupObject(const CObjectID&, CGameObject**)` (`0x4610b0`), returning status byte compared against `g_nLookupSuccess` (`0x6e8470`).
 * - `CGameObject`: exposes virtual `GetActionQueue()` at slot 31 (`+0x7C`), returning a `CActionQueue*` with `int m_bEnabled` at `+0xA8` and `AddAction(...)` (`0x4da480`, 26 args).
 * 
 * Algorithm and Side Effects:
 * 1. Checks `m_bValidObject == 1` and resolves `m_oidObject` via `g_pGameApp->GetObjMgr()->LookupObject(id, &pObj)`.
 * 2. Calls inline `pObj->IsActionQueueEnabled()`, returning `0` early if the queue is null or disabled (`m_bEnabled == 0`).
 * 3. Copies `pTarget = pObj`, checks `pTarget->GetActionQueue()`, and calls `AddAction(2, 0xFFFF, 0, ...)` with 24 zero arguments.
 * 4. Returns `0`.
 * 
 * Edge Cases and Compiler Details:
 * - Separating `if (!pObj->IsActionQueueEnabled()) return 0;` and binding `pTarget = pObj` causes MSVC 7.1 to shrink-wrap `push esi` past `LookupObject`, reload `pObj` into `esi` for the second queue check, and emit both the `xor eax, eax; pop esi; add esp, 0x8; ret 0x8` and non-`esi` `xor eax, eax; add esp, 0x8; ret 0x8` epilogues cleanly.
 */

struct CObjectID {
    unsigned int m_id;
};

struct CActionQueue {
    unsigned char m_pad00[0xa8];
    int m_bEnabled;

    void AddAction(
        int nActionId, unsigned short nGroupId,
        int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
        int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
        int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23);
};

struct CGameObject {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CActionQueue* GetActionQueue(); // +0x7C (slot 31)

    int IsActionQueueEnabled() {
        if (GetActionQueue()) {
            return GetActionQueue()->m_bEnabled;
        }
        return 0;
    }
};

struct CGameObjectManager {
    unsigned char LookupObject(const CObjectID& id, CGameObject** ppOutObj);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjMgr;
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;
extern unsigned char g_nLookupSuccess;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x4];
    int m_bValidObject;
    unsigned int m_oidObject;

    int ExecuteCommandActionIdle(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandActionIdle(int nCmdId, int nNumParams) {
    if (m_bValidObject == 1) {
        CObjectID id;
        id.m_id = m_oidObject;
        CGameObject* pObj;
        if (g_pGameApp->GetObjMgr()->LookupObject(id, &pObj) == g_nLookupSuccess) {
            if (!pObj->IsActionQueueEnabled()) {
                return 0;
            }
            CGameObject* pTarget = pObj;
            if (pTarget->GetActionQueue()) {
                pTarget->GetActionQueue()->AddAction(
                    2, 0xffff,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            return 0;
        }
    }
    return 0;
}
