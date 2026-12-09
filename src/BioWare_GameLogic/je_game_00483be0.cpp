// Function: je_game_00483be0
// Address:  0x00483be0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:45:55.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483be0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandIsObjectInOwnArea implements an NWScript VM command that pops an object handle and pushes 1 if the object's current area/target ID equals itself or an object whose area owner matches that ID, otherwise pushing 0.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, unused `nCmdId`/`nNumParams`): `CNWVirtualMachineCommands*`.
 * - `g_pGameApp` (`0x76c924`): exposes `CVirtualMachine* m_pVirtualMachine` (+0x9C, cached in `ebx`) and `CGameObjectManager* m_pObjMgr` (+0xA0, `GetGameObject` at `0x461950`).
 * - `CGameObject`: exposes virtual `GetActionQueue()` at slot 31 (`+0x7C`), returning a `CActionQueue*` holding `unsigned int m_oidArea` at `+0x78`, plus `unsigned int GetAreaOwnerId()` (`0x4186e0`).
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nResult = 0` (`edi`) and pops `nObjId` via `pVM->StackPopObject(&nObjId)` (`0x694ca0`), returning `-100` (`0xffffff9c`) on underflow.
 * 2. Resolves `pObj = g_pGameApp->GetObjMgr()->GetGameObject(CObjectID(nObjId))`.
 * 3. If `pObj` is non-null, reads `nAreaId = pObj->GetActionQueue() ? pObj->GetActionQueue()->m_oidArea : 0xFFFFFFFF`. If `nAreaId == nObjId`, sets `nResult = 1`; otherwise resolves `pArea = GetGameObject(CObjectID(nAreaId))` and sets `nResult = 1` if `pArea && pArea->GetAreaOwnerId() == nAreaId`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)` (`0x694940`), returning `0` or `-99` (`0xffffff9d`).
 * 
 * Edge Cases and Compiler Details:
 * - Passing temporary `CObjectID(...)` objects lets both lookups share the single 4-byte stack slot `[esp+0x10]` (8-byte total frame), and inline `GetObjMgr()` aligns `eax`/`edx`/`ecx` across both lookups and both `GetActionQueue()` calls.
 */

struct CObjectID {
    unsigned int m_id;
    CObjectID(unsigned int id) : m_id(id) {}
};

struct CActionQueue {
    unsigned char m_pad00[0x78];
    unsigned int m_oidArea;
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

    unsigned int GetAreaOwnerId();
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutId);
    int StackPushInteger(int nVal);
};

struct CGameObjectManager {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandIsObjectInOwnArea(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandIsObjectInOwnArea(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    unsigned int nObjId;
    int nResult = 0;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetObjMgr()->GetGameObject(CObjectID(nObjId));
    if (pObj) {
        unsigned int nAreaId = pObj->GetActionQueue() ? pObj->GetActionQueue()->m_oidArea : 0xffffffff;
        if (nAreaId == nObjId) {
            nResult = 1;
        } else {
            CGameObject* pArea = g_pGameApp->GetObjMgr()->GetGameObject(CObjectID(nAreaId));
            if (pArea && pArea->GetAreaOwnerId() == nAreaId) {
                nResult = 1;
            }
        }
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
