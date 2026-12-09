// Function: je_game_0047cfd0
// Address:  0x0047cfd0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:25:46.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047cfd0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionModeA implements an NWScript virtual machine command that pops a single integer argument and enqueues action ID 0x10 onto the active script runner object if its action queue is enabled.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, unused `nCmdId`/`nNumParams`): `CNWVirtualMachineCommands*` with `int m_bValidObject` at `+0x4` and `unsigned int m_oidObject` at `+0x8`.
 * - `g_pGameApp` (`0x76c924`): exposes `CVirtualMachine* m_pVirtualMachine` at `+0x9C` and `CGameObjectManager* m_pObjMgr` at `+0xA0`.
 * - `CGameObject`: exposes virtual `GetActionQueue()` at slot 31 (`+0x7C`), returning a `CActionQueue*` with `int m_bEnabled` at `+0xA8`, and `AddAction(...)` (`0x479be0`, 26 parameters).
 * 
 * Algorithm and Side Effects:
 * 1. Calls `g_pGameApp->GetVM()->StackPopInteger(&nParam)` (`0x6948f0`). If popping fails, returns `-100` (`0xffffff9c`).
 * 2. If `m_bValidObject == 1`, looks up `pObj` via `g_pGameApp->GetObjMgr()->GetGameObject(id)`.
 * 3. If `pObj`, `pObj->GetActionQueue()`, and `pObj->GetActionQueue()->m_bEnabled` are all non-zero, enqueues action `0x10` with group `0xFFFF`, parameter type `1`, `&nParam`, and 22 zeroed trailing arguments.
 * 4. Returns `0` (success).
 * 
 * Edge Cases and Compiler Details:
 * - Calling inline `GetVM()` and `GetObjMgr()` accessors aligns MSVC 7.1's scratch register round-robin phase (`eax`/`ecx`/`edx`) across both `StackPopInteger` and `GetGameObject`, matching all 69 instructions with an 8-byte stack frame for `(id, nParam)`.
 */

struct CObjectID {
    unsigned int m_id;
};

struct CActionQueue {
    unsigned char m_pad00[0xa8];
    int m_bEnabled;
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

    void AddAction(
        int nActionId, unsigned short nGroupId, int nParam1, void* pParam2,
        int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
        int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
        int a16, int a17, int a18, int a19, int a20, int a21);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
};

struct CGameObjectManager {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;

    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x4];
    int m_bValidObject;
    unsigned int m_oidObject;

    int ExecuteCommandActionModeA(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandActionModeA(int nCmdId, int nNumParams) {
    int nParam;
    if (!g_pGameApp->GetVM()->StackPopInteger(&nParam)) {
        return -100;
    }

    if (m_bValidObject == 1) {
        CObjectID id;
        id.m_id = m_oidObject;
        CGameObject* pObj = g_pGameApp->GetObjMgr()->GetGameObject(id);
        if (pObj && pObj->GetActionQueue() && pObj->GetActionQueue()->m_bEnabled) {
            pObj->AddAction(
                0x10, 0xffff, 1, &nParam,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }

    return 0;
}
